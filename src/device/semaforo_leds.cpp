#include "semaforo_leds.h"
#include "../config/hardware_config.h"
#include <Arduino.h>

namespace {
inline void escribirLed(int pin, bool on) {
  digitalWrite(pin, (on == Config::LED_ACTIVO_ALTO) ? HIGH : LOW);
}
}  // namespace

void ledsIniciar() {
  pinMode(Config::PIN_LED_VERDE, OUTPUT);
  pinMode(Config::PIN_LED_AMARILLO, OUTPUT);
  pinMode(Config::PIN_LED_ROJO, OUTPUT);
}

void ledsProbar() {
  escribirLed(Config::PIN_LED_VERDE, true);
  escribirLed(Config::PIN_LED_AMARILLO, true);
  escribirLed(Config::PIN_LED_ROJO, true);
  delay(400);
  escribirLed(Config::PIN_LED_VERDE, false);
  escribirLed(Config::PIN_LED_AMARILLO, false);
  escribirLed(Config::PIN_LED_ROJO, false);
}

void ledsActualizar(const Telemetria& t) {
  const uint32_t ahora  = millis();
  const bool     lento  = ((ahora / Config::LED_SEMIPERIODO_LENTO_MS)  & 1U) == 0U;
  const bool     rapido = ((ahora / Config::LED_SEMIPERIODO_RAPIDO_MS) & 1U) == 0U;

  bool verde    = false;
  bool amarillo = false;
  bool rojo     = false;

  switch (t.estado) {
    case ESTADO_CRITICO:
      rojo = (t.razon == RAZON_FISIO_FUERA_RANGO) ? rapido : true;
      break;
    case ESTADO_PRECAUCION:
      amarillo = (t.razon == RAZON_SENSOR_SIN_RESP) ? lento : true;
      break;
    default:
      verde = true;
      break;
  }

  escribirLed(Config::PIN_LED_VERDE, verde);
  escribirLed(Config::PIN_LED_AMARILLO, amarillo);
  escribirLed(Config::PIN_LED_ROJO, rojo);
}
