# Původ a licence

| Zdroj | Připnutá revize / umístění | Licence |
| --- | --- | --- |
| [ESPARGOS/esp-sdr](https://github.com/ESPARGOS/esp-sdr) | `3ab3b65bb62f2d9427ee33c2c3b627427e729294`, základ odvozeného projektu | GPL-3.0-or-later, viz `LICENSE` |
| [espressif/esp-dsp](https://github.com/espressif/esp-dsp) | `a53a0756833c045311ea1d79a2badf495cdfde4c`, `components/esp-dsp` | Apache-2.0, viz licence submodulu |
| [lovyan03/LovyanGFX](https://github.com/lovyan03/LovyanGFX) | `dd228d15a03900ce658fd62e120dc7cc489915dd`, `components/LovyanGFX` | BSD, viz `components/LovyanGFX/license.txt` |
| [Inter / Google Fonts](https://github.com/google/fonts/tree/main/ofl/inter) | `assets/fonts/Inter.ttf`, SHA-256 `29160a80ff49ddcab2c97711247e08b1fab27a484a329ce8b813d820dc559031`; rastrová data ESPD Sans v `main/espd_ui_fonts.h` | SIL OFL 1.1, viz `assets/fonts/OFL.txt`; Copyright 2020 The Inter Project Authors |
| [LaskaKit/ESPD-35](https://github.com/LaskaKit/ESPD-35) | Referenční zapojení rev. 1.0; pouze odkaz, nikoli převzatý návrh DPS | Dle původního projektu |

Původní komentáře, autorské údaje a licence jsou zachovány. ESP-IDF není přibalen; jeho komponenty mají vlastní licence.

Změny tohoto projektu: samostatné LCD/dotykové GUI, skládání panoramatu, obsluha ESPD-3.5 rev1, aktualizace přes UART, balení obrazů a dokumentace. Dřívější historie ESP-SDR není importovaná jako Git historie tohoto nového repozitáře; výchozí revize je proto uvedena výslovně.

Krabička v `hardware/enclosure-rev1/` používá starší [mechanický STEP LaskaKit ESPD-35](https://github.com/LaskaKit/ESPD-35/blob/main/3D/old/ESPDisplay-IPS-Capacitive.step) jako rozměrový podklad a pro kontrolu kolizí. Původní STEP ani geometrie elektroniky nejsou přibalené; jsou pouze viditelné v CAD náhledu sestavy. Projekt pro PrusaSlicer a G-code obsahují vygenerovanou konfiguraci z instalovaných profilů Prusa Research a Alzament Basic PLA (PrusaSlicer 3.0.0-alpha12, repozitář profilů `prusa-research-fff`, verze `1.0.20`).
