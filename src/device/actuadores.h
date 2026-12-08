#pragma once

/**
 * @file actuadores.h
 * @brief Control del motor de vibración y del buzzer con arbitraje de alertas.
 */

void actuadoresIniciar();

/**
 * @brief Aplica la alarma de fuerza. Conserva la prioridad de seguridad del buzzer.
 * @param activo true mientras la fuerza supera el umbral con histéresis.
 */
void actuadoresAplicar(bool activo);

/**
 * @brief Solicita una señal breve del buzzer para la guía respiratoria.
 *        La alarma de fuerza siempre tiene prioridad sobre esta señal.
 */
void actuadoresBuzzerGuia(bool activo);
