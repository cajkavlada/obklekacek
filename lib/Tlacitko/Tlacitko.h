#pragma once

#include <stdint.h>

// Odrušení zákmitů jednoho tlačítka. Nezávisí na Arduinu, aby šlo testovat na počítači.
class Tlacitko {
public:
  explicit Tlacitko(uint32_t dobaUstaleniMs = 20) : dobaUstaleniMs_(dobaUstaleniMs) {}

  // Volat pořád dokola s aktuálním stavem kontaktu a časem z millis().
  // Vrátí true právě jednou za každý stisk.
  bool aktualizuj(bool sepnuto, uint32_t ted);

private:
  uint32_t dobaUstaleniMs_;
  uint32_t posledniZmena_ = 0;
  bool posledniCteni_ = false;
  bool stisknuto_ = false;
};
