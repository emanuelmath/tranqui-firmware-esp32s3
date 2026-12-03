#pragma once

#include "biquad.h"
#include "../config/hardware_config.h"
#include <stdint.h>

/**
 * @file ppg.h
 * @brief Procesador de fotopletismografía (PPG): latidos, BPM, HRV y SpO2.
 * @details Mide el tiempo en número de muestras para ser inmune al jitter del bus I2C.
 */

struct Ppg {
  /// @name Filtros y niveles de señal
  /// @{
  Biquad   hpIR;
  Biquad   lpIR;
  Biquad   hpRed;
  Biquad   lpRed;
  float    dtMs         = 1000.0f / Config::FS_NOMINAL;
  float    dcIR         = 0.0f;
  float    dcRed        = 0.0f;
  float    msIR         = 0.0f;
  float    msRed        = 0.0f;
  float    s1           = 0.0f;
  float    s2           = 0.0f;
  float    ultSig       = 0.0f;
  uint32_t n            = 0;
  uint32_t bloqueoHasta = 0;
  /// @}

  /// @name Seguimiento de latidos (anillo circular de 32 IBI)
  /// @{
  bool     tienePrev    = false;
  bool     adj          = false;
  bool     hayAcep      = false;
  uint32_t prevIdx      = 0;
  uint32_t ultAcepIdx   = 0;
  float    prevFrac     = 0.0f;
  float    ibi[32]      = {0};
  bool     cont[32]     = {false};
  uint8_t  nIbi         = 0;
  uint8_t  head         = 0;
  uint8_t  consecRech   = 0;
  uint8_t  nCand        = 0;
  uint16_t hist         = 0;
  /// @}

  /// @name Resultados (-1.0f indica dato no válido)
  /// @{
  float bpm   = -1.0f;
  float spo2  = -1.0f;
  float rmssd = -1.0f;
  float sdnn  = -1.0f;
  /// @}

  void    iniciar(float fs);
  void    resetFiltros(float ir, float red);
  void    reset(float ir, float red);
  void    trasCambioLed(float ir, float red);
  void    invalidar();
  void    procesar(uint32_t red, uint32_t ir);

  float   pi() const;
  bool    latidoReciente(uint32_t maxMuestras) const;
  float   tasaAceptacion() const;
  int16_t valorOnda() const;

 private:
  inline float ibiAt(int i) const { return ibi[(head - nIbi + i) & 31]; }
  float mediana(int k) const;
  void  marcarCandidato(bool aceptado);
  void  registrarPico(uint32_t idx, float frac);
  void  recalcular();
  void  actualizarSpo2();
};
