# WPAD input-report decoding: the extended DPD format's two reports (0x3E and 0x3F)

WPAD is the Revolution SDK's Wii Remote layer. Each channel's control block (`gWPADCBs[chan]`) holds two decoded status buffers, `rxBufs[2]`; a decoder fills the buffer the application is *not* reading and then flips `WPADCB::rxBufSel` under disabled interrupts, which publishes it. One decoder per report format does this:

- [WPADiDecodeCoreButtonsStatus](../src/revolution/WPAD/WPAD_4.c "[[WPADiDecodeCoreButtonsStatus]]") — core buttons only.
- [fn\_800656E8](../src/revolution/WPAD/WPAD_4.c "[[fn_800656E8]]") — core buttons plus the accelerometer.
- [WPADiDecodeExtStatus](../src/revolution/WPAD/WPAD_4.c "[[WPADiDecodeExtStatus]]") — an extension's data.
- [decodeInputReport3e](../src/revolution/WPAD/WPAD_4.c "[[decodeInputReport3e]]") and [decodeInputReport3f](../src/revolution/WPAD/WPAD_4.c "[[decodeInputReport3f]]") — a sample of the extended IR format.

## One sample, two HID reports

`WPAD_FMT_BTN_ACC_DPD_EXTENDED` (value 9 in `WPADDataFormat`) does not fit in one input report: the remote sends the sample as HID report 0x3E followed by 0x3F, and each one fills half of a `WPADStatusEx`.

| report | fills |
| --- | --- |
| 0x3E ([decodeInputReport3e](../src/revolution/WPAD/WPAD_4.c "[[decodeInputReport3e]]")) | accX, the low accZ bits, DPD objects 0 and 1 |
| 0x3F ([decodeInputReport3f](../src/revolution/WPAD/WPAD_4.c "[[decodeInputReport3f]]")) | accY, the remaining accZ bits, DPD objects 2 and 3 |

Both halves write the shared header fields (`button`, `err`, `dev`, `extDisconnected`). The accelerometer is split across them — 0x3E produces accX and ORs in part of accZ, 0x3F produces accY and ORs in the rest — so accZ is complete only once both reports have been decoded. The zero-g offset stored in the control block (`accX0g`/`accY0g`/`accZ0g`) is subtracted from X and Y immediately but from Z only when the sample is finished.

## The control-block fields a decoder uses

The header (`include/revolution/WPAD/WPADInternal.h`) names most of them, and the decoders use those names:

* `rxBufs[2]` at +0xA0 — the two decoded `WPADStatusEx` records.
* `readFormat` at +0x7F8 — the `WPADDataFormat` the remote is set to; it decides whether `readStatus` is passed through or turned into `WPAD_ERR_INVALID`.
* `readStatus` at +0x7FC — the `WPADResult` of the last read, copied into `WPADStatus::err`.
* `rxBufSel` at +0x806 — which of `rxBufs[]` the next report fills; flipping it publishes the sample.
* `UNK_0x801` — the extension kind (`WPADDeviceType`), copied into `WPADStatus::dev`.
* +0x788 — a status word the extended-format decoders clear for every accepted report.
* +0x7B4 / +0x7B6 / +0x7B8 — the accelerometer zero-g point (`s16` each), which the header does not name.

## The per-channel handshake

Two 4-byte arrays in `.sbss` hold the handshake, `sReport3eReceived` and `sReport3fReceived` (the `_recv_3e` / `_recv_3f` of the SDK's HID parser vocabulary). They give the pair three properties:

1. **Only the first report of a sample clears the status buffer.** Each decoder zeroes `RX_BUFFER_SIZE` bytes only when *both* flags are clear, so whichever report arrives first erases the old status and the second one leaves the first one's fields alone.
2. **The second report publishes.** With interrupts off it sets its own flag; if both flags are now set, it subtracts `accZ0g` from accZ, flips `rxBufSel` so the application sees the completed sample, and clears both flags.
3. **A lost report cannot publish a partial sample.** If one of the pair never arrives, its flag stays set and the buffer is never flipped.

## Report byte layout and IR-object decoding

Both decoders read the same offsets of their own report: `+1` holds the status byte (bit 7: extension unplugged; bits 5-6: low accelerometer bits) and the high half of the button bits, `+2` the button bits plus two more accelerometer low bits, `+3..+5` the accelerometer high bytes. The IR objects come next, three bytes each at `+4` and `+13`: an 8-bit x, an 8-bit y, and a byte whose low nibble is the object's radius while bits 4-5 and 6-7 are the two high bits of x and y. Bytes `+11..+12` hold the first object's pixel pair.

For each IR object the decoders:

- pack x from the byte and its two high bits, and mirror y (`WPAD_MAX_DPD_Y - y`) because the sensor's origin is at the top of the field;
- scale the pixel pair by 64 and store it in the `exp[]` extension record;
- read the four brightness ranges, treat a byte of `0xFF` as "unused" (0), multiply them by 8 and mirror the two y ranges;
- turn the radius into the object's area as `radius * radius * 3.14159f`;
- treat a zero area, a position on the edge of the field, or radius `0xF` as "the camera saw nothing there" and store the disabled object (0, `WPAD_MAX_DPD_Y`, zero size);
- stamp `traceId` with the object's index, so an application can tell which of the four DPD objects a record came from.

`err` depends on the active format: for `WPAD_FMT_CORE_BTN`, `WPAD_FMT_CORE_BTN_ACC` and `WPAD_FMT_BTN_ACC_DPD_EXTENDED` the stored read result is passed through; for the other formats a successful read is reported as `WPAD_ERR_INVALID` because the decoder cannot fill the format's extra fields.

The same code appears inside the SDK's HID parser as the report callbacks `__a1_3e_data_type` / `__a1_3f_data_type` (`WPADHIDParser_donor.c`). The decoded layouts are `WPADStatus`, `WPADStatusEx`, `DPDObject` and `DPDObjEx` in `include/revolution/WPAD/WPAD.h`; `DPDObject` is x, y, size and `traceId`, and `DPDObjEx` the four brightness ranges, the pixel pair and the radius.
