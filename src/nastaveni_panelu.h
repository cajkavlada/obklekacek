#pragma once

#include <Nastaveni.h>
#include <Panel.h>

// Trvalé uložení nastavení v paměti ESP32 (NVS), přežije vypnutí i nahrání firmwaru.
Nastaveni nactiNastaveni();
bool ulozNastaveni(const Nastaveni &nastaveni);

void pouzijNastaveni(const Nastaveni &nastaveni, Panel &panel);
