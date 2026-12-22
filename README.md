# Oblékáček

Nástěnný „oblékací panel“ pro děti: 8 háčků na oblečení, nad každým podsvícené kulaté tlačítko. Dítě po obléknutí kusu zmáčkne tlačítko a to se rozsvítí; když svítí všech 8, spustí se světelná oslava. Řídí to ESP32, které zároveň servíruje webovou aplikaci pro ovládání a nastavení z mobilu.

- Zadání: [docs/zadani.md](docs/zadani.md)
- Plánování a rozhodnutí: GitHub Issues (mapa s labelem `wayfinder:map`)

## Stav

Jedno tlačítko přepíná jednu LED, panel je na domácí Wi-Fi jako `http://oblekacek.local/`. Další kroky jsou v GitHub Issues.

## Zapojení na nepájivém poli

![Zapojení tlačítka a LED na nepájivém poli](docs/zapojeni/tlacitko-a-led.png)

Potřebuješ: ESP32, nepájivé pole, jedno tlačítko, jednu LED, odpor 220 Ω a 4 vodiče. Odpor poznáš podle proužků: červená, červená, hnědá, nebo červená, červená, černá, černá (poslední proužek je tolerance).

Zapojuj s odpojeným USB kabelem. Pět děr vedle sebe v jednom řádku (a–e nebo f–j) je uvnitř pole spojených.

| Co | Kam |
|---|---|
| Tlačítko, přes střední drážku | e3, e5, f3, f5 |
| Odpor 220 Ω | a10 a a14 |
| LED, **delší** nožička | c14 |
| LED, **kratší** nožička | c15 |
| Vodič 1 | `D32` na ESP32 → a3 |
| Vodič 2 | `D23` na ESP32 → b10 |
| Vodič 3 | `GND` na ESP32 → j5 |
| Vodič 4 | e15 → h5 |

- Piny na ESP32 hledej podle potisku na desce, pořadí se může u různých desek lišit.
- ESP32 může ležet vedle pole a vodiče se zdířkou na konci nasuneš přímo na piny. Když je ESP32 zapíchnuté v poli, zapíchni vodič do volné díry ve stejném řádku jako pin a pro součástky použij druhé pole.
- Tlačítko nepotřebuje žádný odpor, stará se o něj firmware.

Všechny piny pro oba režimy jsou v [include/piny.h](include/piny.h).

## Nahrání do ESP32 z Windows

PlatformIO dělá totéž co Arduino IDE, jen jako rozšíření editoru VS Code. Desku ani knihovny nevybíráš ručně, všechno je v souboru `platformio.ini`.

### 1. Instalace (jen jednou)

