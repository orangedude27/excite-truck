# Bink movie playback: the BinkMovieInfo object, its frame ring, and the movie quad draw

# Bink movie playback

Excite Truck plays `.bik` movies (Bink video) through a small playback system in
`src/game/video.c` plus the ring/draw helpers in `src/game/kernel.c`.

## The movie object

[[struct BinkMovieInfo]] (0x228 bytes, allocated by `BinkMovieAlloc`, heap tag
"BinkMovie"):

- `+0x04 binkHandle` — Bink handle, 0 while no movie is open.
- `+0x08 name[0x40]` — path `video/<name>.bik`; [openBinkMovie](../src/game/video.c "[[openBinkMovie]]") builds it
  (truncating at the last dot, appending `.bik` if space allows) and hands the
  object to [VideoObject\_OpenMovie](../src/game/video.c "[[VideoObject_OpenMovie]]"), which resolves/opens the file and stores
  the new handle.
- `+0x48 flags` — the mode byte passed to `openBinkMovie`.
- `+0x4C frameTimerMs` — millisecond timer pacing movie frames.
- `+0x50 videoRing` — the decoded-frame ring buffer (see below).

Teardown: [BinkMovie\_Unload](../src/game/video.c "[[BinkMovie_Unload]]") runs the no-op free hook
[BinkMovie\_FreeNoop](../src/game/video.c "[[BinkMovie_FreeNoop]]"), closes the handle ([VideoObject\_FreeBink](../src/game/video.c "[[VideoObject_FreeBink]]")), then frees
the heap block ([BinkMovie\_FreeObject](../src/game/video.c "[[BinkMovie_FreeObject]]")).

## Per-frame update

[BinkMovie\_Update](../src/game/video.c "[[BinkMovie_Update]]") runs each frame:

1. If the handle is set and the Bink status word at `handle+0x1C` is nonzero,
   log an error and free the Bink (drop to "no movie").
2. If no movie is open, reopen it via `VideoObject_OpenMovie`.
3. With a handle: [advanceVideoRing](../src/game/kernel.c "[[advanceVideoRing]]") moves the ring's current slot index
   (`ring+0x114`, wrapping at the slot count `ring+0x100`) and clears the new
   slot's buffer flag (`ring+0x1D0 + idx*4`); then the decoder
   (`fn_801186B8`) fills that slot; then the frame timer is resynced when it
   drifts more than 0x96 ms behind `KERNEL_GetTimeMs`, and frames are advanced
   on a 0x1E–0x20 ms cadence (unless the Home menu is active).
4. [videoRingFlushSlot](../src/game/kernel.c "[[videoRingFlushSlot]]") writes back the current slot's decoded payload
   (pointer record at `ring+0x11C + idx*0x30`, byte count at `ring+0x17C`)
   with `DCStoreRange` so the GPU sees fresh pixels.

## Drawing the frame

[drawBinkMovieFrame](../src/game/video.c "[[drawBinkMovieFrame]]") (video.c) submits a full-screen textured quad through the
draw-list renderer, then calls [drawBinkMovieQuad](../src/game/kernel.c "[[drawBinkMovieQuad]]") with
`movie->videoRing`, the frame's pixel size (from the ring's `+0x180..` fields),
the corner offset/scale floats, and a constant global alpha.

[drawBinkMovieQuad](../src/game/kernel.c "[[drawBinkMovieQuad]]") (kernel.c) is a from-scratch GX state setup, not a draw
list:

- Clamps `globalAlpha` to a byte with two threshold floats and a bias+scale
  multiply (the `alphaClamp*` constants); that byte becomes the per-vertex
  color's alpha.
- A flag at `ring+0x140` (`hasExtraTex` in the code) selects whether a fifth
  texture object (`ring + idx*0x80 + 0x60`) is loaded and whether TEV stage 3
  uses texture 5 with `GXSetBlendMode(1,4,5,0)` or disables its textures.
- Marks the current ring slot used (`ring+0x1D0 + idx*4 = 1`).
- Loads texture objects: the slot's four 0x20-byte GXTexObj at
  `ring + idx*0x80 + {0,0x20,0x40,0x60}` plus two fixed ones at `ring+0x190`
  and `ring+0x1B0` (guess: lookup/mask textures built by the decoder).
- A 4-stage TEV / 3-stage IndTex pipeline combining the slot textures, with
  constant colors from the `tevColor*`/`kColor*` data and one indirect matrix.
- Rescales two texture matrices: the ring's s/t offset words at `+0x104..+0x110`
  (the first and third divided by 8) over the dimensions at `+0x180..+0x18C`,
  written into scratch matrices `sTexMatrix0/1` and uploaded with
  `GXLoadTexMtxImm` (guess: letterbox/crop correction for the decoded frame).
- `GXBegin(GX_QUADS, fmt 0, 4)` then streams four vertices straight to the
  FIFO at `0xCC008000`: 16-bit x/y (+z 0), the 4-byte alpha color, and four UV
  floats per corner — top-left, top-right, bottom-right, bottom-left.
