#pragma once

#include <stdint.h>

// Herní logika panelu: stav puků, oslavy a časovač zhasnutí.
// Nezávisí na Arduinu ani na způsobu svícení, takže platí pro oba režimy
// a jde testovat na počítači. Čas se předává zvenku (millis()).
class Panel {
public:
  static constexpr uint8_t SAD = 2;
  static constexpr uint8_t MAX_PUKU = 7;
  static constexpr uint32_t OSLAVA_SADY_MS = 3000;
  static constexpr uint32_t VELKA_OSLAVA_MS = 6000;

  enum class Oslava : uint8_t { Zadna, Sady, Velka };

  Panel(uint8_t pukuVSade, uint32_t dobaZhasnutiMs);

  // Přebývající puky zhasne a přestane je počítat do splněné sady.
  void nastavPocetPuku(uint8_t sada, uint8_t pocet);
  void nastavDobuZhasnuti(uint32_t ms) { dobaZhasnutiMs_ = ms; }

  uint8_t pocetPuku(uint8_t sada) const { return pocet_[sada]; }
  bool jeSplneno(uint8_t sada, uint8_t puk) const { return splneno_[sada][puk]; }

  // Krátký stisk: přepne puk, prodlouží časovač a případně spustí oslavu.
  // Vrátí false, když takový aktivní puk neexistuje.
  bool prepni(uint8_t sada, uint8_t puk, uint32_t ted);

  // Akce z aplikace.
  bool splnVse(uint8_t sada, uint32_t ted);  // celá sada Splněno, s oslavou
  bool vynulujSadu(uint8_t sada);            // celá sada Nesplněno
  void zhasni();                             // celý panel Nesplněno
  void spustVelkouOslavu(uint32_t ted);      // jen efekt, stav puků nemění

  // Volat pořád dokola: ukončuje oslavy a po uplynutí časovače vše vynuluje.
  void aktualizuj(uint32_t ted);

  // Má puk právě svítit? Během oslavy vrací efekt, jinak stav Splněno.
  bool sviti(uint8_t sada, uint8_t puk, uint32_t ted) const;

  Oslava oslava(uint8_t sada) const { return oslava_[sada]; }

  // Zbývající čas do zhasnutí, 0 když není nic Splněno.
  uint32_t zbyvaMs(uint32_t ted) const;

private:
  bool jeSadaSplnena(uint8_t sada) const;
  bool jeNecoSplneno() const;
  void ukonciOslavu(uint8_t sada);
  void oslavSplnenouSadu(uint8_t sada, uint32_t ted);

  uint8_t pocet_[SAD];
  uint32_t dobaZhasnutiMs_;
  uint32_t posledniStisk_ = 0;
  bool splneno_[SAD][MAX_PUKU] = {};
  Oslava oslava_[SAD] = {};
  uint32_t zacatekOslavy_[SAD] = {};
};
