# Zapojení všech puků

Plus a minus jsou společné. Každý puk má navíc jen svou žílu pro LED a svou pro spínač. Jeden kabel SYKFY 5x2x0,5 (10 žil) tak stačí na **4 puky** a na všech 10 jsou potřeba **3 kabely**.

![Celkové schéma](../zapojeni/vsechny-puky.png)

| Kabel | Puky |
|---|---|
| 1 | A2, A3, A4, A5 (horní puky, dítě A) |
| 2 | B2, B3, B4, B5 (horní puky, dítě B) |
| 3 | A1, B1 (boty), čtyři žíly zůstanou volné |

## Které žíly jsou které

Barevné žíly rozeznáš hned. Bílé vypadají všechny stejně, proto dostanou čísla a najdou se pípáním. Spoléhat na to, která bílá vede vedle které barevné, se nemusí.

| Číslo | Barevná žíla | Bílá žíla |
|---|---|---|
| 1 | plus (vezmi červenou, pokud tam je) | minus |
| 2 | LED prvního puku | spínač prvního puku |
| 3 | LED druhého puku | spínač druhého puku |
| 4 | LED třetího puku | spínač třetího puku |
| 5 | LED čtvrtého puku | spínač čtvrtého puku |

Zapiš si, která barva má které číslo, a drž to u všech kabelů stejně.

**Jak najít bílé** (kabel není nikam připojený, multimetr na pípání):

1. **Minus (bílá 1), než začneš pájet:** odizoluj oba konce kabelu. Na konci v krabičce zkruť jednu bílou s červenou. Na druhém konci najdi bílou, která pípá s červenou, a na obou koncích na ni nalep štítek 1. Pak konce zase rozpoj.
2. **Minus u prvního puku:** stáhni plášť z celého úseku od prvního puku až na konec. Žíly pak leží volně a bílou 1 od označeného konce jen sleduješ prsty.
3. **Minus u dalších puků:** je to bílá, která pípá s `BT−` předchozího připájeného puku.
4. **Spínače (bílé 2 až 5):** na spínač puku použij kteroukoliv zbylou bílou, na pořadí nezáleží. Až bude připájená, drž v krabičce jeden hrot na bílé 1, druhým zkoušej ostatní bílé a mačkej ten puk. Která pípne jen při stisku, ta patří k němu. Hned na ni nalep číslo.

## Odpory

Tři odpory na každý puk nejsou potřeba. Stačí jeden nový na puk:

| Odpor | Kde | Kolik |
|---|---|---|
| 220 Ω na vodiči LED | na poli, zůstanou ty od původních LED | 10, už tam jsou |
| 100 Ω na plus | **v každém puku**, mezi společným plus a `BT+` | 10 |
| 10 kΩ u B5 | na poli z `i37` na horní červenou lištu | 1, už tam je |

- Odpor na plus nejde dát do krabičky. Plus je společné, takže by jeden odpor sdílely všechny puky a světlo by sláblo podle toho, kolik jich svítí.
- Se 100 Ω vychází asi 15 mA na puk (odhad). Všech deset puků si tak vezme asi 150 mA, což adaptér 5 V / 2 A i ESP32 zvládnou.
- Bez odporu by puky braly dohromady kolem 0,6 A přes ESP32 a to by se mohlo při oslavě restartovat.
- Odpor 1 kΩ (1,2 kΩ) na vodiči LED a 10 kΩ na zem, které byly u zkoušky jednoho puku, nejsou nutné. Bez 10 kΩ můžou puky při zapnutí krátce bliknout, to nevadí.

## Spoje v puku

Vodiče přijdou zezadu, do prostoru po bateriích.

