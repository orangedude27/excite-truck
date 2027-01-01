# MP3 stream header parsing: sync search, header fields and the frame-size tables

# MP3 stream header parsing: the sync search, the header fields and the frame-size tables

[parseAudioStreamHeader](../src/auto/text_800B72EC.cpp "[[parseAudioStreamHeader]]") (`parseAudioStreamHeader(void *stream, s32 header, s32 unused)`
in the audio overlay units, e.g. `src/auto/text_800B36CC.cpp`) prepares a streaming MPEG
audio decoder for the first frame in a buffer. `stream` is the decoder card object seen
as `VFiPFCard`, `header` is the byte address of the bit buffer, and the third argument is
unused. It returns 0 on success or a small error code.

## Step by step

1. **Find the sync word.** [fn\_800BDD7C](../src/auto/text_800B72EC.cpp "[[fn_800BDD7C]]") reads 12 bits at a time from a bit position
   kept in a local `s32` and shifts one bit at a time until the 12 bits read `0xFFF`.
   It gives up (`return 8`) once the bit position passes 0x3FFF.
2. **Version.** The next two bits must read `1`, otherwise the routine returns `0xD`.
3. **Rate bit.** The following bit is stored inverted into `card->unk4`: 0 means the
   stream is *full rate* and `card->unk4` becomes 1... in the reconstructed C it is
   `card->unk4 = 1` when the bit is 0 and 0 when it is 1, i.e. `unk4` is the "half rate"
   flag. One bit after it is read and ignored.
4. **The 16-bit header fields.** One 16-bit big-endian read yields (from the top) the
   bitrate index in bits 15–12, the sampling-frequency mode in bits 11–10 and the channel
   mode in bits 7–6. Bitrate index 0 or 15 is unusable (`return 0xE`), frequency mode 3
   is unusable (`return 0xF`).
5. **Channels and sizes.** Channel mode 3 stores `card->unk0 = 1` (mono), anything else
   `2` (stereo). The frequency mode goes to `card->unk1c`. The frame size is looked up as
   `sMp3FrameSizeFullRate[unk1c][bitrateIndex] * 8` bytes (or
   `sMp3FrameSizeHalfRate[...]` when `unk4` is set) and stored rounded up to a multiple of
   8 as `card->unkED70`. The band buffer size `card->unkED74` is `unk0 * 0x900` full rate
   and `unk0 * 0x480` half rate — the same 0x900-byte band window the gain-ramp mixer
   writes (see [Audio effect gain ramps: threshold envelopes, ramp steps and the 12.20 ramp tables](audio-effect-gain-ramps-threshold-envelopes-ramp-steps-and-t.md "[[page:audio-effect-gain-ramps-threshold-envelopes-ramp-steps-and-t]]")).

## The frame-size tables

`sMp3FrameSizeFullRate` (formerly `lbl_802F3418`) and `sMp3FrameSizeHalfRate` (formerly
`lbl_802F3478`) are each three rows of 16 `s16`, indexed `[frequency mode][bitrate index]`
— the rows are the 44.1, 48 and 32 kHz classes, and entry 0 and entry 15 are 0 because
bitrate index 0/15 is rejected before the lookup. Full rate row 0 is
`0, 104, 130, 156, 182, 208, 261, 313, 365, 417, 522, 626, 731, 835, 1044, 0` (bytes
divided by 8) and half rate row 0 is `0, 26, 52, 78, 104, 130, 156, 182, 208, 261, …`,
which is why the code multiplies the entry by 8 to get a byte count.

## The bit reader

[fn\_800BDE18](../src/auto/text_800B72EC.cpp "[[fn_800BDE18]]") (`fn_800BDE18(buf, header, count, &bitPosition)` in the same units, with
[readBitsMSBFirst](../src/auto/text_800B72EC.cpp "[[readBitsMSBFirst]]") as its readable twin) reads `count` bits MSB-first starting at a
bit offset, walking whole bytes with `lowBitMasks[n]` = the low-`n`-bits mask, advances
`*bitPosition` by `count` and returns the bits packed at the low end of an `s16`. The
offset is not wrapped here; the wraparound form belongs to the 8 KiB ring reader
[readBitsMSBFirst](../src/auto/text_800B72EC.cpp "[[readBitsMSBFirst]]").
