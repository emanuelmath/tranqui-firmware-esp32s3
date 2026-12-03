#include "ppg.h"
#include "telemetria.h"
#include "../config/calibracion.h"
#include <math.h>

void Ppg::iniciar(float fs) {
  hpIR.pasaAltos(fs, Calibracion::PPG_HP_HZ);
  hpRed.pasaAltos(fs, Calibracion::PPG_HP_HZ);
  lpIR.pasaBajos(fs, Calibracion::PPG_LP_HZ);
  lpRed.pasaBajos(fs, Calibracion::PPG_LP_HZ);
  dtMs = 1000.0f / fs;
}

void Ppg::resetFiltros(float ir, float red) {
  hpIR.primar(ir);
  hpRed.primar(red);
  lpIR.limpiar();
  lpRed.limpiar();
  dcIR   = ir;
  dcRed  = red;
  s1     = 0.0f;
  s2     = 0.0f;
  ultSig = 0.0f;
}

void Ppg::reset(float ir, float red) {
  resetFiltros(ir, red);
  msIR         = 0.0f;
  msRed        = 0.0f;
  n            = 0;
  bloqueoHasta = 0;
  tienePrev    = false;
  adj          = false;
  hayAcep      = false;
  nIbi         = 0;
  head         = 0;
  consecRech   = 0;
  nCand        = 0;
  hist         = 0;
  invalidar();
}

void Ppg::trasCambioLed(float ir, float red) {
  resetFiltros(ir, red);
  bloqueoHasta = n + 200;  // 2 s de espera mientras se estabiliza el filtro tras salto DC
  tienePrev    = false;
  adj          = false;
}

void Ppg::invalidar() {
  bpm   = -1.0f;
  spo2  = -1.0f;
  rmssd = -1.0f;
  sdnn  = -1.0f;
}

float Ppg::pi() const {
  // 282.84 = 100 * 2 * sqrt(2): convierte RMS a amplitud pico-pico porcentual.
  return dcIR > 1.0f ? 282.84f * sqrtf(msIR) / dcIR : 0.0f;
}

bool Ppg::latidoReciente(uint32_t maxMuestras) const {
  return hayAcep && (n - ultAcepIdx) < maxMuestras;
}

float Ppg::tasaAceptacion() const {
  if (nCand < 4) {
    return 0.0f;
  }
  const uint16_t mascara = static_cast<uint16_t>((1UL << nCand) - 1UL);
  return static_cast<float>(__builtin_popcount(hist & mascara)) / static_cast<float>(nCand);
}

int16_t Ppg::valorOnda() const {
  const float r = sqrtf(msIR);
  if (r < 1.0f) {
    return 0;
  }
  return static_cast<int16_t>(clampf(ultSig / (3.0f * r) * 1000.0f, -1000.0f, 1000.0f));
}

void Ppg::procesar(uint32_t red, uint32_t ir) {
  const float fr = static_cast<float>(red);
  const float fi = static_cast<float>(ir);

  // Media móvil exponencial con tau ~ 1 s a 100 Hz.
  dcIR  += 0.01f * (fi - dcIR);
  dcRed += 0.01f * (fr - dcRed);

  const float aIR  = lpIR.proceso(hpIR.proceso(fi));
  const float aRed = lpRed.proceso(hpRed.proceso(fr));

  // Potencia media AC: promedio simple al inicio, luego EMA de ~4 s.
  const float a = fmaxf(1.0f / 400.0f, 1.0f / static_cast<float>(n + 1));
  msIR  += a * (aIR * aIR   - msIR);
  msRed += a * (aRed * aRed - msRed);

  // En reflectancia, mayor volumen sanguíneo absorbe más luz: se invierte la señal.
  const float sig = -aIR;
  const float rms = sqrtf(msIR);

  const bool listo = (n >= Calibracion::PPG_WARM_LATIDO) && (n >= bloqueoHasta) && (rms > 2.0f);
  if (listo && s1 > s2 && s1 >= sig && s1 > Calibracion::PPG_UMBRAL * rms) {
    // Interpolación parabólica de 3 puntos para precisión submuestra.
    const float den  = s2 - 2.0f * s1 + sig;
    float       frac = (fabsf(den) > 1e-6f) ? 0.5f * (s2 - sig) / den : 0.0f;
    frac = clampf(frac, -0.5f, 0.5f);
    registrarPico(n - 1, frac);
  }
  s2     = s1;
  s1     = sig;
  ultSig = sig;

  if ((n % 10) == 0 && n >= Calibracion::PPG_WARM_SPO2 && n >= bloqueoHasta) {
    actualizarSpo2();
  }
  n++;
}

