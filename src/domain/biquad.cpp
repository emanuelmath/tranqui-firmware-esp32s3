#include "biquad.h"
#include <math.h>

static constexpr float PI_F = 3.14159265f;

void Biquad::pasaBajos(float fs, float fc, float q) {
  const float w  = 2.0f * PI_F * fc / fs;
  const float c  = cosf(w);
  const float al = sinf(w) / (2.0f * q);
  const float a0 = 1.0f + al;

  b0 = (1.0f - c) * 0.5f / a0;
  b1 = (1.0f - c) / a0;
  b2 = b0;
  a1 = -2.0f * c / a0;
  a2 = (1.0f - al) / a0;
}

void Biquad::pasaAltos(float fs, float fc, float q) {
  const float w  = 2.0f * PI_F * fc / fs;
  const float c  = cosf(w);
  const float al = sinf(w) / (2.0f * q);
  const float a0 = 1.0f + al;

  b0 = (1.0f + c) * 0.5f / a0;
  b1 = -(1.0f + c) / a0;
  b2 = b0;
  a1 = -2.0f * c / a0;
  a2 = (1.0f - al) / a0;
}

void Biquad::limpiar() {
  z1 = 0.0f;
  z2 = 0.0f;
}

void Biquad::primar(float x0) {
  // Inicializa el estado interno al valor DC para evitar el salto transitorio del pasa-altos.
  z2 = b2 * x0;
  z1 = b1 * x0 + z2;
}
