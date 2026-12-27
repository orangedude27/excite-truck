# VF CP932 character-encoding codec

# VF CP932 character-encoding codec

The VF file-system layer carries one text-encoding codec for the whole game: **CP932** (Shift-JIS family). The VF manager init installs its six callbacks into `vfManagerBlock` at offsets 0x48–0x5C — `OEM2Unicode`, `Unicode2OEM`, `OEMCharWidth`, `isOEMMBchar`, `UnicodeCharWidth`, `isUnicodeMBchar` (see the auto unit `text_800B36CC`: `vfManagerBlock[0x48/4] = VFiPFCODE_CP932_OEM2Unicode` … `[0x5C/4] = cp932IsUnicodeMBchar`). No other codec exists in this game.

## The mapping table

All conversions go through one static table, `cp932_to_unicode[45][189]` (in `include/rvl_sdk/RVL_SDK/revolution/vf/pf_cp932.h`): 45 OEM lead-byte bands × 189 trail columns, each cell a Unicode code point (0 = unmapped). The bands cover half-width katakana/punctuation, full-width ASCII, hiragana, katakana, Greek/Cyrillic, box drawing, CJK compatibility symbols and the JIS kanji rows (rows 5–56 are kanji in JIS X 0208 order, plus rows of JIS X 0213 supplementary characters).

## OEM → Unicode: [VFiPFCODE\_CP932\_OEM2Unicode](../src/revolution/VF/pf_cp932.c "[[VFiPFCODE_CP932_OEM2Unicode]]")

- Lead byte `< 0x80`: ASCII, copied straight through (1 OEM byte).
- Lead `0xA1–0xDF`: half-width katakana, mapped by `lead + 0xFEC0`.
- A small set of reserved leads (`0x80, 0x85, 0x86, 0xA0, 0xEB, 0xEC, 0xEF–0xF9, 0xFF`) and trail `>= 0xFD` become `'_'` (0x5F).
- Two-byte leads map to table rows by band: `0x81–0x84 → row lead-0x81`, `0x87–0x9F → lead-0x83`, `0xE0–0xEA → lead-0xC3`, `0xED–0xEE → lead-0xC5`, `0xFA–0xFC → lead-0xD0`; column is `trail - 0x40` (must be < 189). An empty table cell also becomes `'_'`.

## Unicode → OEM: [VFiPFCODE\_CP932\_Unicode2OEM](../src/revolution/VF/pf_cp932.c "[[VFiPFCODE_CP932_Unicode2OEM]]")

ASCII passes through; U+FF61–FF9F (katakana dot form) maps back with `- 0xFEC0`; `'_'` passes through. Anything else is found by a **linear scan** of the 45×189 table (no reverse index), then the row/column are converted back to OEM bytes with the same band offsets as above. Unfound code points become `'_'`.

## Packed widths

Both converters return a packed s32 from the SDK's `VFiPFCODE_Combine_Width(oem_width, uni_width)`, split again by `VFiPFCODE_Divide_Width`. The width callbacks peel off one side: [cp932OemCharWidth](../src/revolution/VF/pf_cp932.c "[[cp932OemCharWidth]]") returns the OEM byte count (1 or 2), [cp932UnicodeCharWidth](../src/revolution/VF/pf_cp932.c "[[cp932UnicodeCharWidth]]") the Unicode-side width.

## Multi-byte predicates

- [VFiPFCODE\_CP932\_isOEMMBchar](../src/revolution/VF/pf_cp932.c "[[VFiPFCODE_CP932_isOEMMBchar]]"): `num` picks which lead-byte ranges count as multi-byte — case 1 tests `0x81–0x9F, 0xE0–0xFC` (strict two-byte leads), case 2 tests `0x40–0x7E, 0x80–0xFC` (a wider range).
- [cp932IsUnicodeMBchar](../src/revolution/VF/pf_cp932.c "[[cp932IsUnicodeMBchar]]") always returns 0: a CP932 Unicode code point is never multi-byte, so this slot exists only to satisfy the codec table.

## Build variants

`VERSION_R4QK01` changes comparison style and the two-byte store order in `Unicode2OEM` (lead-then-trail vs trail-then-lead) and the lead-byte type in `isOEMMBchar`; the shipped build uses the non-R4QK01 form.
