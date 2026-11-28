# Stolní stojánek pro ESPD-35 – 15°

Jednodílná odkládací základna pro [krabičku ESPD-35 rev. 1.0, konstrukční revize B](../enclosure-rev1/README.md), rozměr **105 × 61 × 19 mm**. Zařízení stojí na šířku, displejem k uživateli, **nakloněné 15° dozadu od svislice** (75° vůči desce stolu). Hardware: **LaskaKit ESPD-3.5 v. 1.0, ESP32-WROOM-32E**.

![Pohled zepředu – nízké zarážky mimo výřez displeje](images/preview-front.png)

*CAD sestavy bez elektroniky a LCD: skrz prázdné okénko je vidět zadní stěna krabičky. Do výřezu displeje stojánek nezasahuje.*

![Zadní podpěry mimo větrací štěrbiny](images/preview-with-case.png)

![Samostatný stojánek](images/preview-stand.png)

## Konstrukce a přístup

| Vlastnost | Hodnota |
| --- | --- |
| Základna | **110 × 75 × 4 mm**, zaoblené rohy R6 |
| Celková výška stojánku | Přibližně **50,4 mm** |
| Výška usazené krabičky nad stolem | Přibližně 71,1 mm |
| Náklon | **15° od svislice**, dozadu |
| Šířka opěr | 12 mm, osy 34 mm vlevo a vpravo od středu |
| Šířka drážky pro 19mm krabičku | 20 mm, vůle 0,5 mm na každé straně |
| Přední zarážky | Přesahují jen **3,5 mm** přes spodní hranu rámečku |
| Gumové nožky | Volitelně 4× Ø10 mm; lůžka hluboká 0,7 mm |

Krabička se volně vloží shora. Nízké přední zarážky drží pouze spodní rámeček a nekryjí průhled displeje. Oba boky jsou otevřené, takže USB kabel není potřeba protahovat stojánkem. Výřezy microSD a POWER na horní hraně zůstávají přístupné. Zadní opěry jsou po stranách větracích štěrbin, nikoli přes ně. Není potřeba vrtat do krabičky ani přidávat šrouby.

Základna má dostatečný přesah před a za zařízením pro běžné odložení na stole. Skutečná stabilita s konkrétním kabelem a síla potřebná pro dotykové ovládání se ověří výtiskem; pomohou přilnavé gumové nožky. Do lůžek lze nalepit nožky Ø10 mm silnější než 0,7 mm, například 1–1,5 mm. Drážku lze podle potřeby zjemnit tenkou plstí, ale je nutné zachovat vůli pro volné vložení.

## Soubory

| Soubor | Účel |
| --- | --- |
| [STL](print/espd35-stand-15deg.stl) | Hotový samostatný stojánek, milimetry |
| [Geometrický 3MF](print/espd35-stand-15deg.3mf) | Stejná geometrie bez nastavení tiskárny |
| [PrusaSlicer projekt](slicer/ESPD35-Stand-AlzamentPLA-0.20-COREOne.3mf) | CORE One HF0,4 / Alzament Basic PLA / vrstva 0,2 mm |
| [Hotový G-code](slicer/ESPD35-Stand-AlzamentPLA-0.20-COREOne.gcode) | **Pouze pro CORE One s HF tryskou 0,4 mm** |
| [SolidCraft](cad/espd35-stand-15deg.sc) / [STEP](cad/espd35-stand-15deg.step) | Parametrický model / přesná CAD geometrie |
| [Zdrojový skript](cad/stand.json) / [exportní skript](cad/export.json) | Opakovatelné vytvoření a export přes lokální SolidCraft CLI |
| [Kontroly](validation/checks.json) / [SHA-256](SHA256SUMS) | Geometrické ověření a kontrolní součty |

Do tiskových souborů není přibalená krabička; obrázky ji zobrazují pouze jako referenci usazení.

## Tisk

Stojánek tiskni **rovnou spodní plochou základny na podložce**, oběma opěrami nahoru. Navrženo pro tisk v jednom kuse **bez podpor**. Trojúhelníkové odlehčení opěr se směrem nahoru uzavírá šikmo; malá lůžka gumových nožek mají krátký můstek ve spodní části základny.

Připravené slicování používá **PrusaSlicer 3.0.0-alpha12**, profil `Prusa CORE One & One+ 0.4 HF`, základ `0.20mm BALANCED @COREONE 0.4HF` a Alzament Basic PLA:

| Nastavení | Hodnota |
| --- | --- |
| Výška vrstvy / první vrstvy | **0,2 / 0,2 mm** |
| Perimetry | **4** |
| Horní / dolní plné vrstvy | 6 / 6 |
| Výplň | 20 % |
| Podpory / brim | Vypnuté / bez brimu |
| Tryska | 230 °C první vrstva, potom 225 °C |
| Podložka | 60 °C, profil satin |
| Odhad běžného režimu | **1 h 31 min 52 s** |
| Spotřeba včetně přípravných extruzí | **45,23 g / 14,93 m PLA** |

G-code byl exportován a jeho nastavení ověřeno; náhled drah v GUI nebyl zkontrolován. Před tiskem ověř vrstvy ve sliceru a správnou tiskárnu a trysku. Pro jiné zařízení projekt znovu naslicuj. Fyzický výtisk stojánku zatím neproběhl.

## Úpravy a ověření

Model vznikl v lokálním SolidCraftu přes CLI/MCP. Základna i opěry jsou řízené parametry, například `tilt`, `case_T`, `fit_gap`, `rail_X` a `base_W`. Při větších změnách náklonu zkontroluj trojúhelníkové odlehčení, polohu opěr i stabilitu; světlost otvoru odlehčení je zadaná ve světových souřadnicích. Kontrolní přepočet `tilt=16 deg`, `fit_gap=0.6 mm`, `base_W=112 mm` proběhl bez chyb a původní nastavení se obnovilo.

Ze složky `cad/`:

```powershell
& 'C:\Program Files\SolidCraft\solidcraft-cli.exe' run stand.json --save rebuilt.sc --quiet --param-check strict
& 'C:\Program Files\SolidCraft\solidcraft-cli.exe' run export.json --in rebuilt.sc --script-relative --quiet
```

Přesný objem CAD modelu je **50 820,3843 mm³** a odpovídá nezávislému výpočtu základny a profilů opěr. STL je uzavřená síť bez ne-manifoldních hran a degenerovaných trojúhelníků. Kontrola sestavy neukázala kolize s oběma díly krabičky revize B. Samostatné kontrolní objemy ověřily volný průhled displeje (včetně prostoru 30 mm před ním), prostor pro přímý výstup kabelu z USB a přístup shora k microSD a POWER.

Tyto kontroly ověřují navrženou geometrii a přístup k otvorům. Fyzické usazení a průchod konkrétní koncovky kabelu ještě potřebují ověřit výtiskem.
