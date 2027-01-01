# WPAD extended DPD: one sample split over reports 0x3E and 0x3F

# WPAD extended DPD: one sample split over reports 0x3E and 0x3F

When a controller channel is put in `WPAD_FMT_BTN_ACC_DPD_EXTENDED` mode, the console
requests report mode `RPTID_DATA_BTN_ACC_DPD18_1` (0x3E), and the Wii controller sends
**two HID reports per sample**: 0x3E (`RPTID_DATA_BTN_ACC_DPD18_1`) and 0x3F
(`RPTID_DATA_BTN_ACC_DPD18_2`, also named `RPTID_IN_HI` in `include/revolution/WPAD/WPADHIDParser.h`).
Each report carries one third of the accelerometer and two of the four DPD (pointing
data) IR objects:

- [decodeInputReport3e](../src/revolution/WPAD/WPAD_4.c "[[decodeInputReport3e]]") decodes report 0x3E: buttons, err/dev, accX (minus the
  per-channel zero-g offset `accX0g`), the high accZ bits, and DPD objects 0 and 1.
- [decodeInputReport3f](../src/revolution/WPAD/WPAD_4.c "[[decodeInputReport3f]]") decodes report 0x3F: buttons, accY (minus `accY0g`), the
  remaining accZ low bits ORed onto what 0x3E left there, and DPD objects 2 and 3.

## Two-report handshake

Each channel keeps a `sReport3eReceived[chan]` / `sReport3fReceived[chan]` flag pair.
The report that arrives **first** (both flags clear) zeroes the whole status buffer
(`RX_BUFFER_SIZE` bytes) so the second report keeps its fields; each handler then sets
its own flag with interrupts off. When the second report sees both flags set it
publishes the sample: subtracts the accelerometer zero-g offset from accZ (the zero-g
offsets live per channel in the control block at `accX0g`/`accY0g`/`accZ0g`), flips
`rxBufSel` to the buffer the application is not reading, and clears both flags. The
control block holds two `rxBufs[RX_BUFFER_SIZE]` slots so the reader never sees a
half-decoded sample.

## DPD object decoding (identical for objects 0-3)

Each IR object spans three bytes plus shared low-bit bytes:

- x = low 8 bits of one byte | (low 2 bits of a following byte << 8 position bits);
- y is measured from the **top** of the sensor field: `WPAD_MAX_DPD_Y - (bits)`;
- the "pixel" pair comes from two later bytes scaled << 6;
- radius (4 bits) becomes the object's area: `size = pi * radius^2`;
- four brightness-range bytes: value 0xFF (signed -1) means unused side (→ 0),
  ranges scale ×8, y ranges are mirrored like y positions;
- an object is discarded (x=0, y=WPAD_MAX_DPD_Y, size=0, pixel=0, radius=0) when its
  area is 0, its position sits on the field edge (`WPAD_MAX_DPD_X`/`WPAD_MAX_DPD_Y`),
  or its radius bits are all ones (0xF) — the camera saw nothing there.

Basis: `decodeInputReport3f` (matched byte-for-byte, src/revolution/WPAD/WPAD_4.c) and
`decodeInputReport3e` read from the same file; report-ID constants from
`include/revolution/WPAD/WPADHIDParser.h`. The zero-g subtraction and buffer flip for
0x3E were read from source, not from a matched-function diff.
