# Bink movie playback

# Bink movie playback

The game plays RAD **Bink** movies (video + PCM audio) through a video object and
the Bink library unit `main/auto/text_801166C8_`.

## Game side

A video object keeps the movie's name at `+8`, the open Bink handle at `+4`, a
video-layout description at `+0x150`, and a texture-bank subobject at `+0x50`.

* [VideoObject\_OpenMovie](../src/game/video.c "[[VideoObject_OpenMovie]]") frees any current movie ([VideoObject\_FreeBink](../src/game/video.c "[[VideoObject_FreeBink]]") →
  [binkClose](../src/auto/text_801166C8_.c "[[binkClose]]")), resolves the movie file name, opens it with BinkOpen
  (`fn_8011770C`, flags `0x100400`), builds the image-bank textures from the
  layout and installs it with `binkSetLayoutDesc`.
* [initSimpleHeap](../src/game/video.c "[[initSimpleHeap]]") installs the allocator hooks (simpleHeapAlloc/Free) that the
  Bink layer's `axfx` blocks come from.

## The Bink object

`[[binkClose]]` operates on a 0x388-byte Bink struct: `+0x2E8` frame count,
`+0x2F0` pointer to an array of 0x17C-byte frames (each with `Close`, `data`,
`texture` callbacks/slots), `+0x20` flags (bit `0x04000000` = opened from a
memory buffer), `+0xE8` file buffer, `+0xF0/+0x104` file hooks and close hook,
`+0x1F4` and `+0x340` tick-listener nodes, `+0x384` texture layout.

Closing ([binkClose](../src/auto/text_801166C8_.c "[[binkClose]]")) pauses the movie ([binkChangePause](../src/auto/text_801166C8_.c "[[binkChangePause]]")), unregisters both
tick listeners ([binkUnregisterTickListeners](../src/auto/text_801166C8_.c "[[binkUnregisterTickListeners]]")), closes/frees every frame, frees
the file buffer or closes the file handle, frees the texture layout, then zeroes
and frees the object.

## Shared tick

One global tick object (the `gBinkTick` global, data at `0x8055DED4`) drives all
movies: it is created lazily with `createTickObject(-0xD)` the first time a movie
with streams opens, and each movie registers a listener (`binkTickCheck`/
`binkTickRefill`) on its `+0x340` node. The tick is locked around refills with
`binkTickLock`/`binkTickTryLock`/`binkTickUnlock`; when the last listener
unregisters (status bit 1 from [binkUnregisterTickListeners](../src/auto/text_801166C8_.c "[[binkUnregisterTickListeners]]")), the tick cancels
its alarm, frees itself and the global is cleared.

## Audio streams

A Bink manager object (same `+0x340` node, `+0x2E8` count, `+0x2F0` entry table)
feeds PCM to the audio engine: [BinkMgr\_RefillStreams](../src/auto/text_801166C8_.c "[[BinkMgr_RefillStreams]]") walks the streams under
the tick lock, asks each stream for a destination and size, copies from its
circular buffer (`STREAM_AT` macro: start `+0x2C`, end `+0x30`, cursor `+0x38`)
and narrows 16-bit samples to 8-bit ([convertPcm16To8](../src/auto/text_801166C8_.c "[[convertPcm16To8]]")) when the stream's flag
`+0x44` is set.

## Timing

[binkGetTimeMs](../src/auto/text_801166C8_.c "[[binkGetTimeMs]]") turns the console time (`OSGetTime`) into milliseconds against
an epoch cached in `gBinkClockHi/gBinkClockLo` (0x8055DEC0/0x8055DEC4), using a
fixed-point divide-by-60750 (tick rate) trick; frame-interval stats (longest/
second-longest frame) are tracked by `binkTrackFrameInterval`.
