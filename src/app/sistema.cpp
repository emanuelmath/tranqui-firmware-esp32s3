#include "sistema.h"
#include "../config/hardware_config.h"
#include "../device/actuadores.h"
#include "../device/respiracion_448.h"
#include "../health/evaluador_estado.h"
#include "../network/servidor_web.h"
#include "../sensors/sensor_fsr.h"
#include "../sensors/sensor_oximetro.h"
#include <Arduino.h>

namespace {

/**
 * @brief Tarea de adquisición en Core 1 (prioridad 5, ciclo fijo de 5 ms).
 * @details El FSR y la máquina de respiración se atienden a 200 Hz.
 *          Oxímetro, evaluación y publicación se ejecutan a 100 Hz.
 */
void tareaAdquisicion(void* arg) {
  (void)arg;
  TickType_t t0   = xTaskGetTickCount();
  uint32_t   tick = 0;

  for (;;) {
    vTaskDelayUntil(&t0, pdMS_TO_TICKS(Config::ADQ_PERIODO_MS));
    fsrProcesar();
    respiracionProcesar();

    if ((++tick & 1U) == 0) {
      oximetroProcesar();
      evaluarYPublicar();
    }
  }
}

/** @brief Tarea de telemetría web en Core 0 (prioridad 2, ciclo de 100 ms). */
void tareaWeb(void* arg) {
  (void)arg;
  TickType_t t0 = xTaskGetTickCount();

  for (;;) {
    vTaskDelayUntil(&t0, pdMS_TO_TICKS(Config::WEB_PERIODO_MS));
    webEnviarEventos();
  }
}

}  // namespace

void sistemaIniciar() {
  Serial.begin(115200);

  actuadoresIniciar();
  fsrIniciar();
  oximetroIniciar(Config::FS_NOMINAL);
  webIniciar();

  xTaskCreatePinnedToCore(tareaAdquisicion, "adq", 5120, nullptr, 5, nullptr, 1);
  xTaskCreatePinnedToCore(tareaWeb,         "web", 6144, nullptr, 2, nullptr, 0);

  // loop() queda vacío; se elimina su tarea para liberar ~8 KB de RAM.
  vTaskDelete(nullptr);
}
