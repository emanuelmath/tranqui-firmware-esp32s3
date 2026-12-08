#include "evaluador_estado.h"
#include "../config/calibracion.h"
#include "../device/respiracion_448.h"
#include "../domain/telemetria.h"
#include "../sensors/sensor_fsr.h"
#include "../sensors/sensor_oximetro.h"
#include "../sync/estado_compartido.h"
#include <Arduino.h>
#include <math.h>

void evaluarYPublicar() {
  Telemetria     t;
  const uint32_t ahora = millis();

  t.sensorOk   = oximetroOk();
  t.dedo       = t.sensorOk && oximetroDedo();
  t.fuerzaN    = fsrFuerzaN();
  t.actuadores = fsrAlertaActiva();

  // La respiración es una función independiente de la adquisición PPG.
  respiracionLeerEstado(&t.respiracionActiva,
                        &t.respiracionFase,
                        &t.respiracionRestante);

  if (t.dedo) {
    const Ppg& ppg = oximetroPpg();
    t.pi = ppg.pi();
    if (ppg.latidoReciente(300)) {
      t.bpm   = ppg.bpm;
      t.rmssd = ppg.rmssd;
      t.sdnn  = ppg.sdnn;
    }
    t.spo2 = ppg.spo2;

    const float puntosPerfusion   = fminf(t.pi / 1.0f, 1.0f) * 60.0f;
    const float puntosRegularidad = 40.0f * ppg.tasaAceptacion();
    t.calidad = static_cast<uint8_t>(puntosPerfusion + puntosRegularidad);
  }

  static bool     fisioPrev = false;
  static uint32_t tInicio   = 0;
  const bool fisio = (t.bpm > 0.0f && (t.bpm > Calibracion::BPM_ALTO || t.bpm < Calibracion::BPM_BAJO)) ||
                     (t.spo2 > 0.0f && t.spo2 < Calibracion::SPO2_BAJO);
  if (fisio && !fisioPrev) {
    tInicio = ahora;
  }
  fisioPrev = fisio;

  if (!t.sensorOk) {
    t.estado = ESTADO_PRECAUCION;
    t.razon  = RAZON_SENSOR_SIN_RESP;
  } else if (!t.dedo) {
    t.estado = ESTADO_PRECAUCION;
    t.razon  = RAZON_SIN_DEDO;
  } else if (t.calidad < 40) {
    t.estado = ESTADO_PRECAUCION;
    t.razon  = RAZON_SENAL_DEBIL;
  }

  if (fisio && (ahora - tInicio) >= Calibracion::PERSISTENCIA_MS) {
    t.estado = ESTADO_CRITICO;
    t.razon  = RAZON_FISIO_FUERA_RANGO;
  }
  // La fuerza excedida conserva prioridad sobre cualquier otra condición.
  if (t.actuadores) {
    t.estado = ESTADO_CRITICO;
    t.razon  = RAZON_FUERZA_EXCEDIDA;
  }

  publicarTelemetria(t);
}
