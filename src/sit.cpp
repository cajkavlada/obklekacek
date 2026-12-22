#include "sit.h"

#include <Arduino.h>
#include <ArduinoOTA.h>
#include <ESPmDNS.h>
#include <WebServer.h>
#include <WiFi.h>
#include <uri/UriBraces.h>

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
bool sluzbyBezi = false;
bool pripojeno = false;

void posliStav() {
  const uint32_t ted = millis();
  String json = "{\"zbyvaS\":" + String((panel->zbyvaMs(ted) + 999) / 1000) + ",\"sady\":[";
  for (uint8_t s = 0; s < Panel::SAD; s++) {
    if (s > 0) json += ',';
    json += "{\"id\":\"";
    json += static_cast<char>('a' + s);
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

// POST /puk/{sada}/{i}/toggle, sada je a nebo b, puky se číslují od 1.
void prepniZProhlizece() {
  const String sada = server.pathArg(0);
  const String puk = server.pathArg(1);
  const bool platne = sada.length() == 1 && sada[0] >= 'a' && puk.length() == 1 && puk[0] >= '1' && puk[0] <= '9';
  if (!platne || !panel->prepni(sada[0] - 'a', puk[0] - '1', millis())) {
    posliNenalezeno();
    return;
  }
  posliStav();
}

void spustSluzby() {
  server.on("/", HTTP_GET, [] { server.send(200, "text/html; charset=utf-8", STRANKA); });
  server.on("/status", HTTP_GET, posliStav);
  server.on(UriBraces("/puk/{}/{}/toggle"), HTTP_POST, prepniZProhlizece);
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

void pripravSit(Panel &p) {
  panel = &p;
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
