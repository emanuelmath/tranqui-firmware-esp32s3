#include "actuadores.h"
#include "../config/hardware_config.h"
#include <Arduino.h>

namespace {
bool g_alertaFuerza = false;
bool g_guiaBuzzer  = false;

void actualizarBuzzer() {
  // Una alarma física nunca puede ser silenciada por la guía respiratoria.
  digitalWrite(Config::PIN_BUZZER, (g_alertaFuerza || g_guiaBuzzer) ? HIGH : LOW);
}
}  // namespace

void actuadoresIniciar() {
  pinMode(Config::PIN_MOTOR, OUTPUT);
  digitalWrite(Config::PIN_MOTOR, LOW);
  pinMode(Config::PIN_BUZZER, OUTPUT);
  g_alertaFuerza = false;
  g_guiaBuzzer = false;
  actualizarBuzzer();
}

void actuadoresAplicar(bool activo) {
  g_alertaFuerza = activo;
  digitalWrite(Config::PIN_MOTOR, activo ? HIGH : LOW);
  actualizarBuzzer();
}

void actuadoresBuzzerGuia(bool activo) {
  g_guiaBuzzer = activo;
  actualizarBuzzer();
}
