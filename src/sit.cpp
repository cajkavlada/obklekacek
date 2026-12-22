#include "sit.h"

#include <Arduino.h>
#include <ArduinoOTA.h>
#include <ESPmDNS.h>
#include <WebServer.h>
#include <WiFi.h>
#include <uri/UriBraces.h>

#include "puk.h"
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
bool sluzbyBezi = false;
bool pripojeno = false;

void posliStav() {
  String json = "{\"sady\":[{\"id\":\"a\",\"puky\":[{\"splneno\":";
  json += jePukSplneny() ? "true" : "false";
  json += "}]}]}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

void posliNenalezeno() {
  server.send(404, "application/json", "{\"chyba\":\"nenalezeno\"}");
}

void prepniZProhlizece() {
  // Zatím existuje jen puk 1 sady A.
  if (server.pathArg(0) != "a" || server.pathArg(1) != "1") {
    posliNenalezeno();
    return;
  }
  prepniPuk();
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

void pripravSit() {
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
