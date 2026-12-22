#pragma once

#include <Nastaveni.h>
#include <Panel.h>

// Wi-Fi, webová stránka s API a nahrávání firmwaru přes Wi-Fi.
// Bez Wi-Fi nic z toho neběží, ale tlačítka fungují dál.
void pripravSit(Panel &panel, Nastaveni &nastaveni);
void obsluzSit();
