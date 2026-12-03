#pragma once

#include "../domain/ppg.h"

/**
 * @file sensor_oximetro.h
 * @brief Controlador del sensor óptico MAX30102/MAX30105, AGC y detección de dedo.
 */

void       oximetroIniciar(float fsNominal);
void       oximetroProcesar();
bool       oximetroOk();
bool       oximetroDedo();
const Ppg& oximetroPpg();
