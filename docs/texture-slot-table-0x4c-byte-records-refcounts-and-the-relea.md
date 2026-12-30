# Texture slot table: 0x4C-byte records, refcounts and the release paths

# Texture slot table (main/game/texture.c)

The game's texture system is a fixed table of **512 slots**, each a **0x4C-byte record** in
`gTextureSlotTable` (allocated in [initTextureState](../src/game/texture.c "[[initTextureState]]") with `operatorNewArray(0x9800, ...)`).
Code refers to textures by slot index; -1 means "no texture" and is accepted everywhere.

## Slot record layout (0x4C bytes)

| Offset | Meaning (seen in matched code) |
| ------ | ------------------------------ |
| +0x00 | reference count (int) |
| +0x04 | 0x20-byte name buffer ([getTextureSlotName](../src/game/texture.c "[[getTextureSlotName]]"), [setTextureSlotName](../src/game/texture.c "[[setTextureSlotName]]")) |
| +0x28 | GPU texture object handle (bound by [texSelectSlot](../src/game/texture.c "[[texSelectSlot]]") / [bindTextureSlotToUnit](../src/game/texture.c "[[bindTextureSlotToUnit]]")) |
| +0x2C | loaded-resource handle |
| +0x30 | cached-slot flag (byte) |
| +0x40 | texture handle preferred by [texSelectSlot](../src/game/texture.c "[[texSelectSlot]]") when nonzero |
| +0x44 | pool/CLUT bookkeeping used when the slot was loaded merged |

## Lifecycle

- [initTextureState](../src/game/texture.c "[[initTextureState]]") creates the texture manager (`gTextureManager`), clears all 512 records,
  registers the built-in null texture (`gDefaultTextureSlot`) and the lightmap texture.
- [texSelectSlot](../src/game/texture.c "[[texSelectSlot]]") binds a slot to GX with a one-slot cache in `gActiveTextureSlot`
  (invalidated by [Texture\_InvalidateLastBoundSlot](../src/game/texture.c "[[Texture_InvalidateLastBoundSlot]]")); binding bumps the use count at +0x48.
- [shutdownTextureState](../src/game/texture.c "[[shutdownTextureState]]") releases the built-ins, panics with
  `sTextureStillInUseMsg` if any slot's refcount is nonzero, then destroys the manager and frees
  the table.

## Release paths

[releaseTextureRef](../src/game/texture.c "[[releaseTextureRef]]") is the single refcount-drop entry point used by all subsystems
(overlays, cloth, boostman, ...):

1. slot -1 → no-op; an in-range slot with refcount ≤ 0 panics with
   `sGxForgetTextureRefcountMsg` ("gxForgetTexture: …").
2. cached slots (+0x30 set) delegate to [releaseCachedTextureRef](../src/game/texture.c "[[releaseCachedTextureRef]]"), which only drops the count
   and, on the last reference, clears +0x2C and frees the GPU object via [drFreeTexture](../src/game/drgc_tex.c "[[drFreeTexture]]").
3. otherwise decrement; on reaching 0 with a resource handle, call [releaseTextureSlotResource](../src/game/texture.c "[[releaseTextureSlotResource]]"),
   `releaseResource` on +0x2C (cleared), then [drFreeTexture](../src/game/drgc_tex.c "[[drFreeTexture]]") on +0x28.

[releaseTextureSlotResource](../src/game/texture.c "[[releaseTextureSlotResource]]") consults a per-slot state word in the texture manager
(`manager + slot*0x14 + 0x40`):

- **state 2 (merged)**: free the CLUT record via [freeTextureRecord](../src/game/texture.c "[[freeTextureRecord]]"), then return the slot's
  pool node (+0x44) to the simple heap's free list at `*(mgr+0x38)+4`, unlinking it first and
  coalescing adjacent free blocks (size at node+4, links at +8/next); finally a noop callback
  clears the slot's +4 area.
- **state 1 (streamed/recorded)**: unlink the record from the manager's list at `*(mgr)`,
  cancel any async stream (`cancelAsyncRequestStream` when its +0x10 field is -1),
  `loadPoolReleaseObject`, `drTexRecordFreeThunk`, and return its pool node with the same
  coalescing merge.

The manager itself (`gTextureManager`, built/destroyed by [createTextureManager](../src/game/texture.c "[[createTextureManager]]") /
[destroyTextureManager](../src/game/texture.c "[[destroyTextureManager]]")) owns a big-block list (+8), a node list (+0x14), a heap array (+0x20)
and a SimpleHeap (+0x24) whose blocks carry the 0xABCFEED0 signature; destruction dumps both
block lists and panics if any block is still handed out.

This is distinct from the drgc texture cache page (drgc-texture-cache-format-id-dispatch-slot-pool-and-gx-textu);
the drgc layer sits below and [drFreeTexture](../src/game/drgc_tex.c "[[drFreeTexture]]") crosses into it.
