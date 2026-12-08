#pragma once

#include <stdint.h>

/**
 * @file hardware_config.h
 * @brief Definición de pines, parámetros de red WiFi y temporización de hardware.
 * @note Modificar este archivo si cambia el cableado de la placa ESP32-S3 o la red AP.
 */

namespace Config {

/// @name Red WiFi (modo Access Point)
/// @{
static const     char    WIFI_SSID[]       = "ESP32_Monitoreo";
static const     char    WIFI_PASS[]       = "12345678";  ///< Cambiar por una clave única antes de cualquier despliegue real.
static constexpr uint8_t WIFI_CANAL        = 6;
static constexpr uint8_t WIFI_MAX_CLIENTES = 4;
/// @}

/// @name Pines de sensores y actuadores (ESP32-S3)
/// @{
static constexpr int PIN_SDA    = 8;   ///< Bus I2C SDA -> MAX30102.
static constexpr int PIN_SCL    = 9;   ///< Bus I2C SCL -> MAX30102.
static constexpr int PIN_FSR    = 4;   ///< Entrada analógica ADC1 (compatible con WiFi activo).
static constexpr int PIN_MOTOR  = 6;   ///< Salida digital hacia transistor de motor vibrador.
static constexpr int PIN_BUZZER = 7;   ///< Buzzer activo: nivel alto.
/// @}

/// @name Tareas FreeRTOS y muestreo
/// @{
static constexpr float    FS_NOMINAL        = 100.0f; ///< 400 sps internos / promedio de 4 = 100 Hz.
static constexpr uint32_t ADQ_PERIODO_MS    = 5;      ///< Ciclo de tarea de adquisición (200 Hz).
static constexpr uint32_t WEB_PERIODO_MS    = 100;    ///< Ciclo de envío SSE al navegador (10 Hz).
static constexpr uint8_t  ONDA_BUFFER_N     = 64;     ///< Potencia de 2 para anillo sin módulo (%).
/// @}

}  // namespace Config
