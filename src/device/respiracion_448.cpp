#include "respiracion_448.h"
#include "actuadores.h"
#include <Arduino.h>

namespace {
static const uint32_t DURACION_MS[3] = {4000U, 4000U, 8000U};
static const uint32_t PULSO_BUZZER_MS = 120U;

portMUX_TYPE g_mux = portMUX_INITIALIZER_UNLOCKED;
bool     g_activa       = false;
uint8_t  g_fase         = 0;  // 0 inhalar, 1 sostener, 2 exhalar.
uint32_t g_inicioFaseMs = 0;
uint8_t  g_restante     = 0;
}  // namespace

void respiracionIniciar() {
  const uint32_t ahora = millis();
  portENTER_CRITICAL(&g_mux);
  g_activa       = true;
  g_fase         = 0;
  g_inicioFaseMs = ahora;
  g_restante     = 4;
  portEXIT_CRITICAL(&g_mux);
}

void respiracionDetener() {
  portENTER_CRITICAL(&g_mux);
  g_activa   = false;
  g_restante = 0;
  portEXIT_CRITICAL(&g_mux);
}

void respiracionProcesar() {
  const uint32_t ahora = millis();
  bool    activa;
  bool    buzzerGuia = false;
  uint8_t fase = 0;
  uint8_t restante = 0;

  portENTER_CRITICAL(&g_mux);
  if (g_activa) {
    uint32_t transcurrido = static_cast<uint32_t>(ahora - g_inicioFaseMs);
    while (transcurrido >= DURACION_MS[g_fase]) {
      g_inicioFaseMs += DURACION_MS[g_fase];
      g_fase = static_cast<uint8_t>((g_fase + 1U) % 3U);
      transcurrido = static_cast<uint32_t>(ahora - g_inicioFaseMs);
    }

    const uint32_t restanteMs = DURACION_MS[g_fase] - transcurrido;
    g_restante = static_cast<uint8_t>((restanteMs + 999U) / 1000U);
    buzzerGuia = transcurrido < PULSO_BUZZER_MS;
  } else {
    g_restante = 0;
  }

  activa   = g_activa;
  fase     = g_fase;
  restante = g_restante;
  portEXIT_CRITICAL(&g_mux);

  // Esta función solo se ejecuta desde Core 1. La alarma de fuerza tiene prioridad.
  actuadoresBuzzerGuia(activa && buzzerGuia);
  (void)fase;
  (void)restante;
}

void respiracionLeerEstado(bool* activa, uint8_t* fase, uint8_t* segundosRestantes) {
  portENTER_CRITICAL(&g_mux);
  if (activa != nullptr) {
    *activa = g_activa;
  }
  if (fase != nullptr) {
    *fase = g_fase;
  }
  if (segundosRestantes != nullptr) {
    *segundosRestantes = g_restante;
  }
  portEXIT_CRITICAL(&g_mux);
}
