#include <Arduino.h>
#include <Tlacitko.h>

#include "piny.h"
#include "puk.h"
#include "sit.h"

// Zatím jen puk 1 sady A.
constexpr uint8_t PIN_TLACITKA = PINY_TLACITEK[0][0];
constexpr uint8_t PIN_LED = PINY_LED[0][0];

Tlacitko tlacitko;
bool splneno = false;

bool jePukSplneny() {
  return splneno;
}

void prepniPuk() {
  splneno = !splneno;
  digitalWrite(PIN_LED, splneno ? HIGH : LOW);
  Serial.printf("Puk A1: %s\n", splneno ? "Splněno" : "Nesplněno");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TLACITKA, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  Serial.println("Oblékáček běží, zmáčkni tlačítko A1.");
  pripravSit();
}

void loop() {
  const bool sepnuto = digitalRead(PIN_TLACITKA) == LOW;
  if (tlacitko.aktualizuj(sepnuto, millis())) {
    prepniPuk();
  }
  obsluzSit();
  delay(1);
}
