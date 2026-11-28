# Kompaktní základna s drážkou – 15°

Alternativní stolní stojánek pro **LaskaKit ESPD-3.5 v. 1.0 s ESP32-WROOM-32E** v [krabičce konstrukční revize B](../enclosure-rev1/README.md), **105 × 61 × 19 mm**. Jednoduchý kvádr má šikmou přední stěnu, mělký zaoblený prolis uprostřed a souvislou drážku pro celé zařízení. Náklon krabičky zůstává **15° dozadu od svislice** (75° vůči stolu).

![Kompaktní základna](images/preview-block.png)

![Vložená krabička](images/preview-with-case.png)

*CAD náhled bez LCD a elektroniky: prázdným okénkem je vidět zadní stěna krabičky. Průhled displeje základna nezakrývá.*

## Rozměry a funkce

| Vlastnost | Hodnota |
| --- | --- |
| Vnější rozměry základny | **112 × 62 × 26 mm** |
| Přední stěna | Šikmá, 15° od svislice |
| Středový prolis | **64 × 11 mm**, hloubka 1,5 mm, rohy R2 |
| Drážka | Přes celou šířku krabičky: **106,2 mm** délka, **20,2 mm** světlá tloušťka |
| Vůle pro krabičku | 0,6 mm na každé straně |
| Zapuštění vpředu / vzadu | Přibližně **3,8 / 8,9 mm** od spodní hrany krabičky |
| Náklon zařízení | **15° dozadu od svislice** |
| Nožky | Volitelně 4× Ø10 mm, spodní lůžka hluboká 0,7 mm |

Zařízení se zasune do drážky shora. Nízká přední hrana končí pod výřezem displeje; USB konektor i výřezy microSD a POWER zůstávají nad základnou. Drážka je uvnitř podélně souvislá a drží celou spodní hranu krabičky, nikoli jen dvě oddělené opěry. Zadní větrání zůstává odkryté. Prolis je mělká zapuštěná plocha ve středu čela, například pro štítek.

Tato varianta má oproti [prvnímu stojánku s opěrami](../desktop-stand-15deg/README.md) kompaktní vnější tvar. Původní varianta zůstává dostupná samostatně. Návrh byl vytvořen lokálním SolidCraft CLI/MCP.

## Soubory

| Soubor | Účel |
| --- | --- |
| [STL](print/espd35-block-stand.stl) / [geometrický 3MF](print/espd35-block-stand.3mf) | Samotná základna v milimetrech |
| [SolidCraft](cad/espd35-block-stand.sc) / [STEP](cad/espd35-block-stand.step) | Parametrický model / přesná CAD geometrie |
| [Zdrojový skript](cad/block-stand.json) / [exportní skript](cad/export.json) | Opakovatelné vytvoření a export |
| [PrusaSlicer 3MF](slicer/ESPD35-Block-AlzamentPLA-0.20-COREOne.3mf) | CORE One HF0,4 / Alzament PLA / 0,2 mm |
| [Hotový G-code](slicer/ESPD35-Block-AlzamentPLA-0.20-COREOne.gcode) | **Pouze pro CORE One s HF tryskou 0,4 mm** |
| [Kontroly](validation/checks.json) / [SHA-256](SHA256SUMS) | Ověření a kontrolní součty |

Referenční krabička není součástí tiskových souborů základny.

## Tisk a použití

Tiskni rovnou spodní plochou na podložce, **drážkou nahoru**, v jednom kuse **bez podpor**. Kvádr je geometricky plný; vnitřek vytvoří běžná výplň sliceru, netiskni jej se 100% výplní bez vlastního důvodu.

Připraveno v **PrusaSliceru 3.0.0-alpha12**, profil `Prusa CORE One & One+ 0.4 HF`, `0.20mm BALANCED @COREONE 0.4HF`, Alzament Basic PLA:

| Nastavení | Hodnota |
| --- | --- |
| Vrstva / první vrstva | **0,2 / 0,2 mm** |
| Perimetry | **4** |
| Horní / dolní plné vrstvy | 6 / 6 |
| Výplň | 20 % |
| Podpory / brim | Vypnuté / bez brimu |
| Tryska | 230 °C první vrstva, potom 225 °C |
| Podložka | 60 °C, profil satin |
| Odhad tisku | **1 h 42 min 19 s** |
| Spotřeba | **72,65 g / 23,97 m PLA**, včetně přípravných extruzí |

Po vytištění očisti drážku a vyzkoušej volné vložení zařízení. Krabička se do drážky netlačí násilím. Volitelné samolepicí nožky Ø10 mm zvol silnější než 0,7 mm, například 1–1,5 mm. Jejich přilnavost pomůže při ovládání displeje. Základna ani usazení s konkrétním kabelem zatím nebyly fyzicky otestované.

## Ověření a úpravy

Kontrola sestavy s oběma díly krabičky revize B neukázala kolize. Samostatné kontrolní objemy potvrdily volný výřez displeje včetně 30mm prostoru před ním, prostor před USB a přístup k microSD a POWER. Přesný objem **155 815,7795 mm³** odpovídá nezávislému výpočtu. STL je uzavřená síť bez ne-manifoldních hran a degenerovaných trojúhelníků. G-code byl exportován a uložené parametry ověřeny; vizuální kontrola drah v GUI neproběhla.

Parametry zahrnují `tilt`, `case_W`, `case_T`, `fit_gap`, `lip_H` a rozměry prolisu. Zkušební přepočet `tilt=16 deg`, `fit_gap=0.7 mm`, `body_W=114 mm` prošel bez chyb a původní hodnoty se obnovily. Po větších změnách znovu ověř průhled displeje, vůle, konektory a stabilitu.

Ze složky `cad/`:

```powershell
& 'C:\Program Files\SolidCraft\solidcraft-cli.exe' run block-stand.json --save rebuilt.sc --quiet --param-check strict
& 'C:\Program Files\SolidCraft\solidcraft-cli.exe' run export.json --in rebuilt.sc --script-relative --quiet
```

Před tiskem ověř náhled vrstev a správnou tiskárnu/trysku. Pro jiný stroj projekt znovu naslicuj. **Geometrické kontroly nenahrazují zkušební výtisk.**
