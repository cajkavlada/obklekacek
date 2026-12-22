# Úprava jednobarevného puku

Cíl: tlačítko v puku čte ESP32 a světlo v puku spíná ESP32. Z puku povedou 4 vodiče: `SW`, `LED`, `+V` a `GND`.

Zapojení desky je odhadnuté z fotky, proto se nejdřív měří a teprve potom pájí. Vezmi puk, kterého je nejméně škoda, dva z dvanácti jsou navíc.

## Co si připravit

- multimetr, páječku s tenkým hrotem (350 °C), cín, tavidlo, pinzetu, ostrý nůž
- 4 tenké vodiče dlouhé asi 20 cm, nejlépe modrý, žlutý, červený a černý
- odpory 100 Ω (hnědá, černá, hnědá), 1 kΩ (hnědá, černá, červená) a 10 kΩ (hnědá, černá, oranžová). U pětiproužkových jsou to: hnědá, černá, černá, **černá** (100 Ω), **hnědá** (1 kΩ), **červená** (10 kΩ).

## Mapa součástek

![Popsané součástky na desce puku](../zapojeni/puk-soucastky.jpg)

Drž desku tak, aby `BT+` bylo vpravo nahoře a `BT−` vlevo dole, stejně jako na fotce.

| Značka | Co to je |
|---|---|
| S1–S4 | čtyři nožičky spínače |
| T1, T2, T3 | nožičky tranzistoru, který spíná světlo. T3 je ta samotná vlevo. |
| R1 | nejspíš odpor, který omezuje proud do LED |
| R2 | odpor mezi čipem a tranzistorem |
| ČIP | šestinohý čip, ten se odstraní |
| P1 | levá horní nožička čipu, nejspíš vede přes R2 k T1 |

## Část 1: měření (nic se nepájí)

Zapisuj si výsledky do tabulky na konci téhle části.

### S bateriemi

1. **Napětí.** Multimetr na `V⎓` (rozsah 20 V), černý kabel v `COM`, červený v `VΩ`. Černý hrot na `BT−`, červený na `BT+`. Zapiš napětí a počet baterií.
2. **Proud.** Červený kabel přendej do zdířky `10A` a přepni na `A⎓` 10 A. Jeden konec jedné baterie odděl od kontaktu kouskem papíru a hroty se dotkni baterie a kontaktu, takže proud teče přes multimetr. Rozsviť puk a zapiš proud, například `0,08 A`.
3. **Hned vrať červený kabel do `VΩ`.** V proudové zdířce by další měření napětí udělalo zkrat.

### Bez baterií

Vyndej baterie. Multimetr na pípák (značka reproduktoru nebo vlnek).

4. **Spínač.** Černý hrot drž na `BT−` a červeným zkus postupně S1 až S4 bez stisku. Zapiš, které pípají. Potom zkus totéž s černým hrotem na `BT+`.
5. **Druhý pól spínače.** Hrot dej na nožičku, která v kroku 4 nepípala, druhý na `BT−` a zmáčkni spínač. Má pípnout jen při stisku.
6. **Tranzistor.** Zkus, jestli T2 pípá proti `BT−`, a potom, jestli pípá proti `BT+`.
7. **Odpory.** Přepni na `Ω` (rozsah 200 Ω) a změř R1 z jednoho konce na druhý. Potom na rozsahu 20 kΩ změř odpor mezi P1 a T1.

### Výsledky

| Měření | Výsledek |
|---|---|
| Počet baterií a napětí | |
| Proud při svícení | |
| Nožičky spínače, které pípají na `BT−` / na `BT+` | |
| Druhý pól při stisku pípne na `BT−` | ano / ne |
| T2 pípá na | `BT−` / `BT+` / nic |
| R1 | |
| P1–T1 | |

### Co z toho plyne

| Co vyšlo | Co dál |
|---|---|
| Spínač i T2 pípají na `BT−` | Varianta A, pokračuj částí 2. |
| T2 pípá na `BT+` | **Nepájej.** Tranzistor by z ESP32 nešel vypnout, použije se tranzistor ze sady (varianta C). |
| Spínač pípá na `BT+` | **Nepájej a nepřipojuj ESP32.** Do vstupu by šlo napětí baterie. |
| Cokoliv jiného | **Nepájej** a výsledky pošli do vlákna i s ostrou fotkou desky. |

