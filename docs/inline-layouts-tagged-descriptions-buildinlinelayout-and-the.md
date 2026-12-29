# Inline layouts: '$'-tagged descriptions, buildInlineLayout and the LAYT entry record

# Inline layouts: '$'-tagged descriptions, buildInlineLayout and the LAYT entry record

A *layout* is the list of positioned UI entries (background quads, text labels, number
readouts, icons) behind one message/dialog or menu screen. Normally a layout comes from a
resource: [loadLayout](../src/auto/text_8022E0EC_.c "[[loadLayout]]") asks the resource manager for the block tagged `LAYT` (version 5),
byte-swaps its big-endian words the first time it is brought in, and resolves each entry's
`|name` text reference through the string table. `LAYT_ENTRY_SIZE` is 0x134.

Some screens have no resource at all. Their layout is written in C as a small table of
records and built in memory at run time by [buildInlineLayout](../src/auto/text_8022E0EC_.c "[[buildInlineLayout]]"). The two paths are
distinguished by the layout *name*: [isDollarTagged](../src/auto/text_802115AC.cpp "[[isDollarTagged]]") returns true when its first byte is
0x24 (`'$'`), and [fn\_802141A0](../src/auto/text_802115AC.cpp "[[fn_802141A0]]") calls `buildInlineLayout` instead of `loadLayout` for
exactly those names. The same test picks the teardown path: a `'$'` layout is freed with
[unloadLayout](../src/auto/text_8022E0EC_.c "[[unloadLayout]]") (free the entry array at +0x64, then the block) rather than by releasing a
resource handle.

## The block

Both paths end up with the same memory shape, so the widget builder cannot tell them apart.
[fn\_802141A0](../src/auto/text_802115AC.cpp "[[fn_802141A0]]") declares the header as `struct LayoutNode` (0x68 bytes) and the entries as
a flat byte array behind it:

| offset | contents |
| --- | --- |
| +0x00 | layout id (byte-swapped by `loadLayout`) |
| +0x04 | `msg[0x20]`, the screen's message/title string |
| +0x24, +0x25 | `hasTop`, `hasCam` flags |
| +0x28 | `camEntry[0x3C]`, the camera-setup entry name |
| +0x64 | pointer to the first 0x134-byte entry |
| entry +0x00 | type; on disc a 0 ends the list |
| entry +0x04 | mode / id, also passed as the widget's argument word |
| entry +0x08, +0x0c | x, y in screen units |
| entry +0x10 | unused by the builder |
| entry +0x14, +0x18 | width, height |
| entry +0x1c | scale (float) |
| entry +0x20 | name string, 0x20 bytes (`"uifnt.gtx"`, or an image name for art) |
| entry +0x40 | text string, 0x40 bytes |
| entry +0x80 .. +0xb3 | per-type parameter words; +0x9c is a colour for text entries and a tracking id/value for label entries |

`main/auto/text_8022E0EC_` names these shapes in its own source: the block header stays a
raw byte block there, and the entries are `LaytEntry` (`type`, `mode`, `x`, `y`, `width`,
`height`, `scale`, `name[0x20]`, `text[0x40]`, `arg80`..`argB0`). `text_802115AC.cpp`
repeats the same two shapes as `struct LayoutDesc` / `struct Entry` inside [fn\_802141A0](../src/auto/text_802115AC.cpp "[[fn_802141A0]]");
neither pair is in a shared header.

An inline layout never fills the header: [buildInlineLayout](../src/auto/text_8022E0EC_.c "[[buildInlineLayout]]") zeroes all 0x68 bytes, so
`msg`, `hasCam` and `camEntry` stay empty and the title is drawn as entry 1 instead.

## The inline description

The argument of [buildInlineLayout](../src/auto/text_8022E0EC_.c "[[buildInlineLayout]]") is a 0x14-byte description: `title` at +0x00 (the
string drawn at the top) and `head` at +0x04 pointing at the first source record; +0x0c and
+0x10 hold the `node`/`top` nodes the builder does not touch. A record is 0x14 bytes: a
`char *name` at +0x00 and an `s32 type` at +0x04 (three more words follow that
`buildInlineLayout` ignores and `loadLayout` layouts use for resolved values). The list ends
at type 0x7B. The builder assumes room for 100 entries (`0x134 * 100 = 0x13400` bytes) and
does not bounds check, so a description must stay well under that.

The builder allocates the header with the tag `"autolyt"` and the entry table with
`"autoitem"`, zeroes both, and starts with two fixed entries:

1. type 0x21, x = y = 0, 0x280 x 0x1e0, text `"savebkg1.img"` - the full-screen background;
2. type 0x1c, the description's title string, font `"uifnt.gtx"`, scale 40.0f at (0x140, 0x1e).

Then it walks the records from y = 0x5A downwards, adding one entry per record (plus, for
most types, a second type-0x1c entry in the same font at x = 0x64 that carries the record's
name as its text - a label under a value):

| record type | entry type | notes |
| --- | --- | --- |
| 0 | 2 | a label that draws its own text; no font helper follows |
| 2 | 7 | number readout, text `"%d"`; skipped when it repeats the previous text field's name |
| 3 | 0x1c | hash text `"#<name>"` |
| 5 | 0x1a | only when the name is non-null; taller line step (0x32) |
| 6 | - | no entry at all |
| 7 or 0x10 | 0xa / 0x31 | text `"Multi"` |
| 9 | 0x32 | wide banner-style entry |
| 0xa | 0x17 | multi-line block; the line step becomes height + 5 |
| 0xc | 9 | text `"text"` |

The default line step is 0x1e. The text-entry template also writes +0x84 = 2, +0x90 = -1,
+0x9c = 0xff000000 and +0xb0 = 0x1a; those words are handed to the widget constructors
unchanged, which is why their meaning depends on the entry type.

## Who consumes it

[fn\_802141A0](../src/auto/text_802115AC.cpp "[[fn_802141A0]]") resolves a description into its `{ name, head, pad, node, top }` record,
uses `buildInlineLayout` or `loadLayout` according to the `'$'` tag, remembers the name in a
last-layout global, and hands the entries to [fn\_802123B8](../src/auto/text_802115AC.cpp "[[fn_802123B8]]"), which allocates one widget per
entry and switches on the entry type: 5 becomes a dynamic-text widget (or a choice list when
the layout has no matching type-3 record), 28 (0x1c) text with a `#`-prefixed text becomes a
memory-card resource widget, 31 (0x1f) a column, 2 a label/cell pair, 42 (0x2a) an intensity
fade, and so on. So the entry *types* written above are the widget kinds, and a
description's record types are only a shorthand for them.

## Modding notes

* To add a row to a `'$'` dialog, append a 0x14-byte record with a name pointer and a type
  from the table above, keeping the terminator at type 0x7B.
* Keep the `0x134` entry stride (`LAYT_ENTRY_SIZE`) and the `LaytEntry` field offsets in
  sync with any code that pokes a layout - in particular the type-0x1c text template is
  written out three times inside [buildInlineLayout](../src/auto/text_8022E0EC_.c "[[buildInlineLayout]]") (background, title, per-record label).
