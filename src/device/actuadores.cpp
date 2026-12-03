#include "actuadores.h"
#include "../config/hardware_config.h"
#include <Arduino.h>

void actuadoresIniciar() {
  pinMode(Config::PIN_MOTOR, OUTPUT);
  digitalWrite(Config::PIN_MOTOR, LOW);
  pinMode(Config::PIN_BUZZER, OUTPUT);
  digitalWrite(Config::PIN_BUZZER, LOW);
}

void actuadoresAplicar(bool activo) {
  const uint8_t nivel = activo ? HIGH : LOW;
  digitalWrite(Config::PIN_MOTOR, nivel);
  digitalWrite(Config::PIN_BUZZER, nivel);
}