float Ppg::mediana(int k) const {
  float t[9];
  for (int j = 0; j < k; j++) {
    t[j] = ibi[(head - 1 - j) & 31];
  }
  for (int i = 1; i < k; i++) {
    const float v = t[i];
    int j = i - 1;
    while (j >= 0 && t[j] > v) {
      t[j + 1] = t[j];
      j--;
    }
    t[j + 1] = v;
  }
  return t[k / 2];
}

void Ppg::marcarCandidato(bool aceptado) {
  hist = static_cast<uint16_t>((hist << 1) | (aceptado ? 1 : 0));
  if (nCand < 16) {
    nCand++;
  }
}

void Ppg::registrarPico(uint32_t idx, float frac) {
  if (!tienePrev) {
    prevIdx   = idx;
    prevFrac  = frac;
    tienePrev = true;
    return;
  }

  const float ibiMs = (static_cast<float>(idx - prevIdx) + (frac - prevFrac)) * dtMs;
  const float med   = (nIbi >= 5) ? mediana(5) : 0.0f;

  // Descarta muescas dicrotas o rebotes por debajo del periodo refractario.
  if (ibiMs < fmaxf(280.0f, 0.55f * med)) {
    return;
  }
  prevIdx  = idx;
  prevFrac = frac;

  if (ibiMs > 1500.0f) {
    adj = false;
    return;
  }
  if (nIbi >= 5 && fabsf(ibiMs - med) > 0.30f * med) {
    marcarCandidato(false);
    adj = false;
    if (++consecRech >= 3) {
      nIbi       = 0;
      head       = 0;
      consecRech = 0;
    }
    return;
  }

  consecRech = 0;
  marcarCandidato(true);
  ibi[head]  = ibiMs;
  cont[head] = adj;
  head       = (head + 1) & 31;
  if (nIbi < 32) {
    nIbi++;
  }
  adj        = true;
  ultAcepIdx = idx;
  hayAcep    = true;
  recalcular();
}

void Ppg::recalcular() {
  if (nIbi >= 5) {
    bpm = 60000.0f / mediana(5);
  }
  if (nIbi < 10) {
    return;
  }

  float media = 0.0f;
  for (int i = 0; i < nIbi; i++) {
    media += ibiAt(i);
  }
  media /= nIbi;

  float varianza = 0.0f;
  for (int i = 0; i < nIbi; i++) {
    const float d = ibiAt(i) - media;
    varianza += d * d;
  }
  sdnn = sqrtf(varianza / static_cast<float>(nIbi - 1));

  float acumulado = 0.0f;
  int   pares     = 0;
  for (int i = 1; i < nIbi; i++) {
    if (cont[(head - nIbi + i) & 31]) {
      const float d = ibiAt(i) - ibiAt(i - 1);
      acumulado += d * d;
      pares++;
    }
  }
  rmssd = (pares >= 8) ? sqrtf(acumulado / static_cast<float>(pares)) : -1.0f;
}

void Ppg::actualizarSpo2() {
  if (dcIR < 1000.0f || dcRed < 1000.0f || msIR < 1e-3f || msRed < 1e-3f) {
    return;
  }
  if (pi() < 0.2f) {
    spo2 = -1.0f;
    return;
  }
  const float R = (sqrtf(msRed) / dcRed) / (sqrtf(msIR) / dcIR);
  const float s = clampf(Calibracion::SPO2_A * R * R + Calibracion::SPO2_B * R + Calibracion::SPO2_C,
                         70.0f, 100.0f);
  spo2 = (spo2 < 0.0f) ? s : spo2 + 0.05f * (s - spo2);
}
