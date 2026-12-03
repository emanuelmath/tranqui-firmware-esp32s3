#pragma once

#include "../domain/telemetria.h"
#include <stddef.h>
#include <stdint.h>

/**
 * @file estado_compartido.h
 * @brief Canal seguro entre Core 1 (adquisición) y Core 0 (servidor web).
 */

void       ondaPush(int16_t v);
size_t     ondaDrain(int16_t* out, size_t maxN);
void       publicarTelemetria(const Telemetria& t);
Telemetria leerTelemetria();
