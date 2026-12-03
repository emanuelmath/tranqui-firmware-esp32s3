#pragma once

#include "../domain/telemetria.h"
#include <stddef.h>
#include <stdint.h>

/**
 * @file json_telemetria.h
 * @brief Serialización JSON de telemetría sin asignación dinámica de memoria.
 */

size_t serializarTelemetriaJson(char* b, size_t cap, const Telemetria& t,
                                const int16_t* w, size_t nw);
