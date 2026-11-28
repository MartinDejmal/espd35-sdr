# Krabička pro ESPD-35 rev. 1.0 – konstrukční revize B

Dvoudílná krabička pro **LaskaKit ESPD-3.5 revize 1.0 s ESP32-WROOM-32E**. Přední rámeček a zadní víčko mají dohromady **105 × 61 × 19 mm**. Návrh vznikl v lokálním SolidCraftu přes CLI/MCP.

![Vnitřní strany obou dílů](images/preview-inside.png)

![Sestava revize B bez elektroniky](images/preview-assembled.png)

*Náhledy CAD konstrukční revize B, bez elektroniky. První verze A již byla vytištěna; revize B opravuje připomínky z tohoto výtisku. Reálná fotografie bude doplněna.*

<!-- Po ověření výtisku přidej fotografii do images/enclosure-photo.jpg a nahraď tuto poznámku Markdown obrázkem. -->

## Změny po prvním výtisku (A → B)

Označení **B je revize krabičky**, nikoli revize desky: hardware zůstává **ESPD-35 v. 1.0**. Aktuální CAD, STL, oba 3MF a G-code v této složce již odpovídají revizi B. Původní verze A zůstává v historii Gitu.

| Připomínka z výtisku | Úprava v revizi B |
| --- | --- |
| Poloviny nedosedaly, PCB má přibližně 1,5 mm | Čtyři přítlačné sloupky **zadního víčka zkráceny o 0,2 mm**; přední podpěry i výška desky zůstaly zachované |
| USB strana sedí | USB a RESET výřezy, jejich výška a osy šroubů u USB zůstaly beze změny |
| microSD výřez | Posun **1 mm směrem k hraně USB** |
| POWER výřez | Posun **5 mm směrem k hraně USB**, blíž k microSD |
| Sloupky protilehlé USB | Dvojice podpěr v obou dílech i odpovídající průchozí/pilotní otvory a zahloubení posunuty **5 mm směrem k USB** |
| Zachovat symetrii čelního panelu | Obrys **105 × 61 × 19 mm**, přední okénko a jeho poloha beze změny |

Souřadnice modelu: hrana USB je na **−X**. Osy šroubů u USB jsou `X=−47 mm`, protější `X=+42 mm` (dříve `+47 mm`); v obou případech `Y=±25 mm`. Rozteč je nyní **89 × 50 mm**, vnější šířka se nezmenšuje. Střed microSD je `X=−36,6131 mm`, POWER `X=+18,2164 mm`.

Zkrácení zadních sloupků posunulo jejich dosedací plochu ze `Z=8,27` na `8,47 mm`. Přední podpěry končí ve `Z=6,70 mm`, takže mezera pro PCB je **1,77 mm**. Pro naměřené PCB kolem 1,5 mm to přidává montážní vůli; šrouby dotahuj lehce. Parametr `board_T=1.57 mm` zůstává původním konstrukčním podkladem, dodatečnou vůli řídí samostatný `post_relief=0.2 mm`, aby se neposunuly konektory ani displej.

První výtisk A ověřil dobře sedící USB stranu, ale odhalil výše uvedené odchylky. **Revize B zatím nebyla znovu vytištěna.**

## Kompatibilita a konstrukce

| Vlastnost | Hodnota |
| --- | --- |
| Určená deska | LaskaKit ESPD-3.5 **rev. 1.0**, **ESP32-WROOM-32E** |
| Výchozí referenční PCB | 99 × 55 × 1,57 mm; skutečná tloušťka přibližně 1,5 mm |
| Upevnění PCB po korekci z výtisku | 4 otvory, rozteč os sloupků 89 × 50 mm |
| Vnější rozměry sestavy | 105 × 61 × 19 mm |
| Stěny a čela | 2,4 mm, vnější rohy R4 |
| Průhled displeje | Přibližně 75 × 51,11 mm |
| Spojení dílů | **4× M2 × 14 mm**, válcová hlava, např. ISO 4762 |
| Vedení víčka | Čtyři jazýčky, vůle 0,25 mm na každou stranu |

