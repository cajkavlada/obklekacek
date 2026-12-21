# Rozložení pinů ESP32 pro dvě sady

Průzkum k issue [#2](https://github.com/cajkavlada/obklekacek/issues/2). Deska: 30pinový ESP32 DevKit V1 (modul ESP-WROOM-32).

## Shrnutí

- Vyvedených a použitelných GPIO je **23**. Na 14 tlačítek + 10 LED výstupů (24) jeden pin chybí, proto se **GPIO 12 liší podle režimu**: v jednobarevném režimu je to LED výstup B5, v barevném tlačítko B7 (sedmý puk druhého dítěte). Ostatních 13 tlačítek je zapojených stejně v obou režimech.
- Všech 14 tlačítek je na **RTC GPIO**, takže jdou použít pro probuzení ze spánku.
- Na klasickém ESP32 umí **ext1 jen `ALL_LOW` nebo `ANY_HIGH`**, ne `ANY_LOW`. U tlačítek proti GND (aktivní v nule) proto „probuď při stisku libovolného tlačítka“ z deep sleep nefunguje. Doporučení: zůstat u zapojení proti GND a uspávat do **light sleep** s GPIO probuzením. To funguje na libovolném pinu a s libovolnou úrovní.
- Externí odpory: **4× 10 kΩ pull-up na 3V3** pro GPIO 34, 35, 36 a 39. Na Vánoce je potřeba jen jeden (GPIO 34). **Na GPIO 12 nikdy nedávat externí pull-up.**

## Které piny jsou k dispozici

Podle tabulky GPIO v ESP-IDF [1] a datasheetu modulu [2]:

| Skupina | GPIO | Poznámka |
|---|---|---|
| Flash (nepoužívat) | 6–11 | Na modulu připojené k interní SPI flash [1][2]. Na 30pinovém DevKitu obvykle ani nejsou vyvedené. |
| UART0 (nepoužívat) | 1 (TX), 3 (RX) | Slouží k nahrávání a sériové konzoli [1]. |
| Jen vstup | 34, 35, 36, 39 | Bez výstupního budiče a **bez interního pull-upu/pull-downu** [1][3]. Jsou to RTC GPIO 4, 5, 0, 3. |
| RTC GPIO, vstup i výstup | 32, 33, 25, 26, 27, 14, 12, 13, 4, 2, 15 (+0) | Dají se použít k probuzení ze spánku (ext0/ext1) [1]. |
| Běžné GPIO (ne RTC) | 23, 22, 21, 19, 18, 5, 17, 16 | GPIO 16/17 jsou v doméně VDD_SDIO (max. cca 20 mA místo 40 mA) [3]. Na WROOM-32 bez PSRAM jsou volné [2]. |

GPIO 0 je na běžném 30pinovém DevKitu V1 připojené jen na tlačítko BOOT a na lištu vyvedené není. Seznam vyvedených pinů je převzatý z běžného zapojení desky DOIT DevKit V1, ne z dokumentu Espressifu. **Před zapojením ho ověř podle potisku na své desce.**

### Strapping piny (čtou se při startu)

Podle datasheetu modulu [2] a čipu [3] se úroveň strapping pinů zachytí při resetu systému:

| Pin | Výchozí | Význam | Riziko pro nás |
|---|---|---|---|
| GPIO 0 | pull-up | 0 = režim nahrávání | Není vyvedené, neřešíme. |
| GPIO 2 | pull-down | Spolu s GPIO 0 = 0 volí režim nahrávání | Při nahrávání musí být v 0 nebo nezapojené. Na DevKitu je na něm modrá LED, která drží linku nízko, proto **ne jako tlačítko**. Jako LED výstup přes tranzistor je v pořádku. |
| GPIO 12 (MTDI) | pull-down | 0 = flash na 3,3 V, 1 = 1,8 V | **Když je při zapnutí v 1, flash dostane 1,8 V a ESP32 nenaběhne.** „MTDI should be kept at a low electric level when powering up the module“ [2]. Interní pull-up se zapíná až ve firmwaru, takže samotný interní pull-up nevadí. Externí pull-up ano. |
| GPIO 15 (MTDO) | pull-up | 1 = výpis při startu na UART | Stisk při startu jen vypne výpis. Jako tlačítko s pull-upem je bezpečné. |
| GPIO 5 | pull-up | Časování SDIO slave | Pro nás bez vlivu. Jako LED výstup je v pořádku. |

## Tabulka pin → funkce

Značení: A = sada prvního dítěte, B = sada druhého. Čísla 1–7 jsou pozice puků. Tlačítka spínají proti **GND** (`INPUT_PULLUP`), stejně jako v zadání.

| GPIO | Jednobarevný režim (10 tlačítek + 10 LED) | Barevný režim (14 tlačítek + WS2812B) | Odpor / poznámka |
|---|---|---|---|
| 32 | tlačítko A1 | tlačítko A1 | interní pull-up |
| 33 | tlačítko A2 | tlačítko A2 | interní pull-up |
| 25 | tlačítko A3 | tlačítko A3 | interní pull-up |
| 26 | tlačítko A4 | tlačítko A4 | interní pull-up |
| 27 | tlačítko A5 | tlačítko A5 | interní pull-up |
| 35 | (nevyužito) | tlačítko A6 | **10 kΩ na 3V3** |
| 36 (VP) | (nevyužito) | tlačítko A7 | **10 kΩ na 3V3**, číst dotazováním, viz níže |
| 14 | tlačítko B1 | tlačítko B1 | interní pull-up |
| 13 | tlačítko B2 | tlačítko B2 | interní pull-up |
| 4 | tlačítko B3 | tlačítko B3 | interní pull-up |
| 15 | tlačítko B4 | tlačítko B4 | interní pull-up (strapping, ale bezpečný) |
| 34 | tlačítko B5 | tlačítko B5 | **10 kΩ na 3V3** (jediný externí odpor na Vánoce) |
| 39 (VN) | (nevyužito) | tlačítko B6 | **10 kΩ na 3V3**, číst dotazováním |
| 12 | **LED B5** (výstup) | **tlačítko B7** | strapping: **nikdy externí pull-up**, jen interní |
| 23 | LED A1 | **data WS2812B** | v barevném režimu odpojit LED A1 |
| 22 | LED A2 | volné | |
| 21 | LED A3 | volné | |
| 19 | LED A4 | volné | |
| 18 | LED A5 | volné | |
| 5 | LED B1 | volné | strapping, bez vlivu |
| 17 | LED B2 | volné | doména VDD_SDIO |
| 16 | LED B3 | volné | doména VDD_SDIO |
| 2 | LED B4 | volné | strapping a modrá LED na desce, která bude blikat spolu s pukem |

Proč takhle:

- **Pozice 1–5 (jednobarevný režim) jsou na pinech s interním pull-upem**, kromě B5 (GPIO 34). Na prototyp k Vánocům tak stačí jediný externí odpor.
- **Vstupní piny 34–39 jsou na pozicích 6–7**, které jsou jen v barevném režimu. Musí to být tlačítka (výstup neumí) a potřebují externí pull-up [1][3].
- **GPIO 36 a 39:** ESP-IDF nedoporučuje na nich používat přerušení, když běží Wi-Fi a spánek (errata GPIO-3.11) [1]. Tlačítka proto firmware čte **dotazováním** (polling s debounce), ne přerušením. Pro panel s tlačítky to je stejně přirozenější.
- **GPIO 12 jako LED výstup** je pro tento strapping pin nejbezpečnější použití. Budicí obvod (báze tranzistoru přes odpor, emitor na GND) ho drží nízko. V barevném režimu je to až sedmý puk druhého dítěte. Pokud bude stačit 6 puků na dítě, GPIO 12 zůstane jen jako LED výstup.
- **WS2812B data na GPIO 23.** Pásek se dá ovládat z libovolného výstupního pinu. GPIO 4 ze zadání teď slouží jako tlačítko B3, protože je to RTC pin.
- Volné rezervy v barevném režimu: 22, 21, 19, 18, 5, 17, 16, 2 (třeba později pro zvuk, viz issue #11).

### Firmware: mapování v kódu

```cpp
// pořadí: A1..A7, B1..B7 ; -1 = v daném režimu nepoužito
const int8_t BTN_PINS[14]  = {32, 33, 25, 26, 27, 35, 36,   14, 13, 4, 15, 34, 39, 12};
const int8_t LED_PINS[10]  = {23, 22, 21, 19, 18,           5, 17, 16, 2, 12}; // jen jednobarevný režim
const int8_t WS2812_PIN    = 23;                                               // jen barevný režim
```

Firmware musí podle režimu nastavit GPIO 12 buď jako `OUTPUT` (jednobarevný), nebo jako `INPUT_PULLUP` (barevný). GPIO 23 musí nastavit buď jako výstup pro LED A1, nebo předat knihovně NeoPixel. `pinMode(…, INPUT_PULLUP)` na GPIO 34–39 nic nezapne, protože tam pull-up fyzicky není [1].

## Probuzení ze spánku stiskem tlačítka

Fakta z dokumentace ESP-IDF „Sleep Modes“ [4]:

- **ext1** na klasickém ESP32 umí jen `ESP_EXT1_WAKEUP_ANY_HIGH` (libovolný pin v 1) nebo `ESP_EXT1_WAKEUP_ALL_LOW` (všechny piny v 0). `ESP_EXT1_WAKEUP_ANY_LOW` je jen na ESP32-S2/S3/C6/H2. Všechny piny ext1 musí mít stejnou úroveň.
- **ext0** hlídá jeden RTC pin na zvolené úrovni (0 nebo 1).
- Pull-upy a pull-downy ve spánku se nastavují přes `rtc_gpio_pullup_en()` a `rtc_gpio_pulldown_en()`. Doména RTC_PERIPH musí zůstat zapnutá (`esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON)`).
- **GPIO probuzení z light sleep** (`gpio_wakeup_enable()` + `esp_sleep_enable_gpio_wakeup()`) funguje na libovolném pinu (RTC i digitálním) a každý pin může mít vlastní úroveň.
- Po probuzení je potřeba na pinech zavolat `rtc_gpio_deinit()`, aby zase fungovaly jako běžné GPIO.

**Co to znamená pro nás:** tlačítka proti GND jsou v klidu v 1 a stisk dá 0. `ANY_HIGH` by probudil hned, `ALL_LOW` by potřeboval stisk všech 14 naráz. **ext1 s tímto zapojením nejde.**

Možnosti:

1. **Light sleep + GPIO probuzení (doporučeno).** Zapojení se nemění. Probudí libovolné tlačítko na úrovni 0. Stav i RAM zůstanou zachované, takže nejde o restart. Čip má v light sleep cca 0,8 mA, v deep sleep cca 10 µA [3]. Na DevKitu ale stejně odebírá proud stabilizátor, převodník USB-UART a LED napájení na desce, takže rozdíl mezi light a deep sleep bude na baterie menší, než ukazují čísla čipu. To je odhad, **ověřit měřením** v tiketu o napájení.
2. **Deep sleep + ext1 `ANY_HIGH` s obráceným zapojením.** Tlačítka by spínala proti **3V3** a na pinech by byly pull-downy. Interní pull-downy jdou použít ve spánku přes RTC, piny 34–39 by potřebovaly externí 10 kΩ na GND. GPIO 12 by tím dokonce bylo bezpečnější (pull-down odpovídá výchozímu strapu), jen stisk B7 při zapnutí by start rozbil. Po probuzení ESP32 startuje znovu: znovu se připojí k Wi-Fi a stav se musí uložit do RTC paměti nebo NVS. **Tohle je potřeba rozhodnout před pájením**, protože se mění společný vodič v liště (GND → 3V3).
3. **ext0 na jednom pinu.** Probouzí jen jedno tlačítko, nebo „sběrnice probuzení“ přes 14 diod. Pro tento projekt je to zbytečně složité.

Zda se strapping piny (GPIO 12) znovu čtou i při probuzení z deep sleep, dokumentace výslovně neuvádí. Datasheet mluví jen o „system reset“ [3]. U možnosti 1 to nehraje roli, protože čip se neresetuje.

## Seznam odporů

| Kde | Hodnota | Kdy |
|---|---|---|
| GPIO 34 → 3V3 | 10 kΩ | hned (tlačítko B5, jednobarevná verze) |
| GPIO 35, 36, 39 → 3V3 | 10 kΩ | barevná verze (A6, A7, B6) |
| GPIO 12 | **žádný externí pull-up** | nikdy |
| LED výstupy (10×) | odpor do báze tranzistoru (např. 1 kΩ) + odpor pro LED v puku | řeší tiket o buzení LED puků. GPIO dá max. cca 20–40 mA podle domény [3], 4 LED puku přímo neutáhne. |
| Volitelně: všechna tlačítka kromě GPIO 12 → 3V3 | 10 kΩ | pokud budou dlouhé vodiče v liště chytat rušení. Interní pull-up má jen cca 45 kΩ [3]. Patří k tiketu o odrušení. |

## Co se mění oproti zadání (`docs/zadani.md`, kap. 3)

| Zadání | Nově | Důvod |
|---|---|---|
| Tlačítka 1–8: 13, 12, 14, 27, 26, 25, 33, 32 | 14 tlačítek podle tabulky výše. GPIO 12 už není mezi tlačítky jednobarevného režimu. | 2×7 puků. GPIO 12 je strapping pin a jakýkoli externí pull-up (třeba kvůli dlouhým vodičům) by zablokoval start. |
| LED 1–8: 23, 22, 21, 19, 18, 5, 17, 16 | Stejné, navíc GPIO 2 (B4) a GPIO 12 (B5) | 10 LED výstupů (2×5) |
| WS2812B: GPIO 4 | GPIO 23 | GPIO 4 je RTC pin, takže se hodí na tlačítko. Pásek může být na libovolném výstupu. |
| Oslava při 8 tlačítkách | Oslava za sadu | Rozhodnutí v mapě #1 |

## Otevřené body pro další tikety

- Napájení: light sleep, nebo deep sleep s obráceným zapojením tlačítek (viz výše). Pokud se zvolí deep sleep, je potřeba rozhodnout **před pájením lišty**.
- Buzení LED puků: tranzistor, odpory, napětí pro 4 bílé LED.
- WS2812B na 5 V s daty 3,3 V: podle datasheetu WS2812B je minimální úroveň log. 1 0,7·VDD, tj. 3,5 V při 5 V. Ověřit, jestli pásek data z 3,3 V přečte, nebo přidat převodník úrovně. Neověřeno z primárního zdroje, patří k tiketu o barevné verzi.

## Zdroje

1. Espressif, ESP-IDF Programming Guide (latest), *GPIO & RTC GPIO – ESP32*: https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html
2. Espressif, *ESP32-WROOM-32 Datasheet* v3.8 (strapping piny, flash na GPIO 6–11, poznámka k MTDI): https://documentation.espressif.com/esp32-wroom-32_datasheet_en.pdf
3. Espressif, *ESP32 Series Datasheet* (spotřeba v režimech spánku, GPIO 34–39 jen vstup bez pull-upu, proudy výstupů, interní pull-up cca 45 kΩ, latch strapping pinů): https://documentation.espressif.com/esp32_datasheet_en.html
4. Espressif, ESP-IDF Programming Guide (latest), *Sleep Modes – ESP32* (ext0, ext1, GPIO wakeup z light sleep): https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/system/sleep_modes.html
