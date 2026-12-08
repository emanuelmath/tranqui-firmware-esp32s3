#pragma once

#include <stddef.h>
#include <stdint.h>

/**
 * @file calibracion.h
 * @brief Parámetros de calibración física y umbrales clínicos.
 * @details Centraliza todas las constantes que requieren ajuste en banco de pruebas
 *          (multímetro, masas patrón y oxímetro de referencia) sin tocar la lógica.
 */

namespace Calibracion {

/// @name Divisor de voltaje y curva del FSR 402
/// Circuito: 3V3 -> FSR -> GPIO4 -> R_FIJA -> GND.
/// @{
static constexpr float VCC_MV          = 3300.0f;   ///< Medir 3V3 real con multímetro.
static constexpr float R_FIJA_OHM      = 10000.0f;  ///< Medir resistencia fija real con multímetro.
static constexpr float FUERZA_LIMITE_N = 6.0f;      ///< Umbral temporal de prueba para motor y buzzer (N).
static constexpr float FUERZA_HIST     = 0.85f;     ///< Histéresis de apagado (85 % del límite).

struct PuntoFSR {
  float uS;  ///< Conductancia en microsiemens: 1e6 / R_fsr.
  float N;   ///< Fuerza equivalente en Newtons (gramos * 0.00980665).
};

/// Puntos ordenados estrictamente de menor a mayor conductancia.
static constexpr PuntoFSR TABLA_FSR[] = {
  {    0.0f,  0.0f},
  {   30.0f,  0.2f},
  {  150.0f,  1.0f},
  {  750.0f,  5.0f},
  { 1500.0f, 10.0f},
  { 3000.0f, 20.0f}
};
static constexpr size_t TABLA_FSR_N = sizeof(TABLA_FSR) / sizeof(TABLA_FSR[0]);

/// @}

/// @name Oxímetro MAX30102: detección de dedo y AGC de corriente LED
/// @{
static constexpr uint32_t IR_DEDO_ON  = 40000;     ///< Cuentas IR mínimas para confirmar dedo.
static constexpr uint32_t IR_DEDO_OFF = 20000;     ///< Cuentas IR bajo las cuales se retira (histéresis).
static constexpr uint8_t  AMP_INICIAL = 0x24;      ///< ~7.2 mA iniciales (0.2 mA por paso).
static constexpr uint8_t  AMP_MIN     = 0x06;
static constexpr uint8_t  AMP_MAX     = 0x7F;
static constexpr float    DC_MIN      = 80000.0f;
static constexpr float    DC_OBJ      = 130000.0f;
static constexpr float    DC_MAX      = 190000.0f;
/// @}

/// @name Procesamiento PPG y curva SpO2
/// SpO2 = A*R^2 + B*R + C (curva base de Maxim; ajustar con oxímetro patrón).
/// @{
static constexpr float    SPO2_A          = -45.060f;
static constexpr float    SPO2_B          =  30.354f;
static constexpr float    SPO2_C          =  94.845f;
static constexpr float    PPG_HP_HZ       = 0.5f;   ///< Corte pasa-altos (elimina deriva DC/respiración).
static constexpr float    PPG_LP_HZ       = 5.0f;   ///< Corte pasa-bajos (atenúa ruido muscular/red).
static constexpr float    PPG_UMBRAL      = 0.6f;   ///< Múltiplo del RMS para validar pico.
static constexpr uint32_t PPG_WARM_LATIDO = 200;    ///< Muestras de estabilización inicial (2 s a 100 Hz).
static constexpr uint32_t PPG_WARM_SPO2   = 600;    ///< Muestras antes de reportar SpO2 (6 s a 100 Hz).
/// @}

/// @name Alertas fisiológicas
/// @{
static constexpr float    BPM_ALTO        = 120.0f;
static constexpr float    BPM_BAJO        = 45.0f;
static constexpr float    SPO2_BAJO       = 90.0f;
static constexpr uint32_t PERSISTENCIA_MS = 5000;   ///< Tiempo sostenido antes de marcar crítico.
/// @}

}  // namespace Calibracion
