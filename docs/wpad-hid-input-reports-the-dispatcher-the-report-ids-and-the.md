# WPAD HID input reports: the dispatcher, the report IDs and the register-read reply

# WPAD HID input reports: the dispatcher, the report IDs and the register-read reply

WPAD is the Revolution SDK's Wii Remote layer. Everything the remote has to say arrives as a HID *input report*: one Bluetooth packet whose first byte is the report ID. `src/revolution/WPAD/WPADHIDParser_donor.c` is the parser for those reports.

## One entry point, a table of handlers

[WPADiHIDParser](../src/revolution/WPAD/WPAD_3.c "[[WPADiHIDParser]]") accepts a report ID in `0x20..0x3F` only. It raises the interrupt mask, calls `__a1_input_reports_array[id - 0x20](chan, data)`, restores the mask, and then runs `WPADiExcludeButton` (drops the buttons the application has already seen) and `WPADiCopyOut` (publishes the buffer the handler just filled). Any other ID returns `-1`.

The table has 32 slots, one per ID, so a handler is chosen by ID alone and never re-parses the header byte:

| ID | handler | payload |
| --- | --- | --- |
| 0x20 | `__a1_20_status_report` | status: buttons, error/battery bits, extension flags |
| 0x21 | `wpadProcessDataReport` (the slot is spelled `__a1_21_user_data` through the alias `#define` at the top of the donor file) | a register-read reply |
| 0x22 | `__a1_22_ack` | the ACK for the last written/output report |
| 0x30..0x37 | `__a1_30_data_type` … `__a1_37_data_type` | per-format extension data (core, Nunchuk, Classic, MotionPlus, IR) |
| 0x38..0x3C | `__a1_unused_report` | nothing |
| 0x3D..0x3F | `__a1_3d_data_type` … `__a1_3f_data_type` | extended IR/extension samples |

`__a1_34_data_type` is a real empty handler (report 0x34 carries nothing this SDK decodes), and the 0x21 slot is the same function the SDK exported as `WPADiProcessDataReport` — Excite Truck's build already names it [wpadProcessDataReport](../src/revolution/WPAD/WPADHIDParser_donor.c "[[wpadProcessDataReport]]").

## The two status buffers

Each channel's control block holds `rxBufs[2]`, two `WPADStatus` buffers. A handler always decodes into `rxBufs[rxBufIndex]`, and the index is flipped at the end of the handler with interrupts disabled, so the application keeps reading the previous sample while the new one is built. Handlers that arrive in pairs (0x3E/0x3F) use extra "received" flags to decide when to flip; see [WPAD input-report decoding: the extended DPD format's two reports (0x3E and 0x3F)](wpad-input-report-decoding-the-extended-dpd-format-s-two-rep.md "[[page:wpad-input-report-decoding-the-extended-dpd-format-s-two-rep]]").

## Report 0x20: status

