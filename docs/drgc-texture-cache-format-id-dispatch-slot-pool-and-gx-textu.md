# drgc texture cache: format-id dispatch, slot pool and GX texture creation

# drgc texture cache: format-id dispatch, slot pool and GX texture creation

`src/game/drgc_tex.c` is the game's runtime texture layer ("drgc"): it turns source
texture records into GX texture objects, hand-manages a fixed slot pool, and tracks
which textures are bound for rendering.

## Slot pool

[drTexRecordPoolInit](../src/game/drgc_tex.c "[[drTexRecordPoolInit]]") allocates the pool `sDrTexRecordPool` from the game heap:
`DRTEX_SLOT_COUNT` (0x1C2) slots of `DRTEX_SLOT_STRIDE` (0xF4) bytes each, zeroed.
Each slot is a `DrTexRecord` (typedef in the same file): a 0x20-byte name, a primary
GXTexObj at +0x24 with its GXTlutObj at +0x64, an RGB565 CLUT pointer/size at
+0x70/+0x74, a secondary (alpha) GXTexObj/TlutObj/CLUT trio at +0x78..+0xC8, a
`hasAlphaTex` flag at +0xCC, the primary image pointer/size at +0xD0/+0xD4, the
source RGBA8888 palette at +0xD8, and bind-time render state (blend mode, state
flags, alpha ref, bind count/last-bound frame) from +0xDC on.

[drAllocTexSlot](../src/game/drgc_tex.c "[[drAllocTexSlot]]") clears and marks the first unused slot in use; when the pool is
full it dumps the slots and panics. [drFreeTexture](../src/game/drgc_tex.c "[[drFreeTexture]]") frees a record's CLUTs and
slot, first draining pending GX work (`gxDrawSyncAlarm`) if the record was bound
within the last 256 draw syncs, and clears it from the cached active/env/lightmap
record globals.

## Format-id dispatch

The word at +0x00 of a source record is a format id (`enum DrTexFormat` in the
file). [drCreateTexture](../src/game/drgc_tex.c "[[drCreateTexture]]") switches on it and calls one of five creators, then
[drFlushTexture](../src/game/drgc_tex.c "[[drFlushTexture]]")s the result:

- **palette** (C4 0x40 / C8 0x41, legacy 0/1): `drCreatePaletteTexture` — paletted
  texture plus CLUT.
- **linear** (I4 0x48, I8 0x49, IA4 0x4A, IA8 0x4B, RGB565 0x45, RGB5A3 0x46):
  [drCreateLinearTexture](../src/game/drgc_tex.c "[[drCreateLinearTexture]]") picks the GX format and bytes-per-texel divisor, copies
  the name into the slot, flushes the image and inits the GX tex obj (LOD params
  when mipmapped).
- **CMPR** (0x42/0x43, legacy 0x17): [drCreateCmprTexture](../src/game/drgc_tex.c "[[drCreateCmprTexture]]") — same shape with the
  half-size 4x4-block compressed image and GX_TF_CMPR.
- **CMPR I4** (0x44, legacy 0x10/0x11): [drCreateCmprI4Texture](../src/game/drgc_tex.c "[[drCreateCmprI4Texture]]") creates the CMPR
  texture first, then re-inits a second tex obj at +0x78 over the record's I4 image
  plane.
- **RGB color** (0x47 RGBA8, legacy 2/3): `drCreateColorTexture`.

Unknown ids panic via `Abend_Panic`.

## In-place source preparation

[drPrepareTexRequest](../src/game/drgc_tex.c "[[drPrepareTexRequest]]") endian-fixes the pointer/size pairs inside a source
record's data block, then dispatches on the record id to an in-place preparer:
[prepareC4TextureForGx](../src/game/drgc_tex.c "[[prepareC4TextureForGx]]") (nibble-swap the packed image, byte-swap the 16-entry
RGBA8888 palette, reorder the linear image into GX 2x4 tile order through a
temporary buffer) or [prepareC8TextureForGx](../src/game/drgc_tex.c "[[prepareC8TextureForGx]]") (byte-swap the 256-entry palette,
reorder into GX 4x8 tile order).

## Bind state

Binding a record stores it in `gActiveTexRecord` (or the env/lightmap globals) and
applies its blend mode, state flags and alpha-compare reference;
[drGetActiveTexRecord](../src/game/drgc_tex.c "[[drGetActiveTexRecord]]") returns the currently bound primary record.