1. **Plus:** v místě puku přestřihni jen žílu plus. Oba její konce zkruť s jednou nožičkou odporu, připájej a zaizoluj. Druhou nožičku odporu připájej na `BT+`, taky ji zaizoluj.
2. **Minus:** přestřihni bílou 1 a oba její konce připájej do velké kapky na `BT−`.
3. **LED** (barevná žíla toho puku) patří k malému odporu, **spínač** (bílá) k nožičce spínače.
4. Žíly pro další puky jen procházejí, nestříhej je. Za pukem zbude kus jeho žíly LED a spínače, ten odstřihni a zaizoluj.
5. Poslední puk na kabelu má plus a minus jen jedním koncem.

## Zapojení na poli

![Nepájivé pole pro puky](../zapojeni/pole-pro-puky.png)

Vodiče z ESP32 a odpory 220 Ω zůstanou, jak jsou. **Odpoj USB.**

1. Vyndej tlačítka a LED ze sady a krátké propojky od tlačítek.
2. Když je u A1 zkušební zapojení puku, vrať do řádku 42 odpor 220 Ω (`g42` a `d42`) místo 1,2 kΩ a odpor 100 Ω z řádku 63 přesuň do puku.
3. Vodič z `VIN` dej na **dolní červenou lištu**. `GND` zůstává na dolní modré.
4. `3V3` zůstává na **horní** červené liště. Horní a dolní červenou lištu nikdy nespojuj, dole je 5 V a zničilo by to ESP32.
5. Když jsou lišty uprostřed přerušené, spoj propojkou obě poloviny dolní modré a stejně i obě poloviny dolní červené.
6. Plus z každého kabelu dej na dolní červenou, minus na dolní modrou lištu.
7. Spínače a LED zapoj podle tabulky:

| Puk | Kabel, číslo žil | Spínač (bílá) | LED (barevná) |
|---|---|---|---|
| A1 | 3, číslo 2 | h1 | c42 |
| A2 | 1, číslo 2 | h5 | c44 |
| A3 | 1, číslo 3 | h9 | c46 |
| A4 | 1, číslo 4 | h13 | c48 |
| A5 | 1, číslo 5 | h17 | c50 |
| B1 | 3, číslo 3 | h21 | c52 |
| B2 | 2, číslo 2 | h25 | c54 |
| B3 | 2, číslo 3 | h29 | c56 |
| B4 | 2, číslo 4 | h33 | c58 |
| B5 | 2, číslo 5 | h37 | c60 |

Když budou puky na zdi v jiném pořadí, nic se nepředělává. Stačí prohodit žíly na poli.

## Postup a zkouška

Dělej to po jednom kabelu a začni kabelem 3, má jen dva puky.

1. Připájej puky na kabel, k poli ho ještě nepřipojuj.
2. Multimetr dej na pípání a na volném konci kabelu změř:

| Mezi čím | Správně |
|---|---|
| plus a minus | nepípá |
| spínač a minus | pípá jen při stisku toho puku |
| spínač a plus | nepípá ani při stisku |
| LED a minus, LED a plus | nepípá |
| LED a spínač, i mezi různými puky | nepípá |

3. Když všechno sedí, zapoj kabel do pole, zkontroluj ho podle tabulky a teprve potom připoj USB.
4. Zmáčkni každý puk dvakrát: rozsvítí se a zhasne. V aplikaci se má měnit ten samý kus.
5. Odpoj USB a pokračuj dalším kabelem.
6. Nakonec v aplikaci spusť oslavu, aby svítilo všech deset puků. ESP32 se při ní nesmí restartovat.

| Co se děje | Co zkontrolovat |
|---|---|
| Něco se zahřívá nebo je cítit | hned odpoj USB a zopakuj měření |
| Nesvítí celý kabel | plus na dolní červené liště, `VIN`, přerušená lišta |
| Nesvítí od některého puku dál | spoj plus nebo minus v posledním puku, který svítí |
| Rozsvítí se jiný puk, než mačkáš | prohozené žíly, porovnej s tabulkou |
| ESP32 nenaběhne | odpoj kabely; když pak naběhne, připojuj je po jednom |