Jsou připravené otvory pro USB, microSD, RESET a vypínač a větrací štěrbiny v zadním víčku. Tlačítka se ovládají přes otvory; samostatné tištěné hmatníky nejsou součástí návrhu. Baterie ani její držák nejsou řešeny.

Návrh vychází ze [staršího mechanického STEP výrobce](https://github.com/LaskaKit/ESPD-35/blob/main/3D/old/ESPDisplay-IPS-Capacitive.step) z [LaskaKit/ESPD-35](https://github.com/LaskaKit/ESPD-35). Novější desky s ESP32-S3 ani jiné revize nejsou mechanicky ověřené.

## Soubory ke stažení

| Soubor | Použití |
| --- | --- |
| [Tiskový projekt PrusaSlicer 3.0](slicer/ESPD35-AlzamentPLA-0.20-COREOne.3mf) | Oba díly, nastavení CORE One HF0,4 / Alzament Basic PLA / 0,2 mm |
| [Hotový textový G-code](slicer/ESPD35-AlzamentPLA-0.20-COREOne.gcode) | **Pouze pro Prusa CORE One s HF tryskou 0,4 mm** |
| [Geometrický 3MF](print/espd35-rev1-print.3mf) | Oba díly v tiskové orientaci, bez profilu tiskárny |
| [Přední rámeček STL](print/predni-ramecek.stl) / [zadní víčko STL](print/zadni-vicko.stl) | Jednotlivé díly v milimetrech, vnější plochou dolů |
| [SolidCraft sestava](cad/espd35-rev1.sc) / [STEP](cad/espd35-rev1.step) | Upravitelný parametrický model / přesná výměnná geometrie |
| [SolidCraft tiskové rozložení](cad/espd35-rev1-print.sc) | Oba díly rozložené pro tisk |
| [Zdrojový skript](cad/espd35-rev1.json) / [exportní skript](cad/export-print.json) | Opakovatelné vytvoření a export přes SolidCraft CLI |
| [Kontrolní součty](SHA256SUMS) | SHA-256 distribuovaných souborů |

Geometrický 3MF a PrusaSlicer projekt jsou různé soubory. Hotový G-code je textový `.gcode`, nikoli binární `.bgcode`.

## Nastavení tisku

Naslicováno v **PrusaSlicer 3.0.0-alpha12**, profil `Prusa CORE One & One+ 0.4 HF`, tiskový základ `0.20mm BALANCED @COREONE 0.4HF`, materiál `Alzament Basic PLA@COREONE HF0.4@COREONE 0.4`.

| Nastavení | Hodnota |
| --- | --- |
| Výška vrstvy / první vrstvy | 0,2 / 0,2 mm |
| Perimetry | 4 |
| Horní / dolní plné vrstvy | 6 / 6 |
| Výplň | 20 % |
| Podpory | Vypnuté |
| Brim | Bez brimu |
| Tryska | 230 °C první vrstva, potom 225 °C |
| Podložka | 60 °C, profil satin |
| Odhad normálního režimu | **1 h 3 min 35 s** |
| Spotřeba včetně přípravných extruzí | **39,54 g / 13,05 m PLA** |

Teploty jsou převzaté z instalovaného profilu Alzament pro tuto HF trysku. Oba díly leží rovnou vnější stranou na podložce a sloupky nahoru; rozložení zabírá přibližně 105 × 132 mm. Případně uprav kompenzaci sloní nohy podle své tiskárny.

G-code byl po změnách revize B znovu exportován a jeho uložené parametry ověřeny. Vizuální kontrola drah v GUI pro revizi B neproběhla. Před tiskem zkontroluj náhled vrstev, okolí otvorů a použitou tiskárnu/trysku. První verze A byla vytištěna; fyzické usazení opravené revize B zatím nebylo ověřeno. Pro jinou tiskárnu nebo trysku projekt znovu naslicuj se správným profilem.

Opakované slicování z kořene repozitáře, například v PowerShellu:

```powershell
& 'C:\bin\PrusaSlicer-3.0.0\PrusaSlicer.exe' `
  'hardware/enclosure-rev1/slicer/ESPD35-AlzamentPLA-0.20-COREOne.3mf' `
  --export-gcode --output 'ESPD35-AlzamentPLA-0.20-COREOne.gcode'
```

## Sestavení

Připrav **4 šrouby M2 × 14 mm s válcovou hlavou**. Zadní díl má průchozí otvory Ø2,4 mm a zahloubení Ø4,4 × 2,2 mm. Přední díl má slepé předvrtání Ø1,7 mm, hloubka 4,2 mm. Závit se vytvoří do plastu; matice ani tepelné vložky se nepoužívají. Závit M2 lze předem opatrně vyříznout závitníkem.

1. Očisti výtisky a vyzkoušej dosednutí jazýčků a průchodnost otvorů.
2. Polož přední rámeček vnější plochou dolů na měkký čistý podklad.
3. Vlož odpojenou desku displejem k okénku a montážními otvory na čtyři podpěry. Orientaci ověř podle USB a microSD.
4. Přilož zadní víčko, srovnej jazýčky a šrouby dotahuj střídavě a lehce.

Sloupky drží PCB; sklo displeje se nesmí sevřít mezi čela krabičky. Mezi referenčním sklem a vnitřní plochou rámečku je přibližně 0,47 mm. Případná velmi tenká měkká pěna na okraji nesmí tlačit na aktivní plochu.

## Úpravy v SolidCraftu

Nativní model obsahuje rozměrové parametry, vůle a otvory. Korekce řídí `post_relief=0.2 mm`, `far_post_shift=5 mm`, `sd_usb_shift=1 mm` a `power_usb_shift=5 mm`. Po změnách znovu ověř kolize a délku šroubů; M2 × 14 mm platí pro výchozí hloubku 19 mm. Ze složky `cad/` lze geometrii znovu vytvořit a exportovat:

```powershell
& 'C:\Program Files\SolidCraft\solidcraft-cli.exe' run espd35-rev1.json --save rebuilt.sc --quiet --param-check strict
& 'C:\Program Files\SolidCraft\solidcraft-cli.exe' run export-print.json --in rebuilt.sc --script-relative --save rebuilt-print.sc --quiet
```

Exportní skript začíná sestavenou krabičkou a poté zadní díl otočí a odsune do tiskové polohy. Jako vstup použij sestavu, nikoli již rozložený soubor `*-print.sc`.

## Geometrické ověření

[Report](validation/geometry.json) obsahuje aktuální kontrolu revize B. Obě tělesa jsou uzavřená a nemají vzájemné kolize; STL nemají ne-manifoldní hrany ani degenerované trojúhelníky. Topologie potvrdila čtyři souosé páry šroubových otvorů na `X=−47/+42 mm`, `Y=±25 mm` a zkrácení zadních sloupků o 0,2 mm. Vnější rozměry a parametry USB/RESET otvorů zůstaly zachované. Čisté přehrání zdrojového skriptu prošlo s přísnou kontrolou parametrů bez chyb. Zkušební změny všech čtyř korekčních parametrů proběhly bez chyb a původní hodnoty byly obnoveny.

Původní starší STEP výrobce sloužil jako výchozí podklad revize A. Jeho rozteč a polohy některých prvků neodpovídají připomínkám ze skutečného výtisku, proto se na revizi B **nepřenáší původní tvrzení o nulových kolizích s kompletním referenčním PCB**. Aktuální korekce vycházejí z fyzického ověření uživatelem; revize B ještě potřebuje kontrolní výtisk.
