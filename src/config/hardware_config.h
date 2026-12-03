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
static const     char    WIFI_PASS[]       = "12345678";  ///< Mínimo 8 caracteres para WPA2.
static constexpr uint8_t WIFI_CANAL        = 6;           ///< Canales 1, 6 u 11 evitan solapamiento.
static constexpr uint8_t WIFI_MAX_CLIENTES = 4;
/// @}

/// @name Pines de sensores y actuadores (ESP32-S3)
/// @{
static constexpr int PIN_SDA    = 8;   ///< Bus I2C SDA -> MAX30102.
static constexpr int PIN_SCL    = 9;   ///< Bus I2C SCL -> MAX30102.
static constexpr int PIN_FSR    = 4;   ///< Entrada analógica ADC1 (compatible con WiFi activo).
static constexpr int PIN_MOTOR  = 6;   ///< Salida digital hacia transistor de motor vibrador.
static constexpr int PIN_BUZZER = 7;   ///< Salida digital hacia buzzer activo (nivel alto).
/// @}

/// @name Semáforo de estado (3 LEDs con resistencia serie de 220-330 ohm)
/// @{
static constexpr int      PIN_LED_VERDE            = 15;
static constexpr int      PIN_LED_AMARILLO         = 16;
static constexpr int      PIN_LED_ROJO             = 17;
static constexpr bool     LED_ACTIVO_ALTO          = true;  ///< true: GPIO -> R -> LED -> GND.
static constexpr uint16_t LED_SEMIPERIODO_LENTO_MS = 500;   ///< 1 Hz (500 ms ON / 500 ms OFF).
static constexpr uint16_t LED_SEMIPERIODO_RAPIDO_MS= 125;   ///< 4 Hz (125 ms ON / 125 ms OFF).
/// @}

/// @name Tareas FreeRTOS y muestreo
/// @{
static constexpr float    FS_NOMINAL        = 100.0f; ///< 400 sps internos / promedio de 4 = 100 Hz.
static constexpr uint32_t ADQ_PERIODO_MS    = 5;      ///< Ciclo de tarea de adquisición (200 Hz).
static constexpr uint32_t WEB_PERIODO_MS    = 100;    ///< Ciclo de envío SSE al navegador (10 Hz).
static constexpr uint8_t  ONDA_BUFFER_N     = 64;     ///< Potencia de 2 para anillo sin módulo (%).
/// @}

}  // namespace Config
