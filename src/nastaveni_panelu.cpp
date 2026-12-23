#include "nastaveni_panelu.h"

#include <Arduino.h>
#include <Preferences.h>

namespace {
constexpr char PROSTOR[] = "oblekacek";
constexpr char KLIC[] = "nastaveni";
}  // namespace

Nastaveni nactiNastaveni() {
  Nastaveni nastaveni;
  Preferences pamet;
  if (pamet.begin(PROSTOR, true)) {
    if (pamet.isKey(KLIC) && !nastaveni.zJson(pamet.getString(KLIC).c_str())) {
      Serial.println("Uložené nastavení nejde přečíst, používám výchozí.");
    }
    pamet.end();
  }
  return nastaveni;
}

bool ulozNastaveni(const Nastaveni &nastaveni) {
  Preferences pamet;
  if (!pamet.begin(PROSTOR, false)) {
    return false;
  }
  const bool ulozeno = pamet.putString(KLIC, nastaveni.doJson().c_str()) > 0;
  pamet.end();
  return ulozeno;
}

void pouzijNastaveni(const Nastaveni &nastaveni, Panel &panel) {
  panel.nastavDobuZhasnuti(nastaveni.casovacMin * 60UL * 1000UL);
  for (uint8_t s = 0; s < Nastaveni::SAD; s++) {
    panel.nastavPocetPuku(s, nastaveni.sady[s].pocet);
  }
}
