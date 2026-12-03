#include "estado_compartido.h"
#include "../config/hardware_config.h"
#include <Arduino.h>

namespace {
Telemetria   g_tel;
portMUX_TYPE g_mux = portMUX_INITIALIZER_UNLOCKED;

int16_t  g_onda[Config::ONDA_BUFFER_N] = {0};
uint32_t g_ondaH = 0;
uint32_t g_ondaT = 0;
}  // namespace

void ondaPush(int16_t v) {
  portENTER_CRITICAL(&g_mux);
  g_onda[g_ondaH & (Config::ONDA_BUFFER_N - 1)] = v;
  g_ondaH++;
  portEXIT_CRITICAL(&g_mux);
}

size_t ondaDrain(int16_t* out, size_t maxN) {
  size_t n = 0;
  portENTER_CRITICAL(&g_mux);
  if ((g_ondaH - g_ondaT) > maxN) {
    // Si el navegador o la tarea web se atrasan, descarta las muestras más viejas.
    g_ondaT = g_ondaH - maxN;
  }
  while (g_ondaT != g_ondaH) {
    out[n++] = g_onda[g_ondaT++ & (Config::ONDA_BUFFER_N - 1)];
  }
  portEXIT_CRITICAL(&g_mux);
  return n;
}

void publicarTelemetria(const Telemetria& t) {
  portENTER_CRITICAL(&g_mux);
  g_tel = t;
  portEXIT_CRITICAL(&g_mux);
}

Telemetria leerTelemetria() {
  Telemetria t;
  portENTER_CRITICAL(&g_mux);
  t = g_tel;
  portEXIT_CRITICAL(&g_mux);
  return t;
}
