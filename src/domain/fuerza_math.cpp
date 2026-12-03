#include "fuerza_math.h"
#include "../config/calibracion.h"

float conductanciaAFuerza(float uS) {
  using Calibracion::TABLA_FSR;
  using Calibracion::TABLA_FSR_N;

  if (uS <= TABLA_FSR[0].uS) {
    return TABLA_FSR[0].N;
  }
  for (size_t i = 1; i < TABLA_FSR_N; i++) {
    if (uS <= TABLA_FSR[i].uS) {
      const float t = (uS - TABLA_FSR[i - 1].uS) / (TABLA_FSR[i].uS - TABLA_FSR[i - 1].uS);
      return TABLA_FSR[i - 1].N + t * (TABLA_FSR[i].N - TABLA_FSR[i - 1].N);
    }
  }
  return TABLA_FSR[TABLA_FSR_N - 1].N;
}
