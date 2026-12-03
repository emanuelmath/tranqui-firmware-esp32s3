#pragma once

/**
 * @file biquad.h
 * @brief Filtro digital IIR de segundo orden (biquad) en forma transpuesta directa II.
 */

struct Biquad {
  float b0 = 1.0f;
  float b1 = 0.0f;
  float b2 = 0.0f;
  float a1 = 0.0f;
  float a2 = 0.0f;
  float z1 = 0.0f;
  float z2 = 0.0f;

  void pasaBajos(float fs, float fc, float q = 0.70710678f);
  void pasaAltos(float fs, float fc, float q = 0.70710678f);

  inline float proceso(float x) {
    const float y = b0 * x + z1;
    z1 = b1 * x - a1 * y + z2;
    z2 = b2 * x - a2 * y;
    return y;
  }

  void limpiar();
  void primar(float x0);
};