1. Nainstaluj [Visual Studio Code](https://code.visualstudio.com/).
2. Ve VS Code klikni vlevo na ikonu čtyř kostiček (Extensions), vyhledej **PlatformIO IDE** a dej **Install**.
3. Počkej, až se instalace dokončí, a restartuj VS Code. Vlevo přibude ikona mravence (PlatformIO).

### 2. Otevření projektu

1. Pokud projekt na počítači ještě nemáš, nainstaluj [Git pro Windows](https://git-scm.com/download/win), restartuj VS Code, zmáčkni `Ctrl+Shift+P`, zvol **Git: Clone** a vlož `https://github.com/cajkavlada/obklekacek.git`. Ulož ho nejlépe do krátké cesty bez diakritiky.
2. Ve VS Code dej **File → Open Folder** a vyber složku, ve které je přímo soubor `platformio.ini`.
3. Na dotaz, jestli autorům složky věříš, odpověz **Yes**.

Novou verzi si později stáhneš ve VS Code přes `Ctrl+Shift+P` → **Git: Pull**, nebo v terminálu příkazem `git pull`.

Verzi, která ještě není sloučená do `main`, vyzkoušíš v terminálu (**Terminal → New Terminal**) takto:

```
git fetch
git checkout nazev-vetve
```

Zpátky se vrátíš přes `git checkout main` a `git pull`.

### 3. Ovladač USB

1. Připoj ESP32 USB kabelem. Musí být datový, některé kabely jen nabíjejí.
2. Otevři **Správce zařízení** (pravé tlačítko na Start) a rozbal **Porty (COM a LPT)**.
3. Když tam je `CP210x` nebo `CH340` s číslem, třeba `COM5`, ovladač už máš.
4. Když tam není, nainstaluj ovladač podle čipu u USB konektoru na desce:
   - **CP2102**: [CP210x od Silicon Labs](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers?tab=downloads)
   - **CH340**: [CH341SER od WCH](https://www.wch-ic.com/downloads/CH341SER_EXE.html)

### 4. Nahrání

Tlačítka jsou na liště úplně dole ve VS Code:

| Tlačítko | Co dělá | V Arduino IDE |
|---|---|---|
| ✓ | sestaví firmware | Ověřit |
| → | sestaví a nahraje do ESP32 | Nahrát |
| zástrčka | otevře sériovou linku | Sériový monitor |

1. Klikni na **→**. Poprvé se stahují nástroje pro ESP32, takže to trvá déle.
2. Když se vypisuje `Connecting....` a nahrávání nezačne, podrž na desce tlačítko **BOOT**, dokud se nerozběhne.
3. Po hlášce `SUCCESS` klikni na zástrčku a zmáčkni tlačítko na poli. LED se přepne a vypíše se `Puk A1: Splněno` nebo `Puk A1: Nesplněno`.

## Wi-Fi a stránka v prohlížeči

### Nastavení (jen jednou)

1. Ve VS Code ve složce `include` klikni pravým na `wifi_udaje.example.h` → **Copy**, pak pravým na složku `include` → **Paste**. Kopii přejmenuj na `wifi_udaje.h`.
2. V kopii přepiš název a heslo domácí Wi-Fi a ulož ji (`Ctrl+S`). Git tento soubor ignoruje, heslo se nikam neodešle.
3. Nahraj firmware přes USB (**→**). První nahrání s Wi-Fi musí být přes USB.
4. Otevři sériový monitor (zástrčka). Za chvíli se vypíše `Wi-Fi připojena: http://oblekacek.local/ nebo http://192.168.…`. Když nic nevidíš, zmáčkni na ESP32 tlačítko **EN** (restart).
5. Otevři `http://oblekacek.local/` v mobilu nebo PC na stejné Wi-Fi.

ESP32 umí jen Wi-Fi v pásmu **2,4 GHz**.

### Nahrávání přes Wi-Fi

ESP32 pak stačí napájet, k počítači už být připojené nemusí. Počítač musí být na stejné Wi-Fi.

1. Ve VS Code klikni vlevo na ikonu mravence → **Project Tasks → panel-wifi → General → Upload**.
2. Když se Windows zeptají na bránu firewall pro Python, povol přístup v soukromé síti. ESP32 si firmware stahuje z počítače, bez povolení nahrání selže.

Tlačítko **→** dole dál nahrává přes USB.

### API

| Volání | Co dělá |
|---|---|
| `GET /status` | stav puků v JSON |
| `POST /puk/{sada}/{i}/toggle` | přepne puk, zatím jen `/puk/a/1/toggle` |

### Když to nejde

- **Dole na liště není šipka →**: otevřená složka neobsahuje `platformio.ini`. Otevři správnou složku nebo větev, pak `Ctrl+Shift+P` → **Developer: Reload Window**.
- **Wi-Fi se nepřipojí**: zkontroluj název a heslo ve `wifi_udaje.h` (záleží na velikosti písmen) a jestli router vysílá 2,4 GHz.
- **`oblekacek.local` se neotevře**: zkus adresu s čísly ze sériového monitoru a zkontroluj, že zařízení je na stejné Wi-Fi, ne v síti pro hosty.
- **Port se nenašel**: zkus jiný kabel a zkontroluj krok 3.
- **Port je obsazený (Access is denied)**: zavři sériový monitor, i ten v Arduino IDE.
- **LED nesvítí, ale výpis se mění**: LED je nejspíš obráceně, prohoď její nožičky.
- **Výpis se nemění**: tlačítko nemá spojení s `D32` nebo `GND`, zkontroluj vodiče 1 a 3.

## Příkazová řádka

Ve VS Code otevřeš terminál s příkazem `pio` přes ikonu mravence → **Miscellaneous → PlatformIO Core CLI**.

| Příkaz | Co dělá |
|---|---|
| `pio run` | sestaví firmware |
| `pio run -t upload` | sestaví a nahraje přes USB |
| `pio run -e panel-wifi -t upload` | sestaví a nahraje přes Wi-Fi |
| `pio device monitor` | sériový monitor |
| `pio test -e testy` | testy logiky na počítači bez ESP32 (na Windows potřebují navíc překladač `gcc`) |

Testy i sestavení běží na GitHubu samy při každém pushi.
