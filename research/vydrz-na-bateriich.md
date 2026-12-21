# Výdrž panelu na bateriích

Průzkum k issue [#3 Výdrž panelu na bateriích](https://github.com/cajkavlada/obklekacek/issues/3). Stav k 21. 12. 2026.

## Shrnutí

- **Spotřebu na baterie neurčuje ESP32, ale deska DevKitu.** Stabilizátor AMS1117 má vlastní klidový odběr asi 5 mA (typ.) [S3]. Celé desky podobného typu v deep sleepu naměřeně berou 4,7–9,4 mA [S6]. Čip samotný v deep sleepu bere 10 µA [S1]. To je asi 120 mAh denně za „nic“.
- **Trvale zapnutá Wi-Fi (webová aplikace dostupná pořád) na tužkových bateriích nejde.** I s modem sleepem je to asi 36 mA nepřetržitě, tedy zhruba 0,9 Ah denně. Sada 4× AA tak vydrží **asi 2 dny**.
- **Spánek s probuzením tlačítkem** dá se 4× AA přes pin VIN **asi 10–12 dní** v jednobarevném režimu. Webová aplikace je pak dostupná jen chvíli po stisku tlačítka (okno, než panel zase usne).
- **WS2812B se musí odpojovat od napájení.** Zhasnutý pásek ze 30 LED bere asi 18 mA (0,6 mA/LED [S4]). To by samo o sobě vybilo baterie za 4–5 dní.
- **Doporučení pro Vánoce: 4× AA na pin VIN** (alkalické, nebo NiMH Eneloop s nabíječkou), vypínač v krabičce a firmware, který usíná a budí se tlačítkem. Na barevný režim pak 4× NiMH, ne 4× alkalické (6 V je nad maximem WS2812B). Pokud má být webová aplikace dostupná pořád, jedinou rozumnou cestou je USB kabel ze zásuvky vedený v liště.

## Předpoklady (z nich vycházejí všechna čísla)

| Předpoklad | Hodnota | Poznámka |
|---|---|---|
| Deska | ESP32 DevKit V1, 30 pinů, AMS1117-3.3, CP2102 nebo CH340 | Přesné zapojení klonu se může lišit, **změřit multimetrem** (viz poslední kapitola). |
| Typický den | 2 × (10 min oblékání + 5 min do automatického zhasnutí) = **0,5 h „vzhůru“ denně** | Zbylých 23,5 h panel jen čeká. |
| Svítící puky | Během okna svítí v průměru 5 z 10 puků | Rozsvěcují se postupně. |
| Jednobarevný puk | **10 mA na svítící puk** (4 bílé SMD LED přes tranzistor a odpor) | **Odhad, nutno změřit.** Proud se nastaví odporem. Puk byl původně na 3× AAA. |
| WS2812B | 30 LED (3 na puk), svítí jedna barva na ~20 % → ~2,4 mA na LED + 0,6 mA klidový proud | Datasheet měří jas při 12 mA na kanál [S4]. 20 % je odhad pro „rozumně svítí v pokoji“. |
| Využitelná kapacita 4× AA alkalické | **~2000 mAh** | Energizer E91 má graf kapacity pro 25–500 mA do 0,8 V [S7]. Hodnoty v grafu nejsou v textu čitelné, a proto počítáme konzervativně. Přes AMS1117 se článek nevybije až na 0,8 V, ale skončí asi u 1,05 V na článek. |
| Využitelná kapacita 4× NiMH | **~1700 mAh** | Eneloop AA má minimálně 1900 mAh [S8]. Odečteno je dno vybití a samovybíjení. |
| Lineární stabilizátor | Proud z baterie ≈ proud do ESP32 + klidový proud | AMS1117 napětí „spálí“, proud nesnižuje. Výkon tedy počítáme v mAh, ne v mWh. |

## 1. Spotřeba ESP32 a desky

### Čip ESP32 (datasheet Espressif [S1], tab. 4-2 a 5-4; ESP-IDF [S2])

| Stav | Proud | Zdroj |
|---|---|---|
| Wi-Fi vysílá (802.11b, +19,5 dBm) | 240 mA (špičky) | S1 tab. 5-4 |
| Wi-Fi přijímá / poslouchá | 95–100 mA | S1 tab. 5-4 |
| Wi-Fi připojená, **modem sleep** (160 MHz, DTIM1) | **31 mA** průměr | S2 |
| Wi-Fi připojená, modem sleep + DFS | 20–23 mA průměr | S2 |
| Wi-Fi připojená, **automatický light sleep** (DTIM3) | **2,3 mA** průměr | S2 |
| Light sleep (bez Wi-Fi) | 0,8 mA | S1 tab. 4-2 |
| Deep sleep (RTC timer + RTC paměť) | 10 µA | S1 tab. 4-2 |
| Hibernace | 5 µA | S1 tab. 4-2 |

Napájení modulu WROOM-32 (pin 3V3): **3,0–3,6 V** [S1 tab. 5-2, S5 tab. 13]. Dolní mez 3,0 V platí kvůli flash paměti. Zdroj má zvládnout **aspoň 0,5 A** špičkově [S1].

### Deska DevKit (stabilizátor, USB převodník, LED)

| Součástka | Odběr | Zdroj |
|---|---|---|
| AMS1117-3.3, klidový proud | **5 mA typ., 10 mA max** | S3 |
| AMS1117, úbytek (dropout) | 1,1 V typ. / 1,3 V max při 800 mA, při menším proudu méně | S3 |
| AMS1117, max. vstup | 15 V (abs. max), tabulky jsou do 12 V | S3 |
| CP2102 | 20 mA v provozu, 80 µA v USB suspendu | S9 tab. 3 |
| CH340 | 12/30 mA v provozu, 0,15 mA v suspendu (5 V) | S10 |
| Červená power LED | ~0,7–1,5 mA (na DevKitC V4 je LED s odporem 2 kΩ) | S11 (schéma DevKitC V4) |

USB převodník je na většině DevKitů napájený z USB (VBUS). Na baterie přes VIN by tedy neměl brát nic. U klonů to ale není zaručené. **Měření hotových desek** (napájení 5 V, deep sleep) [S6]:

- NodeMCU ESP-32S (AMS1117 + CP2102, stejná konstrukce jako DevKit V1): **4,7 mA** v deep sleepu a 13,8 mA v light sleepu.
- LILYGO ESP32: 9,4 mA.
- WEMOS LOLIN32 s úsporným LDO: 1,2 mA na 5 V a 0,13 mA na 3,7 V.

Do výpočtů beru **režii desky 5 mA**, a to ve spánku i v bdělém stavu.

**Důsledek:** V deep sleepu bere čip 0,01 mA a deska 5 mA. Deep sleep a light sleep se proto na neupraveném DevKitu skoro neliší. Rozhoduje jen to, jestli je trvale zapnutá Wi-Fi.

## 2. Spotřeba LED

| Režim | Během okna (0,5 h/den) | Zhasnuto | Za den |
|---|---|---|---|
| Jednobarevný, 5 svítících puků × 10 mA | 50 mA | 0 mA (GPIO LOW) | **~25 mAh** |
| WS2812B, 15 svítících LED × 2,4 mA + 30 × 0,6 mA | 54 mA | **18 mA, pokud zůstane pod napětím** | 27 mAh, **+ 423 mAh**, pokud se neodpojí |
| WS2812B, oslava bílou na plný jas | 30 × ~36 mA ≈ 1,1 A | | Na baterie nepoužívat. Omezit jas (`setBrightness`) asi na 64/255 a krátké efekty. |

Klidový proud WS2812B je podle datasheetu 0,6 mA na LED [S4]. Datasheet tuto hodnotu uvádí jako „quiescent/working current“ a dodává ji, i když LED nesvítí. **Pásek se proto musí za vypínačem odpojit**, jinak je to nejhorší položka celého rozpočtu.

## 3. Varianty napájení a napěťová kompatibilita

Meze: AMS1117 potřebuje na vstupu zhruba 3,3 V + ~1 V úbytku. Spodní mez ESP32 je 3,0 V. VIN tedy potřebuje **aspoň ~4,1–4,3 V**. Pin 3V3 snese **max. 3,6 V** [S1]. WS2812B snese **3,7–5,3 V** [S4]. Datový vstup WS2812B potřebuje podle datasheetu VIH min. 2,7 V [S4], takže 3,3V signál z ESP32 projde. Jiné verze datasheetu uvádějí 0,7 × VDD; při 5 V by to bylo 3,5 V, tedy na hraně. První LED proto může potřebovat převodník úrovní nebo diodu v napájení.

| Varianta | Napětí čerstvé → vybité | Na VIN/5V (přes AMS1117) | Přímo na 3V3 | WS2812B přímo z baterie |
|---|---|---|---|---|
| **3× AA alkalické** | 4,8 → 3,0 V (4,5 V jmenovitě) | **Špatně.** Pod ~4,1 V (1,37 V/článek) už 3V3 klesá pod 3,0 V. To nastane po zhruba 20–30 % kapacity. Wi-Fi špičky 240 mA pak způsobí brownout a reset. | **Ne.** 4,5–4,8 V je nad maximem 3,6 V. | Čerstvé ano (4,5 V). Pod 3,7 V už ne. |
| **4× AA NiMH** (Eneloop) | 5,6 → 4,0 V (4,8 V jmenovitě, plochá křivka ~4,8–5,0 V) | **Ano.** AMS1117 drží 3,3 V skoro po celou dobu vybíjení. | Ne. | **Ano.** Jen hned po nabití je 5,4–5,6 V těsně nad 5,3 V; jedna dioda v sérii (−0,7 V) to vyřeší. |
| **4× AA alkalické** | 6,4 → 4,0 V (6 V jmenovitě) | **Ano**, nejvíc využitelné kapacity. | Ne. | **Ne.** 6 V je nad 5,3 V. Potřebují dvě diody v sérii, nebo pásek z jiné větve. Pro barevný režim proto NiMH. |
| **Powerbanka** (5 V USB) | 5 V | Ano (přes USB konektor desky nebo VIN). | Ne. | Ano. | 
| **USB nabíječka ze zásuvky** + kabel v liště | 5 V | Ano. | Ne. | Ano. |
| LiFePO4 1 článek (14500/18650) | 3,6 → 2,8 V (3,2 V jmenovitě) | Ne (malé napětí). | **Ano**, ideální bypass AMS1117 (pod 3,0 V vypnout). | Ne. | 

**Pozor na „3× AA přímo na 3V3“:** to nejde. Čerstvé alkalické i NiMH články mají v sérii 4,2–4,8 V, což je víc než absolutní maximum 3,6 V. Bypass AMS1117 má smysl jen s jedním článkem LiFePO4 nebo s externím úsporným LDO (HT7333, MCP1700…). Oboje je zboží z e-shopů, do Vánoc se nestihne.

**Powerbanka:** Většina powerbanek se při malém odběru (typicky desítky mA) sama vypne. Konkrétní práh se liší podle výrobce, primární zdroj pro „typickou“ powerbanku není. Spícímu panelu s ~5 mA se tedy výstup vypne a tlačítko ho už neprobudí. Některé modely mají režim pro malý odběr, ale ten bývá časově omezený. Jako zdroj pro spící panel je powerbanka **nepoužitelná, dokud se to neověří na konkrétním kusu**. S trvale zapnutou Wi-Fi (~36 mA) se vypnout nemusí, ale to je zase odběr ~0,9 Ah denně.

## 4. Odhad výdrže pro typický den

Denní spotřeba podle chování firmwaru (jednobarevný režim, neupravená deska, režie 5 mA):

| Režim firmwaru | Výpočet | mAh/den |
|---|---|---|
| **A: Wi-Fi pořád zapnutá, modem sleep** | (31 + 5) mA × 24 h + LED 25 | **~890** |
| A′: Wi-Fi pořád zapnutá bez úspor (`WiFi.setSleep(false)`) | (~100 + 5) mA × 24 h + 25 | ~2500 |
| **B: Wi-Fi připojená + automatický light sleep** | (2,3 + 5) mA × 23,5 h + (31 + 5) mA × 0,5 h + 25 | **~215** |
| **C: spánek bez Wi-Fi, probuzení tlačítkem**, Wi-Fi jen v okně | (0,8 + 5) mA × 23,5 h + (31 + 5) mA × 0,5 h + 25 | **~180** |
| C + odpájená power LED | (0,8 + 4) mA × 23,5 h + 18 + 25 | ~155 |
| C + deska bez AMS1117/USB režie (LiFePO4 na 3V3, nebo deska s úsporným LDO) | ~0,9 mA × 23,5 h + 18 + 25 | ~45 |
| Barevný režim: přičti | WS2812B odpojený: +2; **WS2812B trvale pod napětím: +430** | |

Připojení k Wi-Fi po probuzení trvá jednotky sekund při ~100–240 mA, tedy asi 0,1–0,2 mAh na probuzení. To je zanedbatelné.

### Výdrž ve dnech

| Napájení | Kapacita | A: Wi-Fi pořád | B: auto light sleep | C: spánek + probuzení tlačítkem | C, barevný, pásek **neodpojený** | Kdy je webová aplikace dostupná |
|---|---|---|---|---|---|---|
| 3× AA alkalické (VIN) | ~500 mAh využitelných | ~0,5 dne | ~2 dny | ~3 dny (nespolehlivé) | <1 den | Nedoporučeno. |
| **4× AA NiMH (VIN)** | ~1700 mAh | ~2 dny | ~8 dní | **~9–10 dní** | ~3 dny | A: pořád. B: pořád, s odezvou o něco pomalejší. C: jen v okně po stisku tlačítka. |
| **4× AA alkalické (VIN)** | ~2000 mAh | ~2 dny | ~9 dní | **~11–12 dní** | (WS2812B nelze kvůli 6 V) | Stejné jako výše. |
| Powerbanka 10 000 mAh | ~5000–6000 mAh na 5 V | ~6 dní, pokud se nevypne | Pravděpodobně se vypne | Pravděpodobně se vypne | | Jen A je reálné. |
| **USB nabíječka ze zásuvky** | neomezeně | neomezeně | | | | **Pořád.** |
| LiFePO4 na 3V3 nebo úsporná deska (po Vánocích) | 4× AA ekvivalent ~2000 mAh | ~2 dny | ~30 dní | **~40–45 dní** | | C: v okně po stisku. |

Čísla jsou odhady s nejistotou asi ±30 %. Největší nejistoty jsou skutečný proud puků a klidový proud konkrétního klonu AMS1117.

## 5. Co musí udělat firmware

1. **Usínat, když panel nic nedělá** (po automatickém zhasnutí, výchozí 5 min). Před usnutím vypnout LED (GPIO LOW) a odpojit napájení WS2812B.
2. **Probouzení tlačítkem při současném zapojení (`INPUT_PULLUP` na GND):** Původní ESP32 umí v deep sleepu přes ext1 jen „všechny LOW“ nebo „kterýkoli HIGH“; „kterýkoli LOW“ mají až S2/S3/C6/H2 [S12]. Pro tlačítka na GND tedy deep sleep s ext1 nefunguje. Přes ext0 jde budit jen jeden pin. Řešení:
   - **Doporučeno: ruční light sleep s GPIO wakeup.** `gpio_wakeup_enable(pin, GPIO_INTR_LOW_LEVEL)` lze nastavit pro každý pin zvlášť a pro libovolný GPIO [S12]. Zapojení se nemění, RAM se zachová a čip bere 0,8 mA, což je proti 5 mA režie desky jedno. Wi-Fi se ve spánku odpojí [S12] a po probuzení se znovu připojí.
   - Alternativa pro deep sleep: přepojit tlačítka na 3V3 s pull-down odpory a použít ext1 ANY_HIGH. To mění zapojení tlačítek a mapa chce zapojení zachovat. Druhá možnost je diodový „OR“ všech tlačítek na jeden pin ext0. Oboje přináší úsporu až po úpravě desky (bod C + bypass).
   - Pozor na zaseknuté nebo trvale stisknuté tlačítko. Wake na úroveň LOW by panel budil pořád dokola, takže takový pin je potřeba z probouzení vyřadit.
3. **Wi-Fi jen v okně.** Po probuzení se připojit (STA + `oblekacek.local`) a nechat **modem sleep** zapnutý: `WiFi.setSleep(true)`, výchozí v ESP-IDF je minimální modem sleep. Usnout až po zhasnutí. Pro nastavování přidat např. dlouhý stisk, který okno prodlouží na 15–30 min.
4. Volitelně auto light sleep s udrženou Wi-Fi (varianta B). ESP-IDF k tomu potřebuje power management s tickless idle [S2]. **Neověřil jsem**, že předkompilovaný framework Arduino v PlatformIO tuto volbu zapnutou má. Úspora proti C je malá, za to aplikace zůstane dostupná pořád. Na neupravené desce ale B a C stojí skoro stejně, takže **B je zajímavé**, pokud to framework umožní. Doporučuji to vyzkoušet na prototypu a změřit.
5. Omezit jas WS2812B a délku oslav.
6. Volitelně měřit napětí baterie děličem (2 × 100 kΩ na ADC, ~25 µA) a ukazovat stav v aplikaci.

## 6. Levná zmírnění

| Úprava | Úspora | Dostupnost do Vánoc |
|---|---|---|
| Spánek + probuzení tlačítkem místo trvalé Wi-Fi | ~890 → ~180 mAh/den (5×) | Jen firmware. |
| Modem sleep při zapnuté Wi-Fi | ~100 → ~31 mA | Jen firmware. |
| **Odpojovat napájení WS2812B** horním spínačem: PNP (S8550/BC327, Ic ≥ 500 mA) buzený NPN ze sady, nebo P-MOSFET s logickým buzením. Data pin držet LOW, když je pásek bez napájení. Spínat GND (NPN dole) se nedoporučuje, protože pásek se pak může napájet přes datový pin. | ~430 mAh/den | Tranzistory bývají ve startovací sadě. |
| Odpájet / přerušit power LED na DevKitu | ~0,7–1,5 mA, tedy ~10–15 % | Páječka. |
| Napájet přes VIN, ne přes USB konektor (USB převodník zůstane bez napájení) | Až 20 mA, pokud by CP2102 běžel | Jen zapojení. |
| Bypass AMS1117: 1× LiFePO4 přímo na 3V3, nebo úsporné LDO | ~5 mA → ~0 mA, tedy výdrž 4–5× delší | Specializované díly, až po Vánocích. |
| Jiná deska s úsporným LDO a bez trvale napájeného USB převodníku (např. LOLIN32 má v deep sleepu 0,13 mA na 3,7 V [S6]) | Podobně | Po Vánocích. |

## 7. Doporučení

**Na Vánoce (jednobarevný režim):** 4× AA na **VIN + GND**, za **vypínačem** v krabičce. Držák 4× AA lze složit ze dvou bateriových boxů 2× AA ze světýlek zapojených do série, nebo koupit v elektru. Firmware podle bodu C: light sleep s probuzením tlačítkem, Wi-Fi s modem sleepem jen v okně po stisku, dlouhý stisk = delší okno pro nastavení. Očekávaná výdrž je **~10–12 dní na alkalické články**. S Eneloopy (2 sady + nabíječka, běžné v každém elektru) je to výměna asi jednou za týden až deset dní.

**Barevný režim:** **4× NiMH**, ne 4× alkalické. Pásek napájet ze stejné baterie přes spínací tranzistor, případně přes diodu kvůli 5,6 V hned po nabití. Bez odpojování pásku vydrží jen ~3 dny.

**Pokud má být webová aplikace dostupná pořád:** jedině USB nabíječka ze zásuvky a kabel v liště. Na baterie to vychází na výměnu každé ~2 dny.

**Po Vánocích:** bypass AMS1117 (LiFePO4, nebo úsporné LDO či deska). Výdrž stoupne na ~6 týdnů.

**Při stavbě prototypu změřit** (multimetr v sérii s baterií, rozsah mA):

1. Odběr desky ve spánku přes VIN. Hypotéza je ~5 mA; pokud vyjde 20+ mA, je napájený USB převodník.
2. Proud jednoho svítícího puku.
3. Klidový proud zhasnutého kousku WS2812B.

Těmito třemi čísly se tabulky výše dají přepočítat.

## Zdroje

- **[S1]** Espressif, *ESP32 Series Datasheet*: tab. 4-2 (Power Consumption by Power Modes), tab. 5-2 (Recommended Power Supply), tab. 5-4 (RF current). https://documentation.espressif.com/esp32_datasheet_en.pdf
- **[S2]** Espressif, ESP-IDF *Low Power Mode in Wi-Fi Scenarios* (ESP32, v5.4): naměřené průměry modem sleep / auto light sleep. https://docs.espressif.com/projects/esp-idf/en/release-v5.4/esp32/api-guides/low-power-mode/low-power-mode-wifi.html
- **[S3]** Advanced Monolithic Systems, *AMS1117 datasheet*: quiescent current, dropout, max input. https://files.waveshare.com/upload/b/b8/AMS1117-datasheet.pdf
- **[S4]** Worldsemi, *WS2812B datasheet*: napájení +3,7 až +5,3 V, klidový proud 0,6 mA, VIH. https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/8880/WS2812B.pdf
- **[S5]** Espressif, *ESP32-WROOM-32 Datasheet*: tab. 13, VDD33 3,0–3,6 V. https://documentation.espressif.com/esp32-wroom-32_datasheet_en.pdf
- **[S6]** grillbaer, *esp32-power-consumption-test*: naměřené odběry hotových desek (sekundární měření, ne datasheet). https://github.com/grillbaer/esp32-power-consumption-test
- **[S7]** Energizer, *E91 / EN91 product datasheet*: graf kapacity 25–500 mA do 0,8 V, 21 °C. https://data.energizer.com/pdfs/E91_Max_NA.pdf, https://www.farnell.com/datasheets/1571853.pdf
- **[S8]** Panasonic eneloop BK-3MCCE: min. 1900 mAh, 1,2 V. https://farnell.com/datasheets/3684493.pdf
- **[S9]** Silicon Labs, *CP2102/9 datasheet*: tab. 3, napájecí proud. https://silabs.com/Support%20Documents/TechnicalDocs/CP2102-9.pdf
- **[S10]** WCH, *CH340 datasheet*: ICC, ISLP. https://cdn.sparkfun.com/datasheets/Dev/Arduino/Other/CH340DS1.PDF
- **[S11]** Espressif, *ESP32-DevKitC V4 schematic*: AMS1117-3.3, power LED s 2 kΩ, Schottky BAT760. https://dl.espressif.com/dl/schematics/esp32_devkitc_v4_sch.pdf
- **[S12]** Espressif, ESP-IDF *Sleep Modes* (ESP32): ext0/ext1, GPIO wakeup v light sleepu, Wi-Fi se ve spánku neudrží. https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/sleep_modes.html

**Neověřeno z primárních zdrojů:** přesné mAh alkalických článků při malém odběru (hodnoty jsou jen v grafu), práh automatického vypnutí powerbanek, napájení USB převodníku na konkrétním klonu DevKit V1 a podpora auto light sleepu v předkompilovaném frameworku Arduino.
