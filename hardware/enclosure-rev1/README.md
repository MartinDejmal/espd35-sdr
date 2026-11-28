# Krabička pro ESPD-35 rev. 1.0

Dvoudílná krabička pro **LaskaKit ESPD-3.5 revize 1.0 s ESP32-WROOM-32E**. Přední rámeček a zadní víčko mají dohromady **105 × 61 × 19 mm**. Návrh vznikl v lokálním SolidCraftu přes CLI/MCP.

![Vnitřní strany obou dílů](images/preview-inside.png)

![Sestava s referenční deskou výrobce](images/preview-assembled.png)

*Náhledy CAD. Referenční elektronika slouží pouze ke kontrole usazení a není součástí tiskových modelů. Reálná fotografie bude doplněna po vytištění.*

<!-- Po ověření výtisku přidej fotografii do images/enclosure-photo.jpg a nahraď tuto poznámku Markdown obrázkem. -->

## Kompatibilita a konstrukce

| Vlastnost | Hodnota |
| --- | --- |
| Určená deska | LaskaKit ESPD-3.5 **rev. 1.0**, **ESP32-WROOM-32E** |
| Referenční PCB | 99 × 55 × 1,57 mm |
| Upevnění PCB | 4 otvory Ø2,5 mm, rozteč 94 × 50 mm |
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
| Odhad normálního režimu | **1 h 3 min 32 s** |
| Spotřeba včetně přípravných extruzí | **39,56 g / 13,05 m PLA** |

Teploty jsou převzaté z instalovaného profilu Alzament pro tuto HF trysku. Oba díly leží rovnou vnější stranou na podložce a sloupky nahoru; rozložení zabírá přibližně 105 × 132 mm. Případně uprav kompenzaci sloní nohy podle své tiskárny.

G-code byl úspěšně exportován a jeho uložené parametry ověřeny. Závěrečná vizuální kontrola náhledu v GUI nebyla dokončena po přerušení ovládání uživatelem. Před tiskem zkontroluj náhled vrstev, okolí otvorů a použitou tiskárnu/trysku. Fyzický výtisk ani skutečné usazení desky zatím nebyly ověřeny. Pro jinou tiskárnu nebo trysku projekt znovu naslicuj se správným profilem.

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

Nativní model obsahuje rozměrové parametry, vůle a otvory. Po změnách znovu ověř kolize a délku šroubů; M2 × 14 mm platí pro výchozí hloubku 19 mm. Ze složky `cad/` lze geometrii znovu vytvořit a exportovat:

```powershell
& 'C:\Program Files\SolidCraft\solidcraft-cli.exe' run espd35-rev1.json --save rebuilt.sc --quiet --param-check strict
& 'C:\Program Files\SolidCraft\solidcraft-cli.exe' run export-print.json --in rebuilt.sc --script-relative --save rebuilt-print.sc --quiet
```

Exportní skript začíná sestavenou krabičkou a poté zadní díl otočí a odsune do tiskové polohy. Jako vstup použij sestavu, nikoli již rozložený soubor `*-print.sc`.

## Geometrické ověření

[Report](validation/geometry.json) obsahuje kontrolu proti osazenému STEP výrobce a kontrolu sítí. Obě tělesa jsou uzavřená, STL nemají ne-manifoldní hrany ani degenerované trojúhelníky. Nebyly zjištěny kolize krabičky s referenční elektronikou ani mezi díly. Otvory šroubů jsou souosé s otvory PCB. Čisté přehrání modelovacího skriptu a změna parametrů `wall=2.6 mm`, `case_depth=20 mm` proběhly bez chyb; původní hodnoty byly obnoveny.

Tyto kontroly ověřují CAD geometrii. Nenahrazují zkušební výtisk a kontrolu skutečné revize desky.
