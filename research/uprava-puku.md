# Úprava puků pro ESP32

Průzkum k issue [#5 Úprava puků pro ESP32](https://github.com/cajkavlada/obklekacek/issues/5).
Otázka: jak upravit puky, aby spínač šel přímo na vstup ESP32 (`INPUT_PULLUP` proti GND) a světlo řídilo ESP32.

## Jak číst tento dokument

Každé tvrzení je označené zdrojem:

- **[foto]**: odvozeno jen z fotek `docs/foto/puk-jednobarevny.jpg`, `docs/foto/puk-barevny.jpg` a fotky součástek ze sady. Rozlišení je 384×512 px, takže popisky součástek nejsou čitelné. **Zapojení desek je odhad**, je potřeba ho ověřit multimetrem na prvním kusu (viz kontrolní seznamy níže).
- **[DS]**: ověřeno v datasheetu nebo u výrobce, odkaz v sekci Zdroje.
- **[výpočet]**: odvozeno z hodnot [DS] Ohmovým zákonem.

## Shrnutí

1. **Jednobarevný puk: doporučená varianta A.** Odstranit jen malý 6pinový čip (řídicí IC). Tranzistor na desce ponechat a ESP32 ho bude spínat místo čipu. Spínač pak spíná vodič proti GND. LED svítí stejně jako v originále, z bateriového napětí, které přivede společný vodič. **Z puku vedou 4 vodiče: GND, +V (baterie), SW (spínač), LED (řízení tranzistoru).** +V a GND mohou být společné pro více puků. Tranzistor ze sady není potřeba. To se hodí, protože na fotce sady je vidět nanejvýš pár tranzistorů [foto], ne deset.
2. Přímé napájení 4 bílých LED z pinu ESP32 (3,3 V) **funguje jen napůl**. Bílá LED potřebuje kolem 2,6–2,8 V a výstup ESP32 má pod zátěží zaručeno jen 2,64 V [DS]. Puk by svítil slabě a každý jinak. Hodí se nanejvýš na pokus na nepájivém poli, ne na zeď.
3. Když tranzistor na desce nepůjde použít (je to P-kanál nebo nejde určit), použije se **varianta C**: tranzistor NPN ze sady v krabičce, báze přes **1 kΩ**, LED z bateriového napětí přes odpor **33 Ω (4,5 V) / 47 Ω (5 V)** na puk.
4. **Barevný puk:** odstranit 8pinový čip (případně i IR přijímač). Na střed desky nalepit kousek pásku WS2812B 144/m se 3 LED, **cca 21 × 10–12 mm** [DS]. Podle fotky se tam vejde s velkou rezervou [foto]. Boční spínač zůstává. **Z puku vede 5 vodičů: +5V, GND, DIN, DOUT, SW.**
5. Pro WS2812B nedávat víc než 5,3 V (4 alkalické AA = 6 V je příliš) [DS]. Data 3,3 V z ESP32 jsou mimo specifikaci, pokud je pásek napájený plnými 5 V. Při napájení 4,5 V vycházejí na hraně [DS, výpočet].

---

## 1. Co je na deskách (podle fotek)

### Jednobarevný puk [foto]

- Deska s popiskem **„WS-9665“**, světlý (pravděpodobně hliníkový nebo FR4) plošný spoj s viditelnými cestami.
- **4 bílé SMD LED** velikosti zhruba 3,5 × 2,8 mm, nejspíš 2835 nebo 3528.
- **Středový SMD mikrospínač** se 4 ploškami (dvě a dvě jsou uvnitř spínače propojené).
- **Malé IC v pouzdře SOT-23-6** (6 vývodů). Nejspíš levný jednorázově programovatelný mikrokontrolér nebo obvod „jedno tlačítko zap/vyp“, který si pamatuje stav. Takové čipy existují, např. Padauk PMS150C v pouzdře SOT-23-6 [DS: LCSC]. Konkrétní typ z fotky přečíst nejde.
- **Tranzistor SOT-23** (3 vývody) vedle IC. Nejspíš spíná LED. Jestli je to MOSFET N, MOSFET P nebo bipolární NPN, z fotky nejde poznat.
- **2–3 drobné pasivní součástky** (rezistory nebo kondenzátor) u IC a tranzistoru. Jedna z nich je pravděpodobně odpor v sérii s LED, další odpor do gate/báze.
- Pájecí body **BT+** (vpravo nahoře) a **BT−** (vlevo dole) jsou šrouby/pružiny bateriových kontaktů.

### Barevný puk [foto]

- Deska přibližně čtvercová (cca 55 mm, odhad podle pouzdra Ø ~7 cm), mnoho volného místa.
- **3 RGB LED 5050** (6 plošek), **2 bílé SMD LED**, uprostřed **IR přijímač**, **8pinový čip SOIC-8** (mikrokontrolér), **tranzistor SOT-23**, několik pasivních součástek.
- **Mikrospínač na pravém okraji desky**, ovládaný zboku přes pouzdro.
- Pájecí body baterie vlevo nahoře a vpravo dole (**„+“**). Dole u okraje vyčnívá černý díl, buď vývod, nebo posuvný vypínač. Z fotky to nejde určit, ověřit.

---

## 2. Kolik proudu snese ESP32 a kolik chtějí LED

| Údaj | Hodnota | Zdroj |
|---|---|---|
| Výstup ESP32 v log. 1, VOH | min. 0,8 × VDD = **2,64 V** (při 3,3 V) | [DS] ESP32 datasheet, tab. 5-3 |
| Proud z pinu (IOH), max. síla buzení | ~40 mA (klesá na ~29 mA, když jich v doméně táhne víc) | [DS] tab. 5-3, pozn. 2 |
| Výchozí síla buzení | úroveň 2 ≈ **20 mA** (volby ~5/10/20/40 mA) | [DS] příloha A.1, pozn. 8 |
| Celkový výstupní proud všech IO | 1200 mA (absolutní maximum) | [DS] tab. 5-1 |
| Vnitřní pull-up | **45 kΩ** | [DS] tab. 5-3 |
| Bílá LED 2835 0,2 W, Vf při 60 mA | min. 2,6 / typ. 2,8 / max. 3,4 V | [DS] Bridgelux DS74 |
| Bílá LED 2835, max. trvalý proud | 150 mA (u 0,2W typů); jmenovitě 60 mA | [DS] Bridgelux DS74 |

Závěr [výpočet]: při malém proudu (pár mA) má bílá LED Vf kolem 2,6–2,7 V (V-A křivka v DS74 začíná u ~2,55 V). Na pinu 3,3 V zbývá na odpor jen ~0,5 V a pod zátěží ještě méně (zaručeno 2,64 V). Čtyři LED paralelně přímo z GPIO dají celkem asi **5–15 mA**, tedy jen ~1–4 mA na LED, a to nerovnoměrně podle Vf jednotlivých kusů. Originál z baterie je pouští pravděpodobně desítkami mA. **Přímé buzení z GPIO na zeď nedoporučuji.** Na nepájivém poli s LED ze sady (červená/zelená, Vf ~2 V) přímé buzení naopak funguje dobře: 3,3 V − 2,0 V ≈ 1,3 V / 220 Ω ≈ 6 mA.

---

## 3. Jednobarevný puk: postup úpravy

### Cíl zapojení

```
          puk                               krabička
 BT+  ──────────────────────── +V  (baterie 3×AA, ~4,5 V, společné)
 BT−  ──────────────────────── GND (společné)
 spínač (druhý pól) ────────── SW   → GPIO tlačítka (INPUT_PULLUP)
 gate/báze tranzistoru ─────── LED  → GPIO LED (+ 10–100 kΩ na GND, viz níže)
```

Spínač spíná SW proti BT− (= GND). Tranzistor puku spíná LED stejně jako dřív, jen ho místo čipu ovládá ESP32. Jas jde dál ladit PWM (LEDC) z ESP32.

### Krok 0: první kus jen proměřit (multimetr, viz kontrolní seznam 3.1)

Než se cokoliv odpájí, zjistit na **prvním kuse**:
1. Kolik baterií puk měl (napětí originálu). Odhad: 3× AAA = 4,5 V. Ověřit podle bateriového prostoru.
2. Kterým pólem je spínač připojený na **BT−**. **Musí to být BT−.** Kdyby šel na BT+, nesmí se SW vodič připojit k ESP32, protože by do pinu pustil napětí baterie. Pak je potřeba cestu u spínače přeříznout (viz krok 3).
3. Kam vedou vývody tranzistoru (BT−, LED, přes odpor na IC) a jaký je to typ (viz 3.1).

### Krok 1: odstranit IC (SOT-23-6)

- Pouze mikropájkou: na všechny 3 vývody jedné strany nanést velkou kapku cínu, prohřát je najednou a pinzetou tu stranu nadzvednout. Pak totéž na druhé straně.
- Jednodušší alternativa: vývody čipu opatrně přeříznout ostrým nožem nebo malými štípačkami u těla čipu a zbytky vývodů odpájet. Desce nevadí, čip už nebude potřeba.
- Proč: čip by jinak dál četl spínač a spínal tranzistor, a s ESP32 by se praly. Bez napájení by navíc jeho vstupy mohly ovlivnit linky. Odstranění je nejčistší.

### Krok 2: tranzistor ponechat a připájet vodič „LED“

- Na plošku, kam vedl výstup čipu do tranzistoru (přes odpor do gate/báze), připájet vodič **LED**. Odpor ponechat, poslouží jako sériový odpor z GPIO.
- **Pull-down:** po resetu a při bootu je pin ESP32 ve vysoké impedanci. Aby LED neblikaly a MOSFET nezůstal napůl otevřený, dát mezi LED vodič a GND odpor **10 kΩ** (ze sady, klidně v krabičce na nepájivém poli) [výpočet: 3,3 V / 10 kΩ = 0,33 mA, zanedbatelné].
- Podmínky, kdy varianta A funguje (ověřit v kroku 0):
  - **MOSFET N** zapojený mezi katody LED a BT− (spínání na straně země): z 3,3 V GPIO to funguje, pokud jde o „logic-level“ typ. Malé SOT-23 MOSFETy v levných svítidlech takové obvykle jsou, ale ověřit to jde jen zkouškou (krok 5).
  - **NPN** se sériovým odporem do báze: z 3,3 V funguje vždy.
  - **MOSFET P / PNP na straně BT+** (source na BT+): z 3,3 V GPIO ho **nejde spolehlivě vypnout**, protože při +V = 4,5 V zůstane U_GS ≈ −1,2 V. Pak použít **variantu C**.

### Krok 3: spínač jako čistý kontakt proti GND

- Po odstranění IC vede druhý pól spínače (ten, který není na BT−) jen na prázdnou plošku po čipu, případně přes odpor. Na tento pól spínače (nebo přímo na plošku spínače) připájet vodič **SW**.
- Ověřit: SW–BT− je **rozpojeno**, po stisku **zkrat (< 1 Ω)**. Proti BT+ je SW **rozpojeno** v obou stavech.
- Kdyby spínač vedl na BT+: přeříznout nožem cestu u pólu spojeného s BT+ (2 rýhy a vyškrábnout měď mezi nimi), drátem spojit tento pól s BT− a SW vzít z druhého pólu.
- Pull-up dává ESP32 (45 kΩ vnitřní [DS]). Pro dlouhé vodiče v liště je bezpečnější přidat vnější 10 kΩ na 3,3 V v krabičce. To patří do tiketu o zapojení a rušení, tady jen poznámka.

### Krok 4: napájení a vodiče

- Odpájet nebo odstřihnout bateriové pružiny. **BT+** a **BT−** jsou pak pájecí body pro vodiče +V a GND.
- Do zadního krytu (bateriového prostoru) vyvrtat otvor pro 4 vodiče a vodiče u otvoru zajistit (tavné lepidlo, stahovací pásek) proti vytržení.
- **Počet vodičů z puku: 4** (+V, GND, SW, LED). U ethernetového kabelu (8 žil) se na jeden kabel vejdou 2 puky: 2 × (SW, LED) + společné +V a GND = 6 žil, zbylé 2 můžou zdvojit GND a +V. Konkrétní vedení řeší tiket o rozvržení a kabeláži.
- Napájecí napětí +V volit stejné, jaké měl puk z baterií (odhad 4,5 V). Pak sedí původní odpor u LED a jas bude stejný jako v originále.

### Krok 5: oživení prvního kusu (bez ESP32)

1. Přivést +V/GND (např. 3×AA z držáku světýlek).
2. Vodič LED přes 1 kΩ připojit na **3,3 V** (z ESP32 desky nebo z napájecí lišty pole): LED se musí rozsvítit. Na GND: musí zhasnout.
3. Ampérmetrem v přívodu +V změřit proud puku při svícení. To je číslo do tiketu o spotřebě. Pro srovnání změřit i originální puk s bateriemi před úpravou (krok 0).
4. Až potom připojit k ESP32.

### Varianta C (záložní): tranzistor ze sady v krabičce

Když je tranzistor na puku P-kanál, nejde určit, nebo je poškozený:
- Odstranit IC i tranzistor puku. Plošky drain/kolektoru (= katody LED) vyvést vodičem **LED−**, BT+ (anody) vodičem **+V**.
- V krabičce na puk: **NPN** (2N2222/PN2222, BC547, S8050, podle toho, co sada obsahuje; počet tranzistorů v sadě je z fotky nejistý [foto]), emitor na GND, kolektor na LED−, báze přes **1 kΩ** z GPIO, a 10 kΩ báze–GND.
  - [výpočet] I_B = (3,3 − 0,7) / 1 kΩ ≈ 2,6 mA. Při saturačním zesílení ~10–20 to stačí na 25–50 mA kolektoru. To pokryje 4 LED po ~10 mA a s rezervou je v limitu pinu (20 mA výchozí síla [DS]).
- Odpor v sérii s LED: pokud na puku žádný není (ověřit, viz 3.1), dát do krabičky na puk jeden odpor:
  - +V = 4,5 V: R ≈ (4,5 − 2,8 − 0,2) / 0,040 ≈ **33 Ω** (~40 mA na 4 LED). Výkon 0,05 W, stačí běžný ¼W odpor.
  - +V = 5 V: R ≈ (5 − 2,8 − 0,2) / 0,040 ≈ **47 Ω**.
  - Paralelní LED na jednom odporu se proudem nedělí přesně rovnoměrně. U levných svítidel je to běžné a na podsvícení stačí.
- Vodičů z puku jsou stejně **4** (+V, GND, SW, LED−). Nevýhoda: 10 tranzistorů a 20 odporů navíc v krabičce.

### Varianta B (jen pokus): LED přímo z GPIO

- Odstranit IC, přemostit tranzistor (drain–source drátkem), takže katody jdou na GND, a anody (BT+) připojit vodičem na GPIO přes **22–47 Ω**.
- 3 vodiče (GND, SW, LED), ale slabý a nerovnoměrný jas (viz kapitola 2). **Nedoporučuji**, uvedeno jen pro úplnost.

### 3.1 Kontrolní seznam multimetrem: jednobarevný puk (první kus)

| # | Měření | Režim | Očekávání / co z toho plyne |
|---|---|---|---|
| 1 | Napětí originálních baterií, počet článků | V DC | Odhad 4,5 V (3×AAA) → stejné +V v krabičce |
| 2 | Proud originálu při svícení (ampérmetr do série s baterií) | mA DC | Referenční jas; číslo pro výpočet spotřeby |
| 3 | Spínač: oba páry plošek proti BT− a BT+ | propojení (pípák) | Jeden pár **trvale na BT−** ✔. Pokud na BT+, upravit podle kroku 3 |
| 4 | Každá LED v diodovém režimu (červený hrot na anodu) | dioda | LED slabě blikne, ~2,5 V. Zjistit, zda **anody jsou na BT+** a katody spolu |
| 5 | Je mezi katodami LED a tranzistorem rezistor? | Ω | Odpor = omezení proudu je na desce; jinak doplnit (varianta C) |
| 6 | Vývody tranzistoru: který je na BT−, který na katody LED, který přes odpor na IC | propojení | Tranzistor na BT− (strana země) → varianta A. Na BT+ → spíš P-kanál → varianta C |
| 7 | Typ tranzistoru v diodovém režimu (bez napájení) | dioda | NPN: B→E i B→C ~0,6–0,7 V. MOSFET N: jen S→D ~0,5–0,7 V (body dioda), gate nikam nevede. Popisek na pouzdře (2–3 znaky) zkusit dohledat jako „SOT-23 marking code“ |
| 8 | Po úpravě: BT+ proti BT− | Ω | Žádný zkrat (desítky kΩ a víc, nebo „OL“) |
| 9 | Po úpravě: SW proti BT− bez stisku / se stiskem | Ω | OL / < 1 Ω |
| 10 | Po úpravě: SW proti BT+ | Ω | OL v obou stavech spínače |

---

## 4. Barevný puk: postup úpravy

### Vejde se 3 LED z pásku 144/m?

- Rozteč LED při 144/m: 1000 / 144 ≈ **6,94 mm** [výpočet], 3 LED ≈ **20,8 mm** délky.
- Šířka pásku 144/m se podle výrobce liší: **10 mm** (bastelgarage, 2 mm tloušťka) [DS], **12 mm** (Pololu, varianta v silikonové hadici 4,6 mm) [DS]. IP30 = bez hadice, tedy nižší a spíš užší.
- Deska barevného puku má podle fotky prostor ~55 mm a střední pole mezi LED ~25 mm [foto, odhad]. **Kousek 21 × 10–12 mm se vejde s velkou rezervou.**
- Pozor: u 144/m jsou pájecí plošky mezi LED velmi malé. Stříhat přesně v místě značky a pájet tence a rychle.

### Postup

1. **Proměřit** spínač (stejně jako 3.1, body 3, 8–10): jeden pól na „−“ baterie, druhý na vstup 8pinového čipu.
2. **Odstranit 8pinový čip (SOIC-8)**: kapka cínu přes všechny 4 vývody jedné strany, prohřát a nadzvednout, pak druhá strana. Nebo vývody přeříznout u těla. Tím je mrtvá veškerá původní elektronika (RGB LED, bílé LED, IR). **IR přijímač** vyštípnout, pokud by překážel plochému uložení pásku (vyčnívá; rozhodnutí: IR se nepoužije).
3. **Spínač ponechat** (je na okraji a pouzdro ho mechanicky ovládá zboku). Vodič **SW** připájet na pól, který vedl do čipu. Druhý pól je na „−“ (GND).
4. Bateriové kontakty odstranit. Plošky „+“ a „−“ desky nechat nezapojené, nebo „−“ použít jako GND pro spínač (pak je GND jen jeden vodič).
5. **Nalepit pásek** se 3 LED doprostřed desky, přes místo původních LED. Pásek má vlastní lepicí vrstvu. Pod ni dát izolaci (kaptonová nebo obyčejná izolační páska), protože spodní strana pásku leží na cestách desky. Pojistit kapkou tavného lepidla na koncích. Šipka na pásku (směr dat) musí směřovat od DIN k DOUT.
6. **Pájení k pásku:** na vstupní konec **+5V, GND, DIN**, na výstupní konec **DOUT**. Spoj GND pásku s GND spínače přímo v puku.
7. Do pouzdra vyvrtat otvor pro vodiče a zajistit je proti vytržení.

**Vodičů z puku: 5** (+5V, GND, DIN, DOUT, SW). V řetězu se DOUT puku spojí s DIN dalšího puku. Vodič DOUT se proto vrací kabelem zpět do lišty, pokud řetěz nevede přímo z puku do puku.

### Napájení a data WS2812B

| Údaj | Hodnota | Zdroj |
|---|---|---|
| Napájení VDD | **3,5–5,3 V** | [DS] WS2812B |
| Vstup DIN log. 1 (VIH) | **≥ 0,7 × VDD** | [DS] WS2812B |
| Proud na LED při plné bílé | ~50–60 mA | [DS] Pololu, bastelgarage |
| Doporučení | ≥ 100 µF na napájení pásku, 100–500 Ω v sérii s datovým vodičem | [DS] Pololu |

Důsledky [výpočet]:
- VDD = 5,0 V → VIH = 3,5 V. ESP32 dává 3,3 V, to je **mimo specifikaci** (často funguje, ale nespolehlivě; Pololu to výslovně uvádí).
- VDD = 4,5 V (3× AA alkalické) → VIH = 3,15 V. 3,3 V z ESP32 **projde, ale na hraně** (VOH pod zátěží je zaručeno jen 2,64 V, datový vstup ale téměř nic nebere).
- 4× AA alkalické = 6 V **překračuje 5,3 V**, pásek přímo z nich nenapájet. 4× NiMH (~4,8–5,2 V) nebo 3× AA alkalické jsou v pořádku. Výběr baterie patří do tiketu o napájení.
- Elektrolytický kondenzátor 100 µF/25 V je podle fotky ve startovací sadě [foto]: dát ho na začátek řetězu v krabičce. Odpor 330 Ω (sada) do datového vodiče hned u ESP32.
- 30 LED × 60 mA = 1,8 A při plném jasu [výpočet]. Firmware musí jas omezit (např. 10–20 %). Patří do tiketu o spotřebě.

### 4.1 Kontrolní seznam multimetrem: barevný puk (první kus)

| # | Měření | Očekávání |
|---|---|---|
| 1 | Spínač: který pól je na „−“ baterie | jeden pól trvale na „−“ |
| 2 | Černý díl u spodního okraje: vypínač, nebo vývod? | Pokud je to vypínač v napájení, po úpravě je nepodstatný |
| 3 | Po nalepení pásku: +5V proti GND pásku | žádný zkrat |
| 4 | SW proti GND bez stisku / se stiskem | OL / < 1 Ω |
| 5 | Plošky pásku proti cestám desky pod ním | OL (izolace drží) |
| 6 | Funkční test: pásek z 4,5 V, DIN z ESP32 přes 330 Ω, ukázka `strandtest` z knihovny Adafruit NeoPixel | všechny 3 LED, správné pořadí barev |

---

## 5. Doporučení pro prototyp na nepájivém poli (21.–22. 12.)

- Tlačítko ze sady mezi GPIO a GND (`INPUT_PULLUP`) odpovídá upravenému spínači puku.
- LED ze sady + 220 Ω přímo z GPIO odpovídá vodiči LED. Varianta A je pro firmware totožná: GPIO v log. 1 = svítí. Firmware se mezi pokusem a zdí nemění.
- Jakmile bude upravený první puk, zapojit ho na pole místo LED ze sady (4 vodiče přes svorkovnici nebo dupont kabely) a ověřit kroky 3.1/8–10 a krok 5.

## Co zůstává otevřené

- Skutečný typ tranzistoru a IC na jednobarevné desce. Z fotky nejde určit, rozhodne měření na prvním kusu (varianta A vs. C).
- Napětí originálních baterií a proud originálu (krok 0). Na tom stojí volba +V a výpočet spotřeby.
- Spolehlivost dat WS2812B ze 3,3 V při napájení 4,5–5 V otestovat hned, jak dorazí pásek.

## Zdroje

- Espressif: *ESP32 Series Datasheet*, kap. 5.1–5.3 (tab. 5-1, 5-2, 5-3) a příloha A.1. https://documentation.espressif.com/esp32_datasheet_en.html (PDF: https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)
- Bridgelux: *DS74 SMD 2835 0.2W 3V Data Sheet* (Vf 2,6/2,8/3,4 V při 60 mA, max. 150 mA, pouzdro 2,8 × 3,5 mm). https://www.bridgelux.com/sites/default/files/resource_media/DS74%20SMD%202835%200.2W%203V%20Data%20sheet%20Rev%20C_20170817.pdf
- Worldsemi: *WS2812B datasheet* (VDD 3,5–5,3 V, VIH 0,7 VDD, DIN/DOUT). https://cdn.shopify.com/s/files/1/0174/1800/files/WS2812B-LED-datasheet.pdf
- Pololu: *Addressable High-Density RGB 72-LED Strip, 5V, 0.5m (WS2812B)*, 144 LED/m, šířka 12 mm, min. log. 1 3,5 V, 100 µF, 100–500 Ω. https://www.pololu.com/product/2551
- bastelgarage.ch: *WS2812B 144LED/m Strip*, šířka 10 mm, tloušťka 2 mm, ~60 mA/LED. https://www.bastelgarage.ch/ws2812b-144led-m-led-neopixel-strip-6-9cm-1-1761
- LCSC: Padauk PMS150C-U06 (příklad levného OTP mikrokontroléru v SOT-23-6, jen ilustrace, typ na desce neověřen). https://www.lcsc.com/product-detail/C168658.html
