/**
 * @file    Tranqui.ino
 * @brief   Centro de monitoreo biosensorial en tiempo real para ESP32-S3.
 * @version 2.2
 * @authors Emanuel Domínguez, Rodrigo Maldonado, Rodrigo Guandique
 *
 * @details
 * Punto de entrada. La lógica está modularizada bajo
 * src/ para separar calibración, algoritmos puros, drivers de sensores y red.
 *
 * Librerías requeridas en Arduino IDE:
 *  - SparkFun MAX3010x Pulse and Proximity Sensor Library
 *  - ESPAsyncWebServer y AsyncTCP (forks de ESP32Async)
 *
 * Placa recomendada: ESP32S3 Dev Module (CDC On Boot según necesidad de Serial).
 */

#include "src/app/sistema.h"

void setup() {
  sistemaIniciar();
}

void loop() {
  // Sin uso: FreeRTOS ejecuta las tareas en Core 0 y Core 1.
}
