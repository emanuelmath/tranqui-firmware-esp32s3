#include "sensor_oximetro.h"
#include "../config/calibracion.h"
#include "../config/hardware_config.h"
#include "../domain/telemetria.h"
#include "../sync/estado_compartido.h"
#include <Arduino.h>
#include <MAX30105.h>
#include <Wire.h>
#include <math.h>

namespace {
MAX30105 g_sensor;
Ppg      g_ppg;

bool     g_sensorOk     = false;
bool     g_dedo         = false;
uint8_t  g_ampIR        = Calibracion::AMP_INICIAL;
uint8_t  g_ampRed       = Calibracion::AMP_INICIAL;
uint32_t g_ultIntentoMs = 0;
uint32_t g_ultMuestraMs = 0;
uint16_t g_cntOn        = 0;
uint16_t g_cntOff       = 0;
uint16_t g_cntAgc       = 0;
uint32_t g_maxIR        = 0;
uint32_t g_maxRed       = 0;
uint32_t g_lastIR       = 0;
uint32_t g_lastRed      = 0;

float    g_fsEst      = Config::FS_NOMINAL;
uint32_t g_nVent      = 0;
uint32_t g_t0VentUs   = 0;
bool     g_ventValida = true;

void aplicarAmplitudes() {
  g_sensor.setPulseAmplitudeIR(g_ampIR);
  g_sensor.setPulseAmplitudeRed(g_ampRed);
}

bool iniciarHardware() {
  if (!g_sensor.begin(Wire, I2C_SPEED_FAST)) {
    return false;
  }
  g_sensor.setup(Calibracion::AMP_INICIAL, 4, 2, 400, 411, 4096);
  g_ampIR  = Calibracion::AMP_INICIAL;
  g_ampRed = Calibracion::AMP_INICIAL;
  aplicarAmplitudes();
  g_sensor.clearFIFO();
  g_nVent      = 0;
  g_t0VentUs   = micros();
  g_ventValida = true;
  return true;
}

void agcLed() {
  bool cambio = false;

  auto ajustar = [&](float dc, uint32_t maximo, uint8_t& amp) {
    if (maximo < 260000u && dc >= Calibracion::DC_MIN && dc <= Calibracion::DC_MAX) {
      return;
    }
    float k = (maximo >= 260000u) ? 0.6f : (Calibracion::DC_OBJ / fmaxf(dc, 1000.0f));
    k = clampf(k, 0.5f, 1.4f);
    int nueva = static_cast<int>(lroundf(static_cast<float>(amp) * k));
    if (nueva == static_cast<int>(amp)) {
      nueva += (k > 1.0f) ? 1 : -1;
    }
    if (nueva < Calibracion::AMP_MIN) { nueva = Calibracion::AMP_MIN; }
    if (nueva > Calibracion::AMP_MAX) { nueva = Calibracion::AMP_MAX; }
    if (nueva != static_cast<int>(amp)) {
      amp    = static_cast<uint8_t>(nueva);
      cambio = true;
    }
  };

  ajustar(g_ppg.dcIR,  g_maxIR,  g_ampIR);
  ajustar(g_ppg.dcRed, g_maxRed, g_ampRed);

  if (cambio) {
    aplicarAmplitudes();
    g_ppg.trasCambioLed(static_cast<float>(g_lastIR), static_cast<float>(g_lastRed));
  }
  g_maxIR  = 0;
  g_maxRed = 0;
}

void procesarMuestra(uint32_t red, uint32_t ir) {
  g_lastIR  = ir;
  g_lastRed = red;

  if (ir > Calibracion::IR_DEDO_ON) {
    if (g_cntOn < 1000) { g_cntOn++; }
    g_cntOff = 0;
  } else if (ir < Calibracion::IR_DEDO_OFF) {
    if (g_cntOff < 1000) { g_cntOff++; }
    g_cntOn = 0;
  }

  if (!g_dedo && g_cntOn >= 30) {
    g_dedo = true;
    g_ppg.reset(static_cast<float>(ir), static_cast<float>(red));
    g_cntAgc = 0;
    g_maxIR  = 0;
    g_maxRed = 0;
  } else if (g_dedo && g_cntOff >= 30) {
    g_dedo = false;
    g_ppg.invalidar();
    g_ampIR  = Calibracion::AMP_INICIAL;
    g_ampRed = Calibracion::AMP_INICIAL;
    aplicarAmplitudes();
  }

  if (!g_dedo) {
    ondaPush(0);
    return;
  }

  g_ppg.procesar(red, ir);
  if (ir  > g_maxIR)  { g_maxIR  = ir; }
  if (red > g_maxRed) { g_maxRed = red; }
  if (++g_cntAgc >= 100) {
    g_cntAgc = 0;
    agcLed();
  }
  ondaPush(g_ppg.valorOnda());
}
}  // namespace

void oximetroIniciar(float fsNominal) {
  Wire.setPins(Config::PIN_SDA, Config::PIN_SCL);
  g_fsEst = fsNominal;
  g_ppg.iniciar(fsNominal);
}

void oximetroProcesar() {
  const uint32_t ahora = millis();

  if (!g_sensorOk) {
    if (ahora - g_ultIntentoMs >= 2000) {
      g_ultIntentoMs = ahora;
      if (iniciarHardware()) {
        g_sensorOk     = true;
        g_dedo         = false;
        g_cntOn        = 0;
        g_cntOff       = 0;
        g_ultMuestraMs = ahora;
        g_ppg.iniciar(g_fsEst);
        g_ppg.invalidar();
      }
    }
    return;
  }

  const uint16_t pendientes = g_sensor.check();
  if (pendientes >= 30) {
    // FIFO al borde de desborde: no usar esta ventana para estimar la tasa real.
    g_ventValida = false;
  }
  while (g_sensor.available()) {
    const uint32_t red = g_sensor.getFIFORed();
    const uint32_t ir  = g_sensor.getFIFOIR();
    g_sensor.nextSample();
    procesarMuestra(red, ir);
    g_nVent++;
    g_ultMuestraMs = ahora;
  }

  const uint32_t us = micros();
  if (static_cast<uint32_t>(us - g_t0VentUs) >= 20000000UL) {
    const float fs = static_cast<float>(g_nVent) * 1.0e6f /
                     static_cast<float>(static_cast<uint32_t>(us - g_t0VentUs));
    if (g_ventValida && fs > 90.0f && fs < 110.0f) {
      g_fsEst += 0.5f * (fs - g_fsEst);
      g_ppg.dtMs = 1000.0f / g_fsEst;
    }
    g_nVent      = 0;
    g_t0VentUs   = us;
    g_ventValida = true;
  }

  if (ahora - g_ultMuestraMs > 1000) {
    g_sensorOk = false;
  }
}

bool oximetroOk() {
  return g_sensorOk;
}

bool oximetroDedo() {
  return g_dedo;
}

const Ppg& oximetroPpg() {
  return g_ppg;
}
