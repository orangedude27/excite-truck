# OS font text rendering

# OS font text rendering

The game draws text through a small font stack (unit `src/auto/text_8004ED84.c`, used by [ScreenReport](../src/auto/text_8004ED84.c "[[ScreenReport]]"), [OSFatal](../src/auto/text_8004ED84.c "[[OSFatal]]") and the message screens).

## Encoding choice

[OSGetFontEncode](../src/auto/text_8004ED84.c "[[OSGetFontEncode]]") picks the character encoding once, at first use: it reads the boot ROM's TV format at `0x800000CC` and, only on an NTSC console whose VI region strap (`VI_VISEL`, bit 1) says so, selects the SJIS font; every other TV format falls back to ANSI. The result is cached in `fontEncode`, and the matching string walker is installed through the function pointer `FontParseString` (always [ParseStringS](../src/auto/text_8004ED84.c "[[ParseStringS]]") for these encodings).

[GetFontCode](../src/auto/text_8004ED84.c "[[GetFontCode]]") then maps a character code in the chosen encoding to a glyph index: ANSI codes are just `code - 0x20`; SJIS uses lookup tables in the unit's data with trail-byte validation.

## Glyph layout

Fonts are described by an `OSFontHeader` struct (the SDK's header layout): cell size, sheet count/format, and offsets to a sheet image and a per-glyph width table. The sheet images hold glyphs packed as 8x8 tiles of 2-bit codes; the header's 4-byte palette at offset `0x2C` maps each code to the texel value actually written.

## Drawing a character

[OSGetFontTexel](../src/auto/text_8004ED84.c "[[OSGetFontTexel]]") is the renderer: it calls `FontParseString` to advance past one character and get its glyph code and font, locates the glyph on its sheet, and for each texel in the cell computes the packed source byte and the destination nibble in a 4-bit-per-texel image, OR-ing in `palette[code]` masked to the right nibble. The glyph's advance width comes from the font's width table. Callers pass a destination image and x offset (`OSFatal` renders into a 24x24 cell, `ScreenReport` into a 6-column strip).

*Based on the matched C in `src/auto/text_8004ED84.c`; the SJIS table semantics in [GetFontCode](../src/auto/text_8004ED84.c "[[GetFontCode]]") are inferred from the code's bounds checks.*
