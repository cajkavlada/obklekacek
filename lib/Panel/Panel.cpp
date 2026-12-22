#include "Panel.h"

namespace {

uint32_t delkaOslavy(Panel::Oslava oslava) {
  return oslava == Panel::Oslava::Velka ? Panel::VELKA_OSLAVA_MS : Panel::OSLAVA_SADY_MS;
}

// Světlo, které běží po pucích sady.
bool bezi(uint8_t puk, uint8_t pocet, uint32_t t) {
  return (t / 120) % pocet == puk;
}

// Pomalé blikání, nejvýš dvakrát za sekundu.
bool blika(uint32_t t) {
  return (t / 250) % 2 == 1;
}

}  // namespace

Panel::Panel(uint8_t pukuVSade, uint32_t dobaZhasnutiMs) : dobaZhasnutiMs_(dobaZhasnutiMs) {
  for (uint8_t &pocet : pocet_) {
    pocet = pukuVSade > MAX_PUKU ? MAX_PUKU : pukuVSade;
  }
}

void Panel::nastavPocetPuku(uint8_t sada, uint8_t pocet) {
  if (sada >= SAD) {
    return;
  }
  pocet_[sada] = pocet > MAX_PUKU ? MAX_PUKU : pocet;
  for (uint8_t p = pocet_[sada]; p < MAX_PUKU; p++) splneno_[sada][p] = false;
}

bool Panel::prepni(uint8_t sada, uint8_t puk, uint32_t ted) {
  if (sada >= SAD || puk >= pocet_[sada]) {
    return false;
  }
  aktualizuj(ted);

  splneno_[sada][puk] = !splneno_[sada][puk];
  posledniStisk_ = ted;

  // Stisk ukončí běžící oslavu, aby bylo hned vidět, co udělal.
  ukonciOslavu(sada);
  if (jeSadaSplnena(sada)) {
    oslavSplnenouSadu(sada, ted);
  }
  return true;
}

bool Panel::splnVse(uint8_t sada, uint32_t ted) {
  if (sada >= SAD) {
    return false;
  }
  for (uint8_t p = 0; p < pocet_[sada]; p++) splneno_[sada][p] = true;
  posledniStisk_ = ted;
  ukonciOslavu(sada);
  oslavSplnenouSadu(sada, ted);
  return true;
}

bool Panel::vynulujSadu(uint8_t sada) {
  if (sada >= SAD) {
    return false;
  }
  ukonciOslavu(sada);
  for (bool &splneno : splneno_[sada]) splneno = false;
  return true;
}

void Panel::zhasni() {
  for (uint8_t s = 0; s < SAD; s++) vynulujSadu(s);
}

void Panel::spustVelkouOslavu(uint32_t ted) {
  for (uint8_t s = 0; s < SAD; s++) {
    oslava_[s] = Oslava::Velka;
    zacatekOslavy_[s] = ted;
  }
}

void Panel::aktualizuj(uint32_t ted) {
  for (uint8_t s = 0; s < SAD; s++) {
    if (oslava_[s] != Oslava::Zadna && ted - zacatekOslavy_[s] >= delkaOslavy(oslava_[s])) {
      oslava_[s] = Oslava::Zadna;
    }
  }
  if (jeNecoSplneno() && ted - posledniStisk_ >= dobaZhasnutiMs_) {
    zhasni();
  }
}

bool Panel::sviti(uint8_t sada, uint8_t puk, uint32_t ted) const {
  if (puk >= pocet_[sada]) {
    return false;
  }
  const uint32_t t = ted - zacatekOslavy_[sada];
  if (oslava_[sada] == Oslava::Zadna || t >= delkaOslavy(oslava_[sada])) {
    return splneno_[sada][puk];
  }
  if (oslava_[sada] == Oslava::Sady) {
    return t < 1500 ? bezi(puk, pocet_[sada], t) : blika(t);
  }
  // Velká oslava: světla běží proti sobě, pak se sady střídají a nakonec blikají spolu.
  if (t < 2000) {
    return bezi(sada == 0 ? puk : pocet_[sada] - 1 - puk, pocet_[sada], t);
  }
  if (t < 4000) {
    return blika(t) == (sada == 0);
  }
  return blika(t);
}

uint32_t Panel::zbyvaMs(uint32_t ted) const {
  const uint32_t ubehlo = ted - posledniStisk_;
  return jeNecoSplneno() && ubehlo < dobaZhasnutiMs_ ? dobaZhasnutiMs_ - ubehlo : 0;
}

bool Panel::jeSadaSplnena(uint8_t sada) const {
  for (uint8_t p = 0; p < pocet_[sada]; p++) {
    if (!splneno_[sada][p]) return false;
  }
  return pocet_[sada] > 0;
}

bool Panel::jeNecoSplneno() const {
  for (const auto &sada : splneno_) {
    for (bool splneno : sada) {
      if (splneno) return true;
    }
  }
  return false;
}

// Velká oslava běží na obou sadách, proto končí na obou najednou.
void Panel::ukonciOslavu(uint8_t sada) {
  if (oslava_[sada] == Oslava::Velka) {
    for (Oslava &oslava : oslava_) oslava = Oslava::Zadna;
  }
  oslava_[sada] = Oslava::Zadna;
}

void Panel::oslavSplnenouSadu(uint8_t sada, uint32_t ted) {
  if (jeSadaSplnena(0) && jeSadaSplnena(1)) {
    spustVelkouOslavu(ted);
  } else {
    oslava_[sada] = Oslava::Sady;
    zacatekOslavy_[sada] = ted;
  }
}
