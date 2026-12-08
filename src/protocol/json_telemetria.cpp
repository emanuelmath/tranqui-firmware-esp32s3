#include "json_telemetria.h"
#include "../config/calibracion.h"
#include <stdio.h>

size_t serializarTelemetriaJson(char* b, size_t cap, const Telemetria& t,
                                const int16_t* w, size_t nw) {
  if (b == nullptr || cap == 0 || (nw > 0 && w == nullptr)) {
    return 0;
  }

  const int len = snprintf(
      b, cap,
      "{\"bpm\":%.1f,\"spo2\":%.1f,\"hrv\":%.0f,\"sdnn\":%.0f,\"pi\":%.2f,\"f\":%.2f,"
      "\"lim\":%.1f,\"q\":%u,\"st\":%u,\"rz\":%u,\"fin\":%u,\"act\":%u,\"ok\":%u,"
      "\"breath\":%u,\"phase\":%u,\"left\":%u,\"w\":[",
      t.bpm, t.spo2, t.rmssd, t.sdnn, t.pi, t.fuerzaN, Calibracion::FUERZA_LIMITE_N,
      static_cast<unsigned>(t.calidad), static_cast<unsigned>(t.estado),
      static_cast<unsigned>(t.razon), static_cast<unsigned>(t.dedo),
      static_cast<unsigned>(t.actuadores), static_cast<unsigned>(t.sensorOk),
      static_cast<unsigned>(t.respiracionActiva),
      static_cast<unsigned>(t.respiracionFase),
      static_cast<unsigned>(t.respiracionRestante));

  if (len < 0 || static_cast<size_t>(len) >= cap) {
    return 0;
  }

  size_t l = static_cast<size_t>(len);
  for (size_t i = 0; i < nw; i++) {
    const int k = snprintf(b + l, cap - l, i ? ",%d" : "%d", static_cast<int>(w[i]));
    if (k < 0 || static_cast<size_t>(k) >= cap - l) {
      return 0;
    }
    l += static_cast<size_t>(k);
  }

  if (cap - l < 3) {
    return 0;
  }
  b[l++] = ']';
  b[l++] = '}';
  b[l]   = '\0';
  return l;
}
