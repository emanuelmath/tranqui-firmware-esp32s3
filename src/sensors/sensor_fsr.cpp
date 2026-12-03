#include "sensor_fsr.h"
#include "../config/calibracion.h"
#include "../config/hardware_config.h"
#include "../device/actuadores.h"
#include "../domain/fuerza_math.h"
#include <Arduino.h>
#include <math.h>

namespace {
float   g_vf         = 0.0f;
float   g_fuerzaN    = 0.0f;
bool    g_fuerzaAlta = false;
uint8_t g_cntAlta    = 0;
}  // namespace

void fsrIniciar() {
  analogReadResolution(12);
  analogSetPinAttenuation(Config::PIN_FSR, ADC_11db);  // Rango aproximado de 0 a 3.1 V.
  pinMode(Config::PIN_FSR, INPUT);
}

void fsrProcesar() {
  uint32_t suma = 0;
  for (int i = 0; i < 16; i++) {
    suma += analogReadMilliVolts(Config::PIN_FSR);
  }
  g_vf += 0.4f * (static_cast<float>(suma) * (1.0f / 16.0f) - g_vf);

  float uS = 0.0f;
  if (g_vf > 40.0f) {  // Por debajo de 40 mV está la zona muerta del ADC en ESP32-S3.
    const float v = fminf(g_vf, Calibracion::VCC_MV - 20.0f);
    uS = 1.0e6f * v / (Calibracion::R_FIJA_OHM * (Calibracion::VCC_MV - v));
  }
  g_fuerzaN = conductanciaAFuerza(uS);

  if (!g_fuerzaAlta) {
    if (g_fuerzaN > Calibracion::FUERZA_LIMITE_N) {
      if (++g_cntAlta >= 2) {
        g_fuerzaAlta = true;
      }
    } else {
      g_cntAlta = 0;
    }
  } else if (g_fuerzaN < Calibracion::FUERZA_LIMITE_N * Calibracion::FUERZA_HIST) {
    g_fuerzaAlta = false;
    g_cntAlta    = 0;
  }

  actuadoresAplicar(g_fuerzaAlta);
}

float fsrFuerzaN() {
  return g_fuerzaN;
}

bool fsrAlertaActiva() {
  return g_fuerzaAlta;
}
