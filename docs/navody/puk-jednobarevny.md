# Úprava jednobarevného puku

Do puku se připájí **jen 4 vodiče** na 4 místa. Nic dalšího se nepájí. Dvě z těch míst jsou velké kapky cínu u baterií, zbylá dvě mají asi milimetr a připájí se přes vyvrtané díry.

![Čtyři místa, kam se pájí vodiče](../zapojeni/puk-4-spoje.jpg)

| Vodič | Kam | K čemu je |
|---|---|---|
| 1 červený | velká kapka `BT+` | napájení |
| 2 černý | velká kapka `BT−` | zem (GND) |
| 3 modrý | jedna nožička spínače | ESP32 pozná stisk |
| 4 žlutý | spodní konec malého odporu nad čipem | ESP32 rozsvítí světlo |

Čip se jen odřízne nožem. Místa **T** si nevšímej.

Vezmi puk, kterého je nejméně škoda, dva z dvanácti jsou navíc. Postupuj po krocích, po každém se dá přestat.

## Krok 1: dvě měření, bez pájení

Multimetr umí **pípnout, když jsou dvě místa vodivě spojená**. Navíc jím jednou změříme napětí.

1. Vyndej z puku baterie.
2. Černý kabel multimetru dej do `COM`, červený do `VΩ`. Kolečko otoč na značku reproduktoru nebo vlnek.
3. Dotkni se hroty o sebe. Má to pípnout, takže multimetr funguje.
4. **Spínač:** jeden hrot drž na velké kapce `BT−`. Druhým se postupně dotkni všech čtyř nožiček spínače a zapiš si, které pípnou. Čekám, že dvě pípnou a dvě ne.
5. **Řízení světla:** vrať baterie a kolečko otoč na stejnosměrné napětí (`V⎓`, rozsah 20 V). Černý hrot drž na `BT−`, červeným se dotkni místa 4 (spodní konec malého odporu). Zapiš napětí, když puk nesvítí, a potom, když svítí.

| Co vyšlo | Co dál |
|---|---|
| Dvě nožičky spínače pípají. Napětí je zhasnuto asi 0 V, rozsvíceno asi 3 až 4,5 V. | V pořádku, pokračuj krokem 2. |
| Cokoliv jiného | Zastav se a napiš, co vyšlo. Zapojení bude jiné. |

U prvního puku pípaly obě levé nožičky spínače (S1 a S3), modrý vodič proto patří na pravou dolní.

## Krok 2: odříznout čip, bez pájení

1. Ostrým nožem přeřízni všech šest nožiček čipu těsně u černého těla. Tlač kolmo dolů, nejezdi nožem po desce.
2. Tělo čipu sundej pinzetou. Zbytky nožiček na desce můžou zůstat, jen se nesmí navzájem dotýkat.

## Krok 3: zkouška světla, pořád bez pájení

1. Vrať baterie.
2. Vezmi odpor 1 kΩ (hnědá, černá, červená; pětiproužkový hnědá, černá, černá, hnědá). Jednu jeho nožičku drž na kapce `BT+`, druhou se dotkni místa 4 (žlutý).
3. Světlo se má rozsvítit. Po oddálení může chvíli svítit dál, to nevadí.

Když se rozsvítí, úprava bude fungovat a zbývá připájet 4 vodiče. Když ne, zastav se a napiš to.

## Krok 4: připájet 4 vodiče

Baterie zase vyndej. Páječku nastav na 350 °C.

**Nejdřív trénink:** zkus si připájet kousek drátu na jiné místo desky puku, který je navíc, dokud to nepůjde lehce.

**Díry pro spínač a LED:** vodiče nesmí vést po straně součástek, dosedá tam krytka. Vyvrtej proto do destičky dvě malé díry, jednu vedle nožičky spínače a jednu těsně pod malým odporem. Lak kolem nich seškrábni na měď. Vodič prostrč zezadu a připájej ho na odkrytou měď, je tam mnohem víc místa než na samotné nožičce.

