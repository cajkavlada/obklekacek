#include <Arduino.h>
#include <Panel.h>
#include <Tlacitko.h>

#include "nastaveni_panelu.h"
#include "piny.h"
#include "sit.h"

static_assert(POCET_SAD == Panel::SAD, "Počet sad v piny.h a v Panel.h se liší");

// Zatím jen jednobarevný režim: každý puk má vlastní LED.
constexpr uint8_t PUKU_V_SADE = MAX_PUKU_JEDNOBAREVNY;
static_assert(PUKU_V_SADE == Nastaveni::PUKU, "Počet puků v piny.h a v Nastaveni.h se liší");

Nastaveni nastaveni;
Panel panel(PUKU_V_SADE, 0);  // počty puků a časovač doplní nastavení v setup()
Tlacitko tlacitka[POCET_SAD][PUKU_V_SADE];

void vypisStisk(uint8_t sada, uint8_t puk) {
  Serial.printf("Puk %c%u: %s\n", 'A' + sada, puk + 1, panel.jeSplneno(sada, puk) ? "Splněno" : "Nesplněno");
  if (panel.oslava(sada) == Panel::Oslava::Velka) {
    Serial.println("Velká oslava!");
  } else if (panel.oslava(sada) == Panel::Oslava::Sady) {
    Serial.printf("Oslava sady %c!\n", 'A' + sada);
  }
}

void setup() {
  Serial.begin(115200);
  for (uint8_t s = 0; s < POCET_SAD; s++) {
    for (uint8_t p = 0; p < PUKU_V_SADE; p++) {
      pinMode(PINY_TLACITEK[s][p], INPUT_PULLUP);
      pinMode(PINY_LED[s][p], OUTPUT);
      digitalWrite(PINY_LED[s][p], LOW);
    }
  }
  Serial.println("Oblékáček běží.");
  nastaveni = nactiNastaveni();
  pouzijNastaveni(nastaveni, panel);
  pripravSit(panel, nastaveni);
}

void loop() {
  const uint32_t ted = millis();
  for (uint8_t s = 0; s < POCET_SAD; s++) {
    for (uint8_t p = 0; p < PUKU_V_SADE; p++) {
      const bool sepnuto = digitalRead(PINY_TLACITEK[s][p]) == LOW;
      if (tlacitka[s][p].aktualizuj(sepnuto, ted)) {
        // Neaktivní puk panel odmítne.
        if (panel.prepni(s, p, ted)) {
          vypisStisk(s, p);
        }
      }
    }
  }

  panel.aktualizuj(ted);
  for (uint8_t s = 0; s < POCET_SAD; s++) {
    for (uint8_t p = 0; p < PUKU_V_SADE; p++) {
      digitalWrite(PINY_LED[s][p], panel.sviti(s, p, ted) ? HIGH : LOW);
    }
  }

  obsluzSit();
  delay(1);
}
