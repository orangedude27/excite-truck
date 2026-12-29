# UI text styles: the 0x100 style table, descriptors and styled text drawing

The UI text style subsystem lives in `main/auto/text_8022A5E4_`. A *style* is a
0x74-byte record in the `gUIStyleRecords` table (0x100 entries); [UIStyle\_get](../src/auto/text_8022A5E4_.c "[[UIStyle_get]]")
returns the address of entry n. The record layout: inUse flag +0x00, bitmap font
+0x04, outline (vector) font +0x08, font size +0x34, alignment flags +0x38,
text-box padding +0x44..0x50 (left/top/right/bottom), picture (stamp) +0x64,
animation/art +0x68 and +0x6C/+0x70 art sets. Alignment flags are
`UI_HALIGN_LEFT/RIGHT/CENTER` (1/2/4) and `UI_VALIGN_TOP/MIDDLE/BASELINE/BOTTOM`
(8/0x10/0x20/0x40).

**Lifecycle.** `startUiStyleSubsystem` (0x8022A5E4) builds the default template in
`gUIStyleDefaultRecord` (zeroed except field +0x38 = 9), copies it into all 0x100
records, then applies config overrides via [loadTextStyleOverrides](../src/auto/text_8022A5E4_.c "[[loadTextStyleOverrides]]").
[UIStyle\_allocate](../src/auto/text_8022A5E4_.c "[[UIStyle_allocate]]") takes the first record with inUse == 0, fills it from a
0x58-byte descriptor through [UIStyle\_initRecord](../src/auto/text_8022A5E4_.c "[[UIStyle_initRecord]]") -> [initTextRecordFromDescriptor](../src/auto/text_8022A5E4_.c "[[initTextRecordFromDescriptor]]")
(which resolves the font texture by name suffix, normalizes the ten packed colors
with [normalizeTextColorAlpha](../src/auto/text_8022A5E4_.c "[[normalizeTextColorAlpha]]"), and loads the style's picture: `.img` -> image
art, `.art` -> art set, otherwise stamp), and panics "UIStyle: too many styles"
when full. [UIStyle\_release](../src/auto/text_8022A5E4_.c "[[UIStyle_release]]") drops the record's bitmap font, font block, stamp,
image art and both art sets, then resets the record to the default template and
clears inUse; [UIStyle\_releaseAll](../src/auto/text_8022A5E4_.c "[[UIStyle_releaseAll]]") sweeps the whole table and
[shutdownUiStyleSubsystem](../src/auto/text_8022A5E4_.c "[[shutdownUiStyleSubsystem]]") tails to it.

**Config overrides.** [loadTextStyleOverrides](../src/auto/text_8022A5E4_.c "[[loadTextStyleOverrides]]") walks the quiet value file's
"style" nodes: index by `style`/`name` property (names resolved through
[findStyleId](../src/auto/text_8022A5E4_.c "[[findStyleId]]"), which searches the 0x1B id/name pairs of `styleNameTable`), then
reads font size, `horizontal_alignment`/`vertical_alignment` strings, shadow/effect
descriptors via [readTextEffectProps](../src/auto/text_8022A5E4_.c "[[readTextEffectProps]]") (four ARGB colors, effect type, x/y offset;
colors parsed by [parseStyleColor](../src/auto/text_8022A5E4_.c "[[parseStyleColor]]"): hex value, or 3/4 comma bytes, else magenta
0xFFFF00FF), and `stamp`/`ext_art`/`button` properties.

**Measuring and drawing.** [UIStyle\_getFontScale](../src/auto/text_8022A5E4_.c "[[UIStyle_getFontScale]]") returns 1.0 when font size
< 1.0, else size / glyph height. [UIStyle\_getTextWidth](../src/auto/text_8022A5E4_.c "[[UIStyle_getTextWidth]]") and [measureTextWidthN](../src/auto/text_8022A5E4_.c "[[measureTextWidthN]]")
measure with the outline font; [UIStyle\_getTextBounds](../src/auto/text_8022A5E4_.c "[[UIStyle_getTextBounds]]") grows the bounding box with
the picture and per-line extents laid out by alignment and padding;
[measureTextEndPosition](../src/auto/text_8022A5E4_.c "[[measureTextEndPosition]]") walks a cursor over glyphs/newlines;
[findClosestCharIndex](../src/auto/text_8022A5E4_.c "[[findClosestCharIndex]]") picks the prefix whose end position is nearest a target
point. Drawing: [UIStyle\_drawText](../src/auto/text_8022A5E4_.c "[[UIStyle_drawText]]") draws the stamp then bitmap-font lines;
[drawStyledText](../src/auto/text_8022A5E4_.c "[[drawStyledText]]") (reached through the int-arg wrapper [drawTextIntArgs](../src/auto/text_8022A5E4_.c "[[drawTextIntArgs]]")) draws
the style's picture/animation or a solid rect plus text lines, with effect modes
from the style's mode[] field: plain, highlight pulse (mode 1, extra scaled
picture), pulsing color (modes 4/5/6, interpolated by [lerpColorARGB](../src/auto/text_8022A5E4_.c "[[lerpColorARGB]]") over
`sin(time)`); [screenToViewportRect](../src/auto/text_8022A5E4_.c "[[screenToViewportRect]]") and [screenToCenteredFloat](../src/auto/text_8022A5E4_.c "[[screenToCenteredFloat]]") convert screen
coordinates.
