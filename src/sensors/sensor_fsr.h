#pragma once

/**
 * @file sensor_fsr.h
 * @brief Lectura de fuerza mediante FSR 402 en divisor resistivo.
 */

void  fsrIniciar();
void  fsrProcesar();
float fsrFuerzaN();
bool  fsrAlertaActiva();
