#include "Nastaveni.h"

#include <ArduinoJson.h>

namespace {

constexpr size_t MAX_JMENO = 20;
constexpr size_t MAX_NAZEV = 16;
constexpr size_t MAX_EMOJI = 8;  // jedno emoji může být složené z několika znaků

// Ořízne mezery a řídicí znaky na krajích a nechá nejvýš `max` celých znaků UTF-8.
std::string uprav(const char *vstup, size_t max, const std::string &vychozi) {
  std::string text = vstup;
  const auto jeMezera = [](char c) { return static_cast<unsigned char>(c) <= ' '; };
  while (!text.empty() && jeMezera(text.back())) text.pop_back();
  size_t zacatek = 0;
  while (zacatek < text.size() && jeMezera(text[zacatek])) zacatek++;
  text.erase(0, zacatek);

  size_t znaku = 0;
  for (size_t i = 0; i < text.size(); i++) {
    const bool zacatekZnaku = (static_cast<unsigned char>(text[i]) & 0xC0) != 0x80;
    if (zacatekZnaku && ++znaku > max) {
      text.erase(i);
      break;
    }
  }
  return text.empty() ? vychozi : text;
}

bool jeBarva(const char *text) {
  const std::string barva = text;
  return barva.size() == 7 && barva[0] == '#' &&
         barva.find_first_not_of("0123456789abcdefABCDEF", 1) == std::string::npos;
}

uint8_t omez(long cislo, uint8_t max) {
  return cislo < 1 ? 1 : cislo > max ? max : static_cast<uint8_t>(cislo);
}

}  // namespace

Nastaveni::Nastaveni() {
  const Kus vychozi[PUKU] = {{"🥾", "Boty"}, {"🧥", "Bunda"}, {"🧢", "Čepice"}, {"🧣", "Šála"}, {"👕", "Mikina"}};
  sady[0].jmeno = "Dítě 1";
  sady[0].barva = "#ff7eb6";
  sady[1].jmeno = "Dítě 2";
  sady[1].barva = "#5aa9ff";
  for (Sada &sada : sady) {
    for (uint8_t i = 0; i < PUKU; i++) sada.kusy[i] = vychozi[i];
  }
}

std::string Nastaveni::doJson() const {
  JsonDocument dokument;
  dokument["casovacMin"] = casovacMin;
  for (uint8_t s = 0; s < SAD; s++) {
    JsonObject sada = dokument["sady"].add<JsonObject>();
    sada["id"] = std::string(1, static_cast<char>('a' + s));
    sada["jmeno"] = sady[s].jmeno;
    sada["barva"] = sady[s].barva;
    sada["pocet"] = sady[s].pocet;
    for (const Kus &k : sady[s].kusy) {
      JsonObject kus = sada["puky"].add<JsonObject>();
      kus["emoji"] = k.emoji;
      kus["nazev"] = k.nazev;
    }
  }
  std::string json;
  serializeJson(dokument, json);
  return json;
}

bool Nastaveni::zJson(const std::string &json) {
  JsonDocument dokument;
  if (deserializeJson(dokument, json) != DeserializationError::Ok) {
    return false;
  }
  const Nastaveni vychozi;
  Nastaveni nove;
  if (!dokument["casovacMin"].is<long>() || dokument["sady"].size() != SAD) {
    return false;
  }
  nove.casovacMin = omez(dokument["casovacMin"].as<long>(), MAX_CASOVAC_MIN);

  for (uint8_t s = 0; s < SAD; s++) {
    JsonVariantConst sada = dokument["sady"][s];
    if (!sada["jmeno"].is<const char *>() || !sada["barva"].is<const char *>() || !jeBarva(sada["barva"]) ||
        !sada["pocet"].is<long>() || sada["puky"].size() != PUKU) {
      return false;
    }
    nove.sady[s].jmeno = uprav(sada["jmeno"], MAX_JMENO, vychozi.sady[s].jmeno);
    nove.sady[s].barva = sada["barva"].as<const char *>();
    nove.sady[s].pocet = omez(sada["pocet"].as<long>(), PUKU);
    for (uint8_t i = 0; i < PUKU; i++) {
      JsonVariantConst kus = sada["puky"][i];
      if (!kus["emoji"].is<const char *>() || !kus["nazev"].is<const char *>()) {
        return false;
      }
      nove.sady[s].kusy[i].emoji = uprav(kus["emoji"], MAX_EMOJI, vychozi.sady[s].kusy[i].emoji);
      nove.sady[s].kusy[i].nazev = uprav(kus["nazev"], MAX_NAZEV, vychozi.sady[s].kusy[i].nazev);
    }
  }
  *this = nove;
  return true;
}

uint32_t Nastaveni::verze() const {
  uint32_t hash = 2166136261u;  // FNV-1a
  for (const char c : doJson()) {
    hash = (hash ^ static_cast<uint8_t>(c)) * 16777619u;
  }
  return hash;
}
