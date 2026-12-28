# Inline art in text: the gArtSetRecords escape-sequence table

# Inline art in text: the gArtSetRecords escape-sequence table

The gText UI font system can draw a picture in the middle of a text line: a
backslash in the string starts a *token*, and if the characters after the
backslash match one of the table entries the picture is queued at the current
pen position and the pen is advanced by the picture's width instead of a
glyph's. Evidence: [loadArtSetRecords](../src/auto/text_80231504_.c "[[loadArtSetRecords]]") builds the table; the token tests in
`fn_80231AF0_escape` (src/auto/text_80231504_.c), `fn_80231D84_addEscape` and
[drawTextWithTransform](../src/auto/text_80231504_.c "[[drawTextWithTransform]]") all compare `text + 1` against each record name for
its length; [fn\_80231780](../src/auto/text_80231504_.c "[[fn_80231780]]") draws what the queue holds;
[shutdownArtSetRecords](../src/auto/text_80231504_.c "[[shutdownArtSetRecords]]") releases it.

## The table

`gArtSetRecords` is an 8-byte header (`ArtSetRecordTable` in
`src/auto/text_80231504_.c`): a pointer to the record array followed by the
number of records in use. Each record is 0x1C bytes (`ArtSetRecord` in the same
file):

- `+0x00` the sequence name the token answers to,
- `+0x04` scale applied to the picture and to the pen advance,
- `+0x08` a 0x1C-table draw handle, `-1` when the record draws from an art set,
- `+0x0C` the art set resource the picture is taken from (0 when the record uses
  a registered texture slot instead),
- `+0x10` the picture index inside that art set,
- `+0x14` an "unshaded" flag: 1 keeps the draw colour as given, 0 brightens it
  with the global brightness first,
- `+0x18` extra width added to the picture when advancing the pen.

[loadArtSetRecords](../src/auto/text_80231504_.c "[[loadArtSetRecords]]") fills it from a value file whose name lives in the gText
message/string block (`lbl_80340440 + 0x94`). It clears the count and appends
one record per value-file entry of type `"esc_seq"`, reading the keys `seq`,
`art` (art set name), `art_` (picture index), `tex` (texture name, for entries
with no art) and `scale`, plus two keys inside the same string block: a float at
`+0xA0` (extra width, default 0) and a byte at `+0xB0` (unshaded, default 0).
An entry with both `art` and `art_` gets the art set through `ArtSetGet` and an
art-set picture; any other gets a texture slot through `RegisterTextureByName`.
[shutdownArtSetRecords](../src/auto/text_80231504_.c "[[shutdownArtSetRecords]]") walks the same records, releases every art set
(`releaseArtSet`) and texture handle (`releaseTextureRef`) and resets the count.

## Matching a token in a text string

All three text walkers test the token the same way: on a backslash they compare
the characters after it against each record name for that name's length and, on
a hit, consume `strlen(name) + 1` bytes, so a token is a backslash followed
immediately by the sequence name, with no terminator.

- [drawTextWithTransform](../src/auto/text_80231504_.c "[[drawTextWithTransform]]") only measures: `adv = w * scale`, or, for an art
  set picture, `scale * (r * width + extraWidth * r)` with
  `r = w / getPictureHeight(artSet, artIndex)`.
- `fn_80231AF0_escape` does the same measurement for the plain renderer.
- `fn_80231D84_addEscape` (used by [drawTextPlain](../src/auto/text_80231504_.c "[[drawTextPlain]]")) also appends a 0x1C-byte
  record to `gPictureDrawQueue` holding the table index, the two sizes
  (`w`, `w2 = r * scale * width`), the pen position, the z value and the current
  draw colour.

## Drawing the queued pictures

[fn\_80231780](../src/auto/text_80231504_.c "[[fn_80231780]]") drains `gPictureDrawQueue` and looks each queued table index up
in gArtSetRecords. With an art set it computes the current UI screen rate
(`getCurrentUIContext() + 0x38`, clamped to a minimum) and calls
`drawPictureScaled(artSet, artIndex, colour, ...)` with the ratio applied to the
size; without one it opens a DrawList mode-2 pass with the record's draw handle
and emits a single quad. A record's unshaded flag decides whether the colour is
passed through or first run through `applyGlobalBrightness`.

The loader runs once from menu init, so the tokens work in every gText-drawn
screen, including the HUD and menu pages.
