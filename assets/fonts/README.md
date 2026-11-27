# Inter / ESPD Sans raster assets

`Inter.ttf` is the unmodified variable Inter font distributed by Google Fonts:
[source](https://github.com/google/fonts/tree/main/ofl/inter).
Copyright 2020 The Inter Project Authors. Licensed under SIL Open Font License
1.1; the complete license is in [OFL.txt](OFL.txt).

SHA-256 of the bundled source:
`29160a80ff49ddcab2c97711247e08b1fab27a484a329ce8b813d820dc559031`.

The firmware uses generated **ESPD Sans raster assets**, with 4-bit coverage
at 10, 11, 13 and 21 pixels. They retain the source font's OFL license.
The TTF itself is not embedded into firmware and is not needed on the device.

Regenerate from the repository root:

```sh
python -m pip install -r requirements-fonts.txt
python tools/generate_ui_fonts.py
```

The generated header is committed, so ordinary ESP-IDF builds do not require
Pillow or access to Google Fonts. Coverage is supersampled and blended onto
the actual scanline background, including rounded buttons and badges.
