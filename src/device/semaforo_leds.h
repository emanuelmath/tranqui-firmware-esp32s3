#pragma once

#include "../domain/telemetria.h"

/**
 * @file semaforo_leds.h
 * @brief Semáforo de 3 LEDs sin bloqueos por temporizador.
 */

void ledsIniciar();
void ledsProbar();
void ledsActualizar(const Telemetria& t);
