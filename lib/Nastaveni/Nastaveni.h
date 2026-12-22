#pragma once

#include <stdint.h>

#include <string>

// Nastavení panelu, které se mění v aplikaci. Bez závislosti na Arduinu, aby šlo testovat na počítači.
struct Nastaveni {
  static constexpr uint8_t SAD = 2;
  static constexpr uint8_t PUKU = 5;  // nejvíc puků na sadu v jednobarevném režimu
  static constexpr uint8_t MAX_CASOVAC_MIN = 60;

  struct Kus {
    std::string emoji;
    std::string nazev;
  };

  struct Sada {
    std::string jmeno;
    std::string barva;  // #rrggbb
    uint8_t pocet = PUKU;
    Kus kusy[PUKU];
  };

  uint8_t casovacMin = 5;
  Sada sady[SAD];

  Nastaveni();  // výchozí hodnoty

  std::string doJson() const;

  // Převezme celé nastavení z JSON. Dlouhé texty a čísla mimo rozsah ořízne, prázdné texty
  // nahradí výchozími. Když v JSON něco chybí nebo má špatný typ, vrátí false a nic nezmění.
  bool zJson(const std::string &json);

  // Mění se s obsahem, aplikace podle ní pozná, že má načíst nové nastavení.
  uint32_t verze() const;
};
