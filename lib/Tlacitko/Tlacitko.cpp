#include "Tlacitko.h"

bool Tlacitko::aktualizuj(bool sepnuto, uint32_t ted) {
  if (sepnuto != posledniCteni_) {
    posledniCteni_ = sepnuto;
    posledniZmena_ = ted;
  }

  // Změna platí, až když kontakt vydrží v klidu celou dobu ustálení.
  if (sepnuto == stisknuto_ || ted - posledniZmena_ < dobaUstaleniMs_) {
    return false;
  }

  stisknuto_ = sepnuto;
  return stisknuto_;
}
