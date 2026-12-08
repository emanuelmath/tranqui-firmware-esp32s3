#pragma once

#include <stdint.h>

/**
 * @file respiracion_448.h
 * @brief Control no bloqueante de respiración 4-4-8 y aviso sonoro.
 */

/// Inicia o reinicia el ciclo en la fase de inhalación.
void respiracionIniciar();

/// Detiene el ciclo y solicita apagar el aviso sonoro de guía.
void respiracionDetener();

/// Avanza la máquina de estados. Llamar desde la tarea de adquisición.
void respiracionProcesar();

/// Copia una instantánea coherente del estado para la telemetría.
void respiracionLeerEstado(bool* activa, uint8_t* fase, uint8_t* segundosRestantes);