![Vyvrtané díry a odškrábnutý lak](../foto/puk-vyvrtane-diry.jpg)

- Vodič v díře musí být izolovaný až k hornímu kraji. Destička je nejspíš hliníková a holý drát by se o ni mohl zkratovat.
- Odkrytá měď z jednoho místa se nesmí dotýkat vedlejší cesty.

**Kabel:** SYKFY 5x2x0,5 stačí na 4 puky. Jak vedou žíly mezi puky, je v návodu [Zapojení všech puků](zapojeni-vsech-puku.md).

Pro každý vodič:

1. Odizoluj asi 2 mm konce a nanes na něj trochu cínu. U míst 3 a 4 ho pak zkrať asi na 1 mm.
2. Desku přilep páskou ke stolu a přilep i vodič, aby konec sám ležel na správném místě. Budeš mít volné ruce.
3. Velké kapky 1 a 2: přilož hrot, za 2 až 4 sekundy se kapka roztaví. Zanoř do ní konec vodiče, oddal hrot a 3 sekundy nehýbej.
4. Malá místa 3 a 4: dej tavidlo a dotkni se plošky i vodiče hrotem s malou kapkou cínu asi na 1 až 2 sekundy.
5. Zatáhni jemně za vodič, jestli drží. Než spoj opravíš, nech ho 10 sekund vychladnout.

Začni velkými kapkami 1 a 2, pak udělej 3 a 4. **Modrý vodič patří na nožičku spínače, která v kroku 1 nepípala.** Na obrázku je vyznačená ta, kde to čekám.

Nakonec vodiče zakápni tavným lepidlem, aby se neutrhly.

## Krok 5: kontrola pípáním

Bez baterií a bez ESP32:

| Mezi čím | Správně |
|---|---|
| červený a černý | nepípá |
| modrý a černý | pípá jen při stisku |
| modrý a červený | nepípá ani při stisku |
| žlutý a černý | nepípá |
| žlutý a červený | nepípá |

Když něco nesedí, puk k ESP32 nepřipojuj.

## Krok 6: zkouška jednoho puku na nepájivém poli

Tohle je zapojení pro zkoušku jednoho puku. Konečné zapojení všech deseti je v návodu [Zapojení všech puků](zapojeni-vsech-puku.md).

Odpory: 1 kΩ (hnědá, černá, červená), 10 kΩ (hnědá, černá, oranžová), 100 Ω (hnědá, černá, hnědá). Pětiproužkové začínají vždy hnědá, černá, černá a čtvrtý proužek je hnědý (1 kΩ), červený (10 kΩ) nebo černý (100 Ω).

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

## Krok 7: zkouška

Firmware se nemění.

1. Připoj USB. Puk nesmí při startu svítit ani blikat.
2. Zmáčkni puk. Má se rozsvítit a v aplikaci se má do 2 sekund změnit A1 (Boty u prvního dítěte).
3. Zmáčkni ho znovu, má zhasnout. Zkus to desetkrát rychle po sobě.
4. Přepni A1 v aplikaci.

Puk bude svítit slaběji než s bateriemi, protože odpor 100 Ω schválně omezuje proud asi na 20 mA. Jas se doladí, až bude puk fungovat.

### Když to nejde

| Co se děje | Co zkontrolovat |
|---|---|
| Něco se zahřívá nebo je cítit | hned odpoj USB a zopakuj krok 5 |
| Puk nesvítí, ale aplikace se mění | žlutý vodič, odpor 1 kΩ, `+V` |
| Puk svítí pořád | odpor 10 kΩ, zbytky nožiček čipu se nesmí dotýkat |
| Stisk nic nedělá | vodič `SW` v `h1`, `GND` v modré liště |
| ESP32 nenaběhne | odpoj puk; když pak naběhne, je v puku zkrat |