## Část 2: úprava (varianta A)

Baterie musí být venku.

1. **Odstraň čip.** Všech šest nožiček opatrně přeřízni nožem těsně u černého těla, tlač kolmo dolů a neujížděj po desce. Tělo sundej pinzetou a zbytky nožiček odpájej. Tranzistor, R1 a R2 nech být.
2. **Zkontroluj plošky po čipu.** Sousední nesmí být spojené cínem.
3. **Připájej vodiče.** Plošku i vodič nejdřív pocínuj, pak je spoj krátkým dotykem.

| Vodič | Kam na desce |
|---|---|
| `GND` (černý) | `BT−` |
| `+V` (červený) | `BT+` |
| `SW` (modrý) | nožička spínače, která bez stisku **nepípala** na `BT−` |
| `LED` (žlutý) | ploška po P1. Když je moc malá, spodní konec R2. |

Jestli je deska hliníková, odvádí teplo. Pak pomůže teplota 380 °C a víc tavidla, na jednom místě ale nedrž páječku déle než asi 3 sekundy.

4. **Zajisti vodiče** kapkou tavného lepidla, aby se neutrhly plošky.
5. **Přeměř to** bez baterií a bez ESP32:

| Mezi čím | Správně |
|---|---|
| `+V` a `GND` | nepípá |
| `SW` a `GND` bez stisku | nepípá |
| `SW` a `GND` se stiskem | pípá |
| `SW` a `+V`, bez stisku i se stiskem | nepípá |
| `LED` a `GND` | nepípá |
| `LED` a `+V` | nepípá |

Když něco nesedí, puk k ESP32 nepřipojuj.

## Část 3: zapojení na nepájivé pole

Puk nahradí tlačítko A1 a LED A1. Zbytek pole zůstane, jak je. **Odpoj USB.**

![Zapojení puku na nepájivé pole](../zapojeni/puk-na-poli.png)

1. Vyndej tlačítko A1 (řádky 1 a 3) a jeho propojku z `a3`.
2. Vyndej LED A1 a její odpor 220 Ω (řádek 42). Vodiče `D32` v `j1` a `D23` v `j42` nech být.
3. Zapoj:

| Co | Odkud | Kam |
|---|---|---|
| Odpor 1 kΩ | g42 | d42 |
| Odpor 10 kΩ | a42 | modrá lišta (−) |
| Nový vodič z ESP32 | `VIN` (někde `5V`) | j63 |
| Odpor 100 Ω | g63 | d63 |
| Puk `SW` | modrý | h1 |
| Puk `LED` | žlutý | c42 |
| Puk `+V` | červený | c63 |
| Puk `GND` | černý | volná díra v modré liště (−) |

4. Zkontroluj, že se vodič z `VIN` nedotýká ničeho jiného. Je na něm 5 V a ostatní piny ESP32 snesou jen 3,3 V.

## Část 4: zkouška

Firmware se nemění.

1. Připoj USB. Puk nesmí při startu svítit ani blikat.
2. Zmáčkni puk. Má se rozsvítit a v aplikaci se má do 2 sekund změnit A1 (Boty u prvního dítěte).
3. Zmáčkni ho znovu, má zhasnout. Zkus to desetkrát rychle po sobě.
4. Přepni A1 v aplikaci.

Puk bude svítit slaběji než s bateriemi, protože odpor 100 Ω schválně omezuje proud asi na 20 mA. Jestli má R1 v puku správnou hodnotu, půjde odpor 100 Ω zmenšit nebo vynechat. To se určí podle proudu z kroku 2 v části 1.

### Když to nejde

| Co se děje | Co zkontrolovat |
|---|---|
| Něco se zahřívá nebo je cítit | hned odpoj USB a zopakuj měření z konce části 2 |
| Puk nesvítí, ale aplikace se mění | vodič `LED` na P1, odpor 1 kΩ, `+V` |
| Puk svítí pořád | odpor 10 kΩ, sousední plošky po čipu |
| Stisk nic nedělá | vodič `SW` v `h1`, `GND` v modré liště |
| ESP32 nenaběhne | odpoj puk; když pak naběhne, je v puku zkrat |
