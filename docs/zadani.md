# Zadání: Interaktivní „oblékací panel“ pro děti (ESP32 + 8 podsvícených tlačítek)

> Původní zadání projektu, jak vzniklo na začátku. Rozhodnutí, která ho upřesňují nebo mění, se zaznamenávají v issues na GitHubu (mapa `wayfinder:map`).

## 1. Cíl projektu
Vytvořit pro děti hravý nástěnný panel na oblékání: na zdi (přichyceno na jedné tenké bílé nábytkové desce / laminu) je 8 háčků na oblečení a nad každým háčkem je velké podsvícené kulaté tlačítko (nízkoprofilové LED „pukové“ světlo, výška cca 2 cm, Ø cca 7 cm) se samolepkou oblečení.
- Děti po obléknutí/svléknutí daného kusu zmáčknou tlačítko → rozsvítí se / zhasne.
- Celý systém je centrálně řízený a napájený (žádných 24× AAA baterií v pucích).
- Po 5 minutách nečinnosti se všechna světla automaticky vypnou (aby nesvítila po odchodu z domu).
- Při rozsvícení všech 8 tlačítek se spustí světelná oslava (blikání).
- Součástí je vestavěná responzivní webová aplikace přímo na ESP32 pro ovládání a konfiguraci.

## 2. Použitý hardware a evoluce řešení
- **Mikrokontrolér:** 30pinové ESP32 DevKit (na nepájivém poli / finálně schované za deskou).
- **Tlačítka (puky):** Vykuchaná dotyková LED puková světla. Původní bateriové kontakty a aretační mechanismy (pokud jsou) se obcházejí/vyhazují, aby každé tlačítko fungovalo jako mžikový vstup (`INPUT_PULLUP` mezi GPIO a `GND`).
  - *Fáze 1 (Jednobarevná verze – na rychlé zprovoznění):* Jednoduchá jednobarevná deska puku (4 bílé SMD LED + středový mikrospínač). Foto: [foto/puk-jednobarevny.jpg](foto/puk-jednobarevny.jpg)
  - *Fáze 2 (Barevná verze – budoucí upgrade):* Vícebarevné pouzdro s bočním mikrospínačem (původně ovládané dálkovým ovladačem) + vložený nastříhaný kousek adresovatelného 5V LED pásku **WS2812B / NeoPixel (144 LED/m IP30)** – 3 diody na 1 puk, propojené řetězově za sebou (`+5V`, `GND`, `DI -> DO`). Foto: [foto/puk-barevny.jpg](foto/puk-barevny.jpg)
- **Pájení:** Hrotová páječka s regulací teploty (300–350 °C), tenký cín 0,8 mm a kalafuna/gelové tavidlo.
- **Napájení:** Centrální 5V zdroj (např. USB adaptér) nebo centrální bateriový box.

## 3. Mapování pinů (ESP32 30pin – připraveno pro obě verze současně)
- **Tlačítka 1–8 (vstup, `INPUT_PULLUP` na `GND`):** `GPIO 13, 12, 14, 27, 26, 25, 33, 32`
- **Jednobarevné LED 1–8 (výstup, mód 1):** `GPIO 23, 22, 21, 19, 18, 5, 17, 16`
- **WS2812B LED pásek (DATA výstup, mód 2):** `GPIO 4`

## 4. Požadavky na firmware a webovou aplikaci (ESP32)
Firmware (C++ / Arduino, knihovny `WiFi`, `WebServer`, `Preferences`, `Adafruit_NeoPixel`):
1. **Dva režimy v jednom kódu**, přepínatelné za běhu ve webové aplikaci a ukládané do NVS (`Preferences`):
   - `Jednobarevný (8x LED)` – ovládá `GPIO 23–16`.
   - `Barevný (WS2812B)` – ovládá `GPIO 4`, nastavitelný počet LED na puk (výchozí 3), barva pro *Splněno* (výchozí zelená) a *Nesplněno* (výchozí zhasnuto/červená).
2. **Herní logika:**
   - Krátký stisk přepne stav (ON/OFF) a resetuje časovač nečinnosti.
   - Automatické zhasnutí po nastavitelném čase (výchozí 5 minut).
   - Oslava (3× zablikání / efekt) při splnění všech 8 tlačítek.
3. **Webová aplikace (servírovaná z ESP32):**
   - Responzivní tmavé UI použitelné z mobilu.
   - Mřížka 8 tlačítek s přepínáním stavu na dálku (stav se obnovuje každé 2 s přes `/status`).
   - Akční tlačítka: *Rozsvítit vše*, *Zhasnout vše*, *Oslava*.
   - Nastavení: režim, časovač vypnutí (minuty), barvy stavů, počet LED na puk.

## 5. Další směr
Ladění kódu, vlastní názvy/ikony tlačítek ve webové aplikaci, lepší světelné efekty pro WS2812B, zapojení a optimalizace spotřeby. Vždy zachovat zpětnou kompatibilitu mezi jednobarevným a barevným režimem.
