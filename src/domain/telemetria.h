#pragma once

#include <stdint.h>

/**
 * @file telemetria.h
 * @brief Estructuras de datos compartidas y utilidades matemáticas puras.
 */

/// Limita un valor flotante al intervalo [lo, hi].
static inline float clampf(float v, float lo, float hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}

/// Estados globales del dashboard.
enum EstadoSistema : uint8_t {
  ESTADO_NORMAL     = 0,
  ESTADO_PRECAUCION = 1,
  ESTADO_CRITICO    = 2
};

/// Códigos de causa asociados al estado actual.
enum RazonEstado : uint8_t {
  RAZON_OK                 = 0,
  RAZON_SENSOR_SIN_RESP    = 1,
  RAZON_SIN_DEDO           = 2,
  RAZON_SENAL_DEBIL        = 3,
  RAZON_FUERZA_EXCEDIDA    = 4,
  RAZON_FISIO_FUERA_RANGO  = 5
};

/** @brief Paquete de telemetría copiado de forma atómica entre núcleos. */
struct Telemetria {
  float   bpm        = -1.0f;
  float   spo2       = -1.0f;
  float   rmssd      = -1.0f;
  float   sdnn       = -1.0f;
  float   pi         = 0.0f;
  float   fuerzaN    = 0.0f;
  uint8_t calidad    = 0;
  uint8_t estado     = ESTADO_NORMAL;
  uint8_t razon      = RAZON_OK;
  bool    dedo       = false;
  bool    actuadores = false;
  bool    sensorOk   = false;

  // Estado de la guía 4-4-8: 0 inhalar, 1 sostener, 2 exhalar.
  bool    respiracionActiva    = false;
  uint8_t respiracionFase      = 0;
  uint8_t respiracionRestante  = 0;
};
