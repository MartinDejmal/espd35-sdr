# ESPD35 SDR

Samostatný spektrální analyzátor pásma 2,4 GHz pro **LaskaKit ESPD‑3.5 rev. 1.0 s modulem ESP32‑WROOM‑32E**. Spektrum, waterfall a dotykové ovládání běží přímo na desce; k běžnému provozu není potřeba počítač ani externí přijímač.

Rádiová část vychází z [ESPARGOS ESP-SDR](https://github.com/ESPARGOS/esp-sdr), který zpřístupňuje krátké záznamy surových I/Q vzorků i na původním ESP32. Displej obsluhuje [LovyanGFX](https://github.com/lovyan03/LovyanGFX).

![Spektrum a waterfall, 480 × 320](docs/images/spectrum.png)

*Digitální snímek vytvořený běžícím firmwarem. Na fyzické desce bylo potvrzeno zobrazení celé plochy, správné barvy a funkce tlačítka PAUSE.*

## Určený hardware

| Součást | Ověřená konfigurace |
| --- | --- |
| Deska | **LaskaKit ESPD‑3.5, revize 1.0** |
| Modul | **ESP32‑WROOM‑32E**, původní ESP32 |
| Zjištěný čip | ESP32‑D0WD‑V3, rev. v3.0, krystal 40 MHz |
| Flash na testované desce | 16 MB |
| LCD | 3,5″ ILI9488 IPS, 480 × 320 v režimu na šířku |
| Dotyk | Kapacitní řadič rodiny FT62xx/FT54xx, I2C `0x38` |
| USB převodník | CH9102; datový kabel USB-C |
| Ověřený systém pro nahrávání | Windows, COM4; číslo portu je individuální |

**Novější ESPD‑3.5 s ESP32‑S3 není touto konfigurací podporován.** Ani obraz pro ESP32‑C5/ESPsoup nelze zaměnit za tento firmware. Stejný obchodní název nezaručuje stejné zapojení. Jiné revize původního ESPD‑3.5 nebyly ověřeny; před portováním porovnej jejich schéma.

Referenční hardware: [LaskaKit/ESPD-35](https://github.com/LaskaKit/ESPD-35), zejména [schéma rev. 1.0](https://github.com/LaskaKit/ESPD-35/blob/main/HW/old/ESPDisplay-IPS-Capacitive_V1_0.pdf).

### Použité GPIO

| Signál | GPIO / nastavení |
| --- | --- |
| LCD SPI MOSI / MISO / SCLK | 13 / 12 / 14 |
| LCD CS / D/C | 15 / 32 |
| Podsvit | 33, aktivní v log. 1 |
| LCD RESET | Společný s EN/resetem desky, bez samostatného GPIO |
| Dotyk SDA / SCL | 21 / 22, 100 kHz, adresa `0x38` |
| UART TX / RX ESP32 | 1 / 3, 2 000 000 baud, 8N1 |
| ROM bootloader | GPIO0 při resetu v log. 0 |

Příjem využívá vestavěnou anténu ESP32. Slot microSD, měření baterie a nabíjení nejsou součástí ovládání analyzátoru. Výdrž na baterii nebyla ověřena.

## Funkce a omezení

- Panorama **2400–2484 MHz**, složené ze tří postupných naladění.
- Detail o šířce **40 MHz** nebo **16 MHz** kolem vybraného středu.
- Lokální 512bodová FFT s Hannovým oknem a průměrováním čtyř záznamů na naladění.
- Tyrkysová aktuální křivka, oranžová uchovávaná maxima a barevný waterfall.
- Vyhlazené písmo odvozené z Inter, přehledné stavové značky a zaoblená tlačítka.
- Referenční osy Wi‑Fi, Zigbee/Thread a BLE, které se přepočítávají i při přiblížení.
- Dotyková volba detailu, pauza, přepínání zesílení a mazání historie.
- Aktualizace běžícího firmwaru přes USB-UART do neaktivního OTA oddílu.
- Diagnostika a původní příkazy ESP-SDR přes sériový port.

Jde o experimentální přijímač krátkých I/Q záznamů s **mezerami mezi nimi**. Krátký paket nebo impuls může minout. Části panoramatu se měří postupně, nikoli současně v celém pásmu.

Úroveň je relativní **dBFS**, bez kalibrace na dBm. Hodnoty `G 40` a `G 60` jsou indexy tabulky zesílení PHY, nikoli dB; firmware je případně omezí na maximum čipu. Změna zesílení nebo AGC mění i šumové pozadí. Viditelné mohou být švy panoramatu, DC potlačení a artefakty přijímače.

Tento hardware nepokrývá **5 GHz**, 433/868 MHz ani běžné FM rozhlasové pásmo. Firmware neobsahuje dekodéry ESPsoup. Rozšířené ladění v upstream diagnostice nezaručuje skutečný příjem na libovolném požadovaném kmitočtu.

Obnovovací frekvence závisí na zpracování a zobrazení; není garantovaná. Jeden řádek waterfallu odpovídá jednomu průchodu, nikoli pevnému časovému intervalu. Inicializace používá Wi-Fi/PHY knihovny Espressif; jejich RF kalibrace nejsou zárukou úplné RF tichosti.

## Ovládání displeje

| Prvek | Funkce |
| --- | --- |
| `Pause` / `Run` | Zastavit / obnovit měření a historii |
| `All band` / `40 MHz` / `16 MHz` | Přepínat panorama a detail |
| Klepnutí do grafu nebo waterfallu | Otevřít 16MHz detail kolem místa klepnutí |
| `Gain 40` / `Gain 60` / `Auto gain` | Přepínat ruční index zesílení a automatiku |
| `Max hold` / `Max off` | Zapnout / vypnout uchovávání maxim |
| `Clear` | Vymazat historii a maxima |

Nejnovější řádek waterfallu je nahoře. `PEAK` je nejsilnější bod aktuální křivky; nejde automaticky o konkrétní Wi-Fi kanál. Nastavení ani historie se neukládají přes restart.

### Referenční kanály na ose X

Pod frekvenční stupnicí jsou tři nezávislé řádky. Značky jsou přesně na **středech kanálů**, nikoli na okrajích jejich obsazeného pásma. Nejde o automatické rozpoznání zachyceného protokolu.

| Řádek | Značky a střední frekvence |
| --- | --- |
| Modrý `Wi-Fi` | Kanály 1–13: `2407 + 5 × kanál` MHz; zvýrazněné jsou 1, 6 a 11. `14J` je speciální kanál 14, 2484 MHz, spojovaný s Japonskem |
| Zelený `ZB` | Zigbee / Thread / IEEE 802.15.4: kanály 11–26, `2405 + 5 × (kanál − 11)` MHz |
| Fialový `BLE` | Hlavní advertising kanály 37 / 38 / 39 na 2402 / 2426 / 2480 MHz |

Při přiblížení se zobrazí pouze středy uvnitř aktuálního výřezu. Pro Wi‑Fi, Bluetooth a IEEE 802.15.4 se používají rozdílná čísla kanálů, proto mají samostatné řádky. Popisek kanálu 14 není doporučením jeho použití k vysílání.

Podklady: [tabulka Wi‑Fi kanálů Cisco](https://www.cisco.com/en/US/docs/wireless/access_point/350/configuration/guide/ap350axb_ps458_TSD_Products_Configuration_Guide_Chapter.html), [Bluetooth Core, Link Layer](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-60/out/en/low-energy-controller/link-layer-specification.html) a [NXP UM11801, IEEE 802.15.4](https://www.nxp.com/docs/en/user-manual/UM11801.pdf).

Písmo má 16 úrovní vyhlazení a vykresluje se po řádcích bez velkého framebufferu. Zdroj písma, licence a postup regenerace jsou v [assets/fonts](assets/fonts/README.md); běžné sestavení používá hotová rastrová data a nepotřebuje fontový server ani TTF parser.

<details>
<summary>Náhled os v detailu 40 a 16 MHz</summary>

![Detail 40 MHz s přepočítanými kanály](docs/images/detail40.png)

![Detail 16 MHz kolem BLE advertising kanálu 38](docs/images/detail16.png)

</details>

## Krabička pro 3D tisk

Pro **ESPD-3.5 rev. 1.0 s ESP32-WROOM-32E** je připravená dvoudílná krabička **konstrukční revize B, 105 × 61 × 19 mm** s otvory pro USB, microSD a tlačítka. Spojení: **4× M2 × 14 mm**. [Kompletní návod, modely a sestavení](hardware/enclosure-rev1/README.md).

![Krabička – CAD náhled obou dílů](hardware/enclosure-rev1/images/preview-inside.png)

- [PrusaSlicer 3MF](hardware/enclosure-rev1/slicer/ESPD35-AlzamentPLA-0.20-COREOne.3mf): **CORE One, HF tryska 0,4 mm, Alzament Basic PLA, vrstva 0,2 mm**, 4 perimetry, 20 % výplň, bez podpor.
- [Hotový G-code](hardware/enclosure-rev1/slicer/ESPD35-AlzamentPLA-0.20-COREOne.gcode): pouze pro tuto konfiguraci tiskárny; odhad **1 h 4 min / 39,5 g PLA**.
- [Geometrický 3MF](hardware/enclosure-rev1/print/espd35-rev1-print.3mf), [STL](hardware/enclosure-rev1/print/), [STEP a parametrický SolidCraft](hardware/enclosure-rev1/cad/).

**První verze A byla vytištěna.** Revize B podle připomínek z výtisku zkracuje zadní sloupky o 0,2 mm, posouvá microSD o 1 mm, POWER a protější sloupky o 5 mm směrem k USB; vnější rozměry, přední okénko a USB strana zůstávají zachované. **Revize B ještě potřebuje ověření výtiskem**; reálná fotografie bude doplněna. Slicování proběhlo v PrusaSliceru **3.0.0-alpha12**; podrobnosti a stav kontroly jsou v návodu.

### Stolní základny s náklonem 15°

Nová [kompaktní základna s drážkou](hardware/block-stand-15deg/README.md) má podobu jednoduchého kvádru **112 × 62 × 26 mm**, šikmé čelo s centrálním prolisem a souvislou drážku pro celé zařízení. Krabičku drží **15° dozadu od svislice**, bez zakrytí displeje, konektorů nebo zadního větrání. K dispozici jsou CAD, STL/3MF i slicování pro CORE One HF0,4 a Alzament PLA 0,2 mm (**1 h 42 min / 72,7 g**).

![Kompaktní základna s drážkou](hardware/block-stand-15deg/images/preview-block.png)

Původní [stojánek se dvěma opěrami](hardware/desktop-stand-15deg/README.md) zůstává jako alternativa. Obě varianty jsou geometricky ověřené s krabičkou revize B; fyzické ověření základen ještě neproběhlo.

## Hotový firmware a první instalace

Stabilní vydání: **[v1.0.0 – stáhnout firmware](https://github.com/MartinDejmal/espd35-sdr/releases/tag/v1.0.0)**. [Poznámky k vydání a instalaci](docs/releases/v1.0.0.md).

Připravené obrazy jsou ve složce [firmware](firmware/):

| Soubor | Účel |
| --- | --- |
| `espd35-spectrum-v1-full.bin` | První instalace, sloučený obraz pro adresu **0x0** |
| `espd35-spectrum-v1-app.bin` | Samotná aplikace pro aktualizaci běžícího ESPD35 SDR |
| `SHA256SUMS` | Kontrolní součty |
| `manifest.json` | Původ sestavení a revize zdrojů/závislostí |

Celý obraz přepíše první **2 MB flash včetně nastavení**. Testovaná deska má fyzicky 16 MB; tato verze využívá pouze první 2 MB. To je záměr, nikoli chyba detekce. Dosavadní firmware a data v této oblasti se nezachovají.

Nainstaluj Python a nástroje, ideálně do virtuálního prostředí:

```powershell
python -m pip install -r requirements.txt
python -m serial.tools.list_ports
```

Nahraď `COM4` svým portem; na Linuxu může jít například o `/dev/ttyUSB0`.

### ROM bootloader

Na ověřené revizi 1.0 nefungovalo automatické přepnutí do download režimu spolehlivě:

1. Propoj **IO0/GPIO0 s GND**. Na testované desce jsou k dispozici plošky.
2. Krátce stiskni **RESET** a IO0 ponech v log. 0 do navázání spojení.
3. Nahraj celý obraz:

```powershell
python -m esptool --chip esp32 --port COM4 --baud 460800 --before no-reset --after no-reset write-flash 0x0 firmware/espd35-spectrum-v1-full.bin
```

4. Po úspěšném zápisu odpoj IO0–GND a stiskni **RESET**. Tím se resetuje i LCD.

Při problémech s přenosem sniž baud na `115200`. Ostatní aplikace musí mít sériový port zavřený. USB kabel musí přenášet data.

## Další aktualizace bez plošek

Pokud už běží tento firmware a odpovídá přes UART:

```powershell
python tools/serial_update.py firmware/espd35-spectrum-v1-app.bin --port COM4
```

Skript pozastaví měření, přenese aplikaci po potvrzovaných blocích do **neaktivního OTA oddílu**, ověří CRC32 a platnost obrazu přes ESP-IDF a přepne bootovací oddíl. Nakonec přes RTS resetuje ESP32 i LCD. Během zápisu nepřerušuj napájení.

OTA zde označuje dvojici aplikačních oddílů; přenos probíhá přes **USB-UART, nikoli přes Wi-Fi**. Pokud aplikace nenaběhne nebo neodpovídá, použij ROM bootloader a celý obraz. Protokol sám neposkytuje automatický rollback ani kryptografické podpisy aktualizací.

### Rozložení flash

Viz [partitions-espd.csv](partitions-espd.csv).

| Oblast | Offset | Velikost |
| --- | --- | --- |
| Bootloader | `0x1000` | Dle sestavení |
| Tabulka oddílů | `0x8000` | 4KB oblast |
| NVS | `0x9000` | `0x4000` |
| OTA metadata | `0xD000` | `0x2000` |
| PHY init | `0xF000` | `0x1000` |
| Aplikace OTA 0 | `0x10000` | `0xE0000` = 896 KiB |
| Aplikace OTA 1 | `0xF0000` | `0xE0000` = 896 KiB |

## Sestavení ze zdrojů

Primární cesta je **ESP-IDF 5.5.4**. Ověřené místní sestavení použilo Xtensa GCC 14.2.0. DSP a LCD knihovny jsou připnuté jako Git submoduly.

```sh
git clone --recurse-submodules https://github.com/MartinDejmal/espd35-sdr.git
cd espd35-sdr
```

U existujícího klonu spusť `git submodule update --init --recursive`.

Nainstaluj ESP-IDF dle [oficiálního průvodce](https://docs.espressif.com/projects/esp-idf/en/v5.5.4/esp32/get-started/index.html) a otevři jeho aktivované prostředí, například **ESP-IDF PowerShell** ve Windows:

```sh
idf.py set-target esp32
idf.py build
```

Nastavení vychází z [sdkconfig.defaults](sdkconfig.defaults). CMake odmítne jiný cíl než původní `esp32`. Generovaný `sdkconfig` není verzovaný.

Výstupy: `build/espd35_sdr.bin`, `build/bootloader/bootloader.bin` a `build/partition_table/partition-table.bin`. Aplikační obraz lze nahrát přes `tools/serial_update.py`; první instalace potřebuje také bootloader, tabulku oddílů a inicializaci metadat.

Celý obraz zabalí pomocný nástroj:

```sh
python tools/package_espd.py --build-dir build --output-dir firmware-local
```

Používá `esptool`, vytvoří 2MB obraz s vyprázdněnou oblastí NVS/OTA metadat a přidá součty a manifest. `firmware-local/` není verzovaná složka.

## Diagnostika a ověření

UART: **2 000 000 baud, 8N1**, příkazy zakončené `\n`. Port smí ovládat právě jedna aplikace; pro běžný provoz připojený terminál nepotřebuješ.

| Příkaz | Význam |
| --- | --- |
| `INFO`, `CAPS`, `VERSION?` | Identita, schopnosti a verze ESP-SDR |
| `STATUS` | Průchody, chyby příjmu, stav dotyku, volná heap, uptime |
| `PAUSE`, `RUN` | Pozastavit / obnovit lokální měření |
| `VIEW režim střed_MHz` | Nastavit panorama (0), detail 40 MHz (1) nebo 16 MHz (2), např. `VIEW 2 2442`; střed 2408–2476 MHz |
| `LCDTEST`, `LCDGUI` | Barevný test 1–6 / návrat ke spektru |
| `SCREEN` | Hlavička a binární RGB888 obraz 480 × 320; nevypisovat do textového terminálu |
| `TOUCHRAW`, `LCDID` | Pomocná diagnostika; LCDID nemusí být na tomto panelu čitelné |

Upstream příkazy viz [docs/protocol.md](docs/protocol.md). Pro externí řízení rádia nejprve použij `PAUSE`, jinak GUI znovu přelaďuje pro své panorama. Nejde o úplně shodnou náhradu upstream přijímače s více klienty.

Kontrola všech kombinací FFT/rate/detektoru:

```sh
python tools/check_spectrum.py --port COM4 --milliseconds 500 --stats
```

Pro stálé podmínky nejprve GUI pozastav a po testu obnov pomocí `RUN`. Jednotlivé příkazy a lokální měření neprobíhají souběžně.

Na ověřené desce proběhlo **24 běhů, 2 617 snímků s platným CRC a 3 962 FFT**. [Report](validation/rf-test-espd35-rev1.json) ověřuje protokol, konzistenci dat a průběh výpočtu, nikoli kalibraci amplitudy, přesnost kmitočtu nebo zachycení všech krátkých signálů.

Při aktualizaci rozhraní byly navíc na běžící desce ověřeny polohy 13 referenčních značek v panoramatu a detailech, skrytí BLE středů mimo výřez, reprodukovatelnost rastrových fontů a CRC záznamu 4096 I/Q vzorků. [Výsledky kontroly UI](validation/ui-refresh.json).

## Řešení problémů

| Projev | Co ověřit |
| --- | --- |
| `Wrong boot mode (0x13)` | IO0 musí být při resetu v log. 0; rev1 může potřebovat ruční přepnutí |
| `No serial data received` | Port, datový kabel, napájení a download režim; po flasheru se zvýšeným baud může pomoci nový reset do ROM |
| Bílá plocha nebo jen levý proužek | Proveď skutečný RESET desky/LCD, ověř revizi a pinout. Pouhý restart aplikace nemusí obnovit stav LCD |
| Nesprávné barvy | Ověřená konfigurace používá `invert=false` a typované RGB888. Nekombinovat s RGB565 s jiným pořadím bajtů |
| Otočený dotyk | Ověřené mapování: `x = 479 - raw_y`, `y = raw_x`; jiný panel může potřebovat úpravu |
| `ERR update_size` | Aplikace musí vejít do 896KiB OTA oddílu |
| Obsazený port | Zavři ostatní terminály, flashery a monitory |
| Přeskakující spektrum | Snapshot přijímač má mezery; panorama navíc střídá tři naladění |

## Struktura projektu

- `main/espd_display.c` — GUI, panorama, lokální FFT a aktualizační protokol.
- `main/espd_lcd.cpp` — ILI9488/LovyanGFX, reset a barevný formát.
- `main/targets/esp32/receiver.c` — upravený RF backend původního ESP32.
- `main/common/` — společný RF/DSP a sériový kód převzatý z ESP-SDR.
- `components/` — připnuté submoduly ESP-DSP a LovyanGFX.
- `tools/serial_update.py` — aktualizace; `tools/package_espd.py` — balení obrazů.
- `firmware/`, `validation/` — binární obrazy a výsledek testu na desce.
- `hardware/enclosure-rev1/` — krabička, parametrické CAD zdroje, tiskové soubory a návod.
- `hardware/desktop-stand-15deg/` — původní stojánek se dvěma opěrami.
- `hardware/block-stand-15deg/` — kompaktní základna se souvislou drážkou, náklon 15° od svislice.

V repozitáři zůstávají i pomocné zdroje a dokumentace upstreamu pro jiné ESP32 čipy. **Neznamená to jejich podporu v této aplikaci**; výchozí sestavení a pinout jsou pouze pro výše uvedený hardware.

## Původ a licence

Základ tvoří [ESPARGOS/esp-sdr](https://github.com/ESPARGOS/esp-sdr), revize `3ab3b65bb62f2d9427ee33c2c3b627427e729294`. Tento projekt na něj přímo navazuje; nejde o oficiální firmware LaskaKit ani ESPARGOS.

Úpravy a převzatý ESP-SDR kód jsou pod **GPL-3.0-or-later**, viz [LICENSE](LICENSE). Při distribuci upravených obrazů zpřístupni také odpovídající zdroje podle této licence.

Licence závislostí zůstávají zachované: ESP-DSP (Apache-2.0), LovyanGFX (BSD), Inter a jeho rastrová data ESPD Sans ([SIL OFL 1.1](assets/fonts/OFL.txt)). Revize a odkazy jsou v [THIRD_PARTY.md](THIRD_PARTY.md). Poděkování patří ESPARGOS, Espressif, autorům LovyanGFX a Inter a LaskaKit za RF backend, SDK/DSP, grafickou knihovnu, písmo a dokumentaci hardwaru.
