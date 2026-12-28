# OS font text rendering

# OS font text rendering

The game draws text through a small font stack (unit `src/auto/text_8004ED84.c`, used by [ScreenReport](../src/auto/text_8004ED84.c "[[ScreenReport]]"), [OSFatal](../src/auto/text_8004ED84.c "[[OSFatal]]") and the message screens).

## Encoding choice

[OSGetFontEncode](../src/auto/text_8004ED84.c "[[OSGetFontEncode]]") picks the character encoding once, at first use: it reads the boot ROM's TV format at `0x800000CC` and, only on an NTSC console whose VI region strap (`VI_VISEL`, bit 1) says so, selects the SJIS font; every other TV format falls back to ANSI. The result is cached in `fontEncode`, and the matching string walker is installed through the function pointer `FontParseString` (always [ParseStringS](../src/auto/text_8004ED84.c "[[ParseStringS]]") for these encodings; `ParseStringW` is installed by `OSSetFontEncode` for the wider encodings).

[GetFontCode](../src/auto/text_8004ED84.c "[[GetFontCode]]") then maps a character code in the chosen encoding to a glyph index: ANSI codes are just `code - 0x20`; SJIS uses lookup tables in the unit's data with trail-byte validation.

## Loading a font

[OSInitFont](../src/auto/text_8004ED84.c "[[OSInitFont]]") takes one caller-owned blob of memory and turns it into the loaded font(s). The compressed fonts sit in the ROM at fixed offsets: ANSI at `blob+0x1D120`, SJIS at `blob+0xD3F00`; for the wider encodings 3-5 both are taken from `blob+0xF4020` and the SJIS font is placed at `ansiFont+0x20120` inside the same blob.

Each font is [ReadFont](../src/auto/text_8004ED84.c "[[ReadFont]]")'ed into the blob (copy the compressed image out of ROM, check the Yay0 size header, decompress), then its sheet is moved: the header's `sheetImageOfs` (offset `0x24`) is rounded up to a 32-byte boundary and [ExpandFontSheet](../src/auto/text_8004ED84.c "[[ExpandFontSheet]]") unpacks the compressed sheet from its original offset into the aligned area. `ExpandFontSheet` walks backwards so the write pointer never overruns unread source bytes, and finishes with `DCStoreRange` so the GX texture cache sees the unpacked texels. The result is stored in `fontDataAnsi` / `fontDataSjis`.

[ReadFont](../src/auto/text_8004ED84.c "[[ReadFont]]") also patches the Shift-JIS font: it looks up the glyph of `'T'` with [GetFontCode](../src/auto/text_8004ED84.c "[[GetFontCode]]") and overwrites rows 4-7 of that cell with a fixed pattern (the Japanese font ships without a proper "T", used by the boot/report text). It returns the uncompressed size, or 0 when the ROM image has no valid header.

## Glyph layout

Fonts are described by an `OSFontHeader` struct (the SDK's header layout): cell size, sheet count/format, and offsets to a sheet image and a per-glyph width table. The sheet images hold glyphs packed as 8x8 tiles of 2-bit codes; the header's 4-byte palette at offset `0x2C` maps each code to the texel value actually written. The fields used by the drawing code are `sheetNumCol`, `sheetNumRow`, `cellWidth`, `cellHeight`, `sheetSize`, `sheetWidth`, `sheetImageOfs`, `widthTableOfs` and the palette bytes `c0`-`c3`.

Glyph index → position: a glyph belongs to sheet `code / (sheetNumCol*sheetNumRow)`, and within that sheet its row/column are `(code % (sheetNumCol*sheetNumRow)) / sheetNumCol` and `% sheetNumCol`; those are multiplied by `cellHeight`/`cellWidth` to get the pixel origin of the cell.

## Drawing a character

[OSGetFontTexel](../src/auto/text_8004ED84.c "[[OSGetFontTexel]]") is the renderer: it calls `FontParseString` to advance past one character and get its glyph code and font, locates the glyph on its sheet, and for each texel of the cell computes the packed source byte (tile row of 8 lines, 2 bits per texel, 4 texels per source byte) and the destination nibble in a tiled 4-bit-per-texel image, OR-ing in `palette[code]` masked to the right nibble. The glyph's advance width comes from the font's width table. Callers pass a destination image and x offset ([OSFatal](../src/auto/text_8004ED84.c "[[OSFatal]]") renders into a 24x24 cell, [ScreenReport](../src/auto/text_8004ED84.c "[[ScreenReport]]") into a 6-column strip).

[OSGetFontTexture](../src/auto/text_8004ED84.c "[[OSGetFontTexture]]") and [OSGetFontWidth](../src/auto/text_8004ED84.c "[[OSGetFontWidth]]") are the "where is this glyph" variants: instead of rasterising, they return the 4-bit sheet the cell lives on plus its pixel position in it, or only the advance width from the width table; both return the string past the character.

*Based on the matched C in `src/auto/text_8004ED84.c`; the SJIS table semantics in [GetFontCode](../src/auto/text_8004ED84.c "[[GetFontCode]]") are inferred from the code's bounds checks.*