Byte 7 bit 7 is the "near empty" battery bit. Byte 9 is a bit field — bit 3 DPD enabled, bit 2 speaker enabled, bit 1 extension attached, bit 0 low battery — and its high nibble is the LED state. Byte 11 holds the protocol nibble (high) and the firmware nibble (low). Byte 12 is the raw battery level, quantised to `WPAD_BATTERY_LEVEL_MAX/HIGH/MEDIUM/LOW/CRITICAL` at 0x55 / 0x44 / 0x33 / 0x03. The button word is bytes 7..8 masked with `0x9F1F` (the remote's own bits are not buttons).

This report is also what discovers and loses extensions: on the 0-attached → attached edge the handler queues a write of `0x55` to extension register `0xF0` plus a 2-byte read of `0x04A40000` (device mode), sets `devType = WPAD_DEV_INITIALIZING` and fires the extension callback; on the attached → detached edge it sets `WPAD_DEV_CORE` and re-sends the data-format report. A failed read is retried by `abortInitExtension`, up to 32 times in the R4Q builds.

## Report 0x21: the reply to a register read

[wpadProcessDataReport](../src/revolution/WPAD/WPADHIDParser_donor.c "[[wpadProcessDataReport]]") carries a nibble of error flags and a nibble of length-minus-one in byte 9, and a 16-bit register address in bytes 10..11; the payload follows from byte 12. It copies the payload into `wmReadDataPtr` at `addr - wmReadAddr`, and when the write reaches `wmReadAddr + wmReadLength` it runs the parser for the register that was read:

- calibration block (`0x00`, or `0x176C` on old firmware) → `getDevConfig`, which checksums the DPD and accelerometer settings and installs `acc_0g`/`acc_1g` and the dummy IR objects;
- `0x04A40000` (extension config) → `getExtConfig`, which decodes the extension ID/type and checksums its calibration;
- device mode → `getExtType`;
- the game-info block at `0x2A` and at `0x2A + sizeof(WPADMEMGameInfo)` → `getGameInfo`.

Then the pending `cmdBlkCallback` runs with `WPAD_CESUCCESS` or `WPAD_CETRANSFER` depending on whether a read error was reported.

## Report 0x22: ACK

`__a1_22_ack` reads the acknowledged report ID from byte 9 and the error code from byte 10 and maps them to `WPAD_CESUCCESS`/`WPAD_CETRANSFER`; the pending command callback fires only if the ack belongs to `lastReportId`.

## Reports 0x30..0x3F: extension data

Every data-type handler does the same four things: zero the current status buffer, fill the button word from bytes 7..8, set `err` to `WPAD_ERR_OK` only when the control block's `dataFormat` matches the format this report ID carries (otherwise the stored error is reported, which is how a format/write mismatch becomes visible to the application), and then decode its own fields — accelerometer words from the 10-bit packed bytes minus the `acc_0g` bias, Nunchuk/Classic sticks, triggers and buttons against the extension calibration, and the IR payload through `__parse_dpd_data` (standard and basic DPD formats). The Classic and Nunchuk handlers also copy the payload to `checkBuffer` and compare it with `checkInvalidData`, a 21-byte table of `0xFF`: an all-ones payload means the extension sent nothing usable, so the status is flagged `WPAD_ERR_CORRUPTED`.

*Evidence: read from `src/revolution/WPAD/WPADHIDParser_donor.c` — dispatch table and `WPADiHIDParser` (lines 76-78, 511-530), status bit fields and battery thresholds (532-592), extension attach/detach and the `abortInitExtension` retry (109-149, 594-645), the register-read reply and per-register parsers (686-789, 153-510), ACK (791-847), data-type handlers (928-1297, 1516-1983), corrupt-payload detection (80-103, 1222), `__parse_dpd_data` (848-917).*

## The game's own driver: report 0x35

Excite Truck ships its own WPAD driver (`src/revolution/WPAD/WPAD.c`, one copy per game version: `WPAD_2.c` … `WPAD_4.c`) whose report handlers are separate from the donor parser above. [decodeInputReport35](../src/revolution/WPAD/WPAD_4.c "[[decodeInputReport35]]") handles ID 0x35 — buttons, the remote's accelerometer and a 16-byte extension payload in one report:

- **Buttons and accelerometer**: bytes 1..2 form the button word masked with `0x9F1F`; bit 7 of byte 1 is the "extension disconnected" flag (control block +0x788); bytes 3..5 hold the 10-bit accelerometer values, the low 2 bits of each coming from byte 1/2, minus the per-channel zero-g bias at +0x7B4..0x7BA.
- **Error byte** (`buf[0x29]`): when `dataFormat` is one of {0, 1, 3, 4, 6, 7} the stored `status` is reported as-is, otherwise a non-zero status becomes `WPAD_ERR_INVALID` (-4); and if the decrypted extension payload equals `sExtDisconnectedPattern` while status is 0, the byte becomes `WPAD_ERR_CORRUPTED` (-7).
- **Extension payload**: bytes 6..21 are first copied to `gWPADRawExtScratch` (for the disconnected-pattern check), then decrypted in place by [WPADiDecode](../src/revolution/WPAD/WPADEncrypt_donor.c "[[WPADiDecode]]") (per-channel XOR table at +0x86C and additive table at +0x864, seed 0).
- **Decoding is gated by `extReportEnabled`** at +0x780 — report[3] bit 1 of the status report, set when the extension starts sending data ([WPADiDecodeExtStatus](../src/revolution/WPAD/WPAD_4.c "[[WPADiDecodeExtStatus]]")'s handler queues the calibration reads on the 0→1 edge). With `extType == 1` (Freestyle) the two stick bytes are clamped to [-128, 127] around captured centers; with `extType == 2` (Classic) one of three wire formats selected by `clReportFormat` at +0x802 is unpacked (6-bit sticks scaled to ±512, 8-bit sticks, or a simple 6-bit format), sticks clamped to [-1024, 1023] and triggers to ≥ 0 against the captured calibration centers in `extCalib`.
- **Calibration capture**: the flag at +0x851 (`calibCaptured`) is cleared when the connection opens; the first decoded report stores its stick centers / trigger zeros into `extCalib` before they are subtracted.
- The handler finishes by flipping `rxBufIndex` with interrupts disabled, like every other handler.

*Evidence: read from `src/revolution/WPAD/WPAD_4.c` — `decodeInputReport35` (matched, lines 6692-6958), the `extReportEnabled` edge in the status handler (6150-6182), `WPADiDecode` (7591); error codes in `include/revolution/WPAD/WPAD.h`.*

Facts about it:
- fact 14 (assembly, not reviewed): The HID parser is compiled per game version, never version-checked at runtime: R4QE01/R4QJ01 builds scale Classic Controller sticks to -0x200..0x1FF and expect 8 bytes in a report 0x32, all other builds use -0x400..0x3FF and 7 bytes.
