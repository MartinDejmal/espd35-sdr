#!/usr/bin/env python3
"""Rasterize the OFL Inter source into small 4-bit antialiased flash fonts.

Requires Pillow only when regenerating assets; the firmware needs no TTF parser.
Source font copyright and license: assets/fonts/OFL.txt.
"""
from pathlib import Path
import math
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
SCALE = 4
SIZES = ((10, 550), (11, 500), (13, 550), (21, 600))


def main():
    sections = ['''/* Generated ESPD Sans raster assets from Inter (SIL OFL 1.1).
 * Copyright 2020 The Inter Project Authors. See assets/fonts/OFL.txt.
 * Regenerate with tools/generate_ui_fonts.py; 4-bit coverage, not RGB pixels.
 */
#pragma once
#include <stdint.h>
typedef struct {
    uint32_t offset;
    uint8_t width, height, advance;
    int8_t x_offset, y_offset;
} ui_glyph_t;
typedef struct {
    const uint8_t *pixels;
    const ui_glyph_t *glyphs;
    uint8_t ascent, height;
} ui_font_t;
''']
    descriptors = []
    for index, (size, weight) in enumerate(SIZES):
        font = ImageFont.truetype(str(ROOT / 'assets/fonts/Inter.ttf'), size * SCALE)
        font.set_variation_by_axes([14, weight])
        pixels = bytearray()
        glyphs = []
        ascent, descent = font.getmetrics()
        for code in range(32, 127):
            ch = chr(code)
            bounds = font.getbbox(ch, anchor='ls')
            x0, y0 = (math.floor(bounds[i] / SCALE) for i in (0, 1))
            x1, y1 = (math.ceil(bounds[i] / SCALE) for i in (2, 3))
            width, height = x1-x0, y1-y0
            advance = round(font.getlength(ch) / SCALE)
            offset = len(pixels)
            if width and height:
                image = Image.new('L', (width*SCALE, height*SCALE))
                ImageDraw.Draw(image).text((-x0*SCALE, -y0*SCALE), ch, font=font, fill=255, anchor='ls')
                image = image.resize((width, height), Image.Resampling.LANCZOS)
                coverage = [(a*15+127)//255 for a in image.tobytes()]
                for j in range(0, len(coverage), 2):
                    pixels.append((coverage[j]<<4) | (coverage[j+1] if j+1<len(coverage) else 0))
            glyphs.append((offset, width, height, advance, x0, y0))
        sections.append(f'static const uint8_t ui_pixels_{index}[] = {{\n')
        sections.extend('    '+','.join(f'0x{v:02x}' for v in pixels[j:j+24])+',\n'
                        for j in range(0, len(pixels), 24))
        sections.append('};\n')
        sections.append(f'static const ui_glyph_t ui_glyphs_{index}[] = {{\n')
        sections.extend('    {'+','.join(map(str, glyph))+'},\n' for glyph in glyphs)
        sections.append('};\n')
        descriptors.append(f'    {{ui_pixels_{index},ui_glyphs_{index},{math.ceil(ascent/SCALE)},{math.ceil((ascent+descent)/SCALE)}}},\n')
        print(f'{size}px: {len(pixels)} bytes, 95 glyphs')
    sections.append('static const ui_font_t ui_fonts[] = {\n'+''.join(descriptors)+'};\n')
    (ROOT / 'main/espd_ui_fonts.h').write_text(''.join(sections), encoding='utf-8')


if __name__ == '__main__':
    main()
