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

/// Estados globales del semáforo y del dashboard.
enum EstadoSistema : uint8_t {
  ESTADO_NORMAL     = 0,
  ESTADO_PRECAUCION = 1,
  ESTADO_CRITICO    = 2
};

/// Códigos de causa asociados al estado actual.
enum RazonEstado : uint8_t {
  RAZON_OK                 = 0,  ///< Todo operando dentro de rango.
  RAZON_SENSOR_SIN_RESP    = 1,  ///< MAX30102 desconectado o FIFO detenida.
  RAZON_SIN_DEDO           = 2,  ///< No hay dedo sobre el sensor óptico.
  RAZON_SENAL_DEBIL        = 3,  ///< Estabilizando o índice de perfusión/regularidad bajo.
  RAZON_FUERZA_EXCEDIDA    = 4,  ///< Fuerza sobre el FSR supera el límite configurado.
  RAZON_FISIO_FUERA_RANGO  = 5   ///< BPM o SpO2 fuera de rango durante PERSISTENCIA_MS.
};

/**
 * @brief Paquete compacto (~40 bytes) copiado de forma atómica entre núcleos.
 */
struct Telemetria {
  float   bpm        = -1.0f;   ///< Pulso en BPM (-1 si no hay dato válido).
  float   spo2       = -1.0f;   ///< Saturación de oxígeno en % (-1 si no válida).
  float   rmssd      = -1.0f;   ///< Variabilidad cardíaca RMSSD en ms.
  float   sdnn       = -1.0f;   ///< Desviación estándar de intervalos SDNN en ms.
  float   pi         = 0.0f;    ///< Índice de perfusión en %.
  float   fuerzaN    = 0.0f;    ///< Fuerza medida en Newtons.
  uint8_t calidad    = 0;       ///< Calidad global de señal (0 a 100).
  uint8_t estado     = ESTADO_NORMAL;
  uint8_t razon      = RAZON_OK;
  bool    dedo       = false;   ///< Dedo detectado sobre el MAX30102.
  bool    actuadores = false;   ///< Motor vibrador y buzzer activos.
  bool    sensorOk   = false;   ///< Comunicación I2C activa con el oxímetro.
};
