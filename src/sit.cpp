#include "sit.h"

#include <Arduino.h>
#include <ArduinoOTA.h>
#include <ESPmDNS.h>
#include <WebServer.h>
#include <WiFi.h>
#include <uri/UriBraces.h>

#include "nastaveni_panelu.h"
#include "stranka.h"

#if __has_include("wifi_udaje.h")
#include "wifi_udaje.h"
#else
#warning "Chybí include/wifi_udaje.h, panel poběží bez Wi-Fi. Postup je v README."
#define WIFI_JMENO ""
#define WIFI_HESLO ""
#endif

namespace {

constexpr char NAZEV_V_SITI[] = "oblekacek";
constexpr uint16_t PORT_WEBU = 80;

WebServer server(PORT_WEBU);
Panel *panel = nullptr;
Nastaveni *nastaveni = nullptr;
uint32_t verzeNastaveni = 0;
bool sluzbyBezi = false;
bool pripojeno = false;

const char *nazevOslavy(Panel::Oslava oslava) {
  switch (oslava) {
    case Panel::Oslava::Sady: return "sady";
    case Panel::Oslava::Velka: return "velka";
    default: return "zadna";
  }
}

void posliStav() {
  const uint32_t ted = millis();
  String json = "{\"nastaveni\":" + String(verzeNastaveni) + ",\"zbyvaS\":" +
                String((panel->zbyvaMs(ted) + 999) / 1000) + ",\"sady\":[";
  for (uint8_t s = 0; s < Panel::SAD; s++) {
    if (s > 0) json += ',';
    json += "{\"id\":\"";
    json += static_cast<char>('a' + s);
    json += "\",\"oslava\":\"";
    json += nazevOslavy(panel->oslava(s));
    json += "\",\"puky\":[";
    for (uint8_t p = 0; p < panel->pocetPuku(s); p++) {
      if (p > 0) json += ',';
      json += panel->jeSplneno(s, p) ? "{\"splneno\":true}" : "{\"splneno\":false}";
    }
    json += "]}";
  }
  json += "]}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

void posliNenalezeno() {
  server.send(404, "application/json", "{\"chyba\":\"nenalezeno\"}");
}

// Číslo sady z adresy (a = 0, b = 1). Neplatná hodnota dá Panel::SAD, kterou Panel odmítne.
uint8_t sadaZAdresy() {
  const String sada = server.pathArg(0);
  return sada == "a" ? 0 : sada == "b" ? 1 : Panel::SAD;
}

void odpovez(bool provedeno) {
  if (provedeno) {
    posliStav();
  } else {
    posliNenalezeno();
  }
}

// Puky se v adrese číslují od 1.
void prepniZAplikace() {
  const String puk = server.pathArg(1);
  const bool platny = puk.length() == 1 && puk[0] >= '1' && puk[0] <= '9';
  odpovez(platny && panel->prepni(sadaZAdresy(), puk[0] - '1', millis()));
}

void posliNastaveni() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", nastaveni->doJson().c_str());
}

void prijmiNastaveni() {
  Nastaveni nove;
  if (!nove.zJson(server.arg("plain").c_str())) {
    server.send(400, "application/json", "{\"chyba\":\"neplatné nastavení\"}");
    return;
  }
  if (!ulozNastaveni(nove)) {
    server.send(500, "application/json", "{\"chyba\":\"nastavení se nepodařilo uložit\"}");
    return;
  }
  *nastaveni = nove;
  verzeNastaveni = nove.verze();
  pouzijNastaveni(nove, *panel);
  posliNastaveni();
}

void spustSluzby() {
  server.on("/", HTTP_GET, [] { server.send(200, "text/html; charset=utf-8", STRANKA); });
  server.on("/status", HTTP_GET, posliStav);
  server.on("/nastaveni", HTTP_GET, posliNastaveni);
  server.on("/nastaveni", HTTP_POST, prijmiNastaveni);
  server.on(UriBraces("/puk/{}/{}/toggle"), HTTP_POST, prepniZAplikace);
  server.on(UriBraces("/sada/{}/vse"), HTTP_POST, [] { odpovez(panel->splnVse(sadaZAdresy(), millis())); });
  server.on(UriBraces("/sada/{}/vynulovat"), HTTP_POST, [] { odpovez(panel->vynulujSadu(sadaZAdresy())); });
  server.on("/zhasnout", HTTP_POST, [] {
    panel->zhasni();
    posliStav();
  });
  server.on("/oslava", HTTP_POST, [] {
    panel->spustVelkouOslavu(millis());
    posliStav();
  });
  server.onNotFound(posliNenalezeno);
  server.begin();

  ArduinoOTA.setHostname(NAZEV_V_SITI);
  ArduinoOTA.onStart([] { Serial.println("Nahrávám nový firmware přes Wi-Fi…"); });
  ArduinoOTA.onEnd([] { Serial.println("Hotovo, restartuji."); });
  ArduinoOTA.onError([](ota_error_t chyba) { Serial.printf("Nahrání přes Wi-Fi selhalo, chyba %u.\n", chyba); });
  ArduinoOTA.begin();  // spustí i mDNS s názvem oblekacek.local
  MDNS.addService("http", "tcp", PORT_WEBU);
}

}  // namespace

void pripravSit(Panel &p, Nastaveni &n) {
  panel = &p;
  nastaveni = &n;
  verzeNastaveni = n.verze();
  if (strlen(WIFI_JMENO) == 0) {
    Serial.println("Wi-Fi není nastavená, chybí include/wifi_udaje.h.");
    return;
  }
  Serial.printf("Připojuji se k Wi-Fi %s…\n", WIFI_JMENO);
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(NAZEV_V_SITI);
  WiFi.setSleep(false);  // napájení je ze zásuvky, důležitější je rychlá odezva
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_JMENO, WIFI_HESLO);
}

void obsluzSit() {
  const bool ted = WiFi.status() == WL_CONNECTED;
  if (ted != pripojeno) {
    pripojeno = ted;
    if (ted) {
      Serial.printf("Wi-Fi připojena: http://%s.local/ nebo http://%s/\n", NAZEV_V_SITI,
                    WiFi.localIP().toString().c_str());
    } else {
      Serial.println("Wi-Fi vypadla, zkouším se znovu připojit.");
    }
  }

  if (pripojeno && !sluzbyBezi) {
    spustSluzby();
    sluzbyBezi = true;
  }
  if (sluzbyBezi) {
    server.handleClient();
    ArduinoOTA.handle();
  }
}
