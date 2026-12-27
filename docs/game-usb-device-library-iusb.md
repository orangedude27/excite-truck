# Game USB device library (IUSB)

# Game USB device library (IUSB)

The game carries a small USB library on top of the IOS IPC layer. Its source lives in
`src/revolution/USB/usb.c` (the game's own unit) and the SDK-style donor reconstruction
`src/revolution/USB/usb_donor.c`; the auto-generated game units embed their own
spelled-out copies of the same code and call [IUSB\_OpenLib](../src/auto/text_80099E54.c "[[IUSB_OpenLib]]") during peripheral setup.

## Initialization

[IUSB\_OpenLib](../src/auto/text_80099E54.c "[[IUSB_OpenLib]]") disables interrupts, carves `USB_HEAP_SIZE` (0x1000, 0x4000 in
VERSION_R4QK01) off the front of the shared IPC buffer arena
(`IPCGetBufferLo`/`IPCGetBufferHi`, arena end moved with `IPCSetBufferLo`) and
`iosCreateHeap`s it, remembering the heap id; the library's close entry is a no-op.
Device lookup is synchronous: [IUSB\_OpenDeviceIds](../src/revolution/USB/usb_donor.c "[[IUSB_OpenDeviceIds]]") builds the path
`"/dev/usb/<interface>/<vid>/<pid>"` in a command block and calls `IOS_Open`.

## Command blocks and the async callback

Every async entry point allocates a `USBCommandBlock` (0x40-byte header: callback,
callback arg, a `clean[8]` list of temporaries to free plus `nclean`, then a union of
the device path or a `{buffer, length}` message) from that heap and hands it to
`IOS_IoctlvAsync` with the shared completion callback (`_intBlkCtrlCb`, or
`_intrBlkCtrlIsoCb` in R4QK01, which also gets an ISO callback). The `nclean` value
doubles as the message kind: CLOSEDEVICE=0, BULKMSG=3, CTRLMSG=7 (R4QK01 adds
MSG2=2/MSG4=4); the callback validates it, frees the `clean[]` entries, then runs the
user callback (R4QK01: the 3-argument ISO variant) and frees the block. If the async
submit itself fails, the caller frees the block immediately.

## Transfers

- **Control messages** (`__CtrlMsgInt`, ioctl 0): six input vectors — bmRequestType,
  bmRequest, wValue, wIndex, wLength (the three 16-bit fields byte-swapped), plus one
  unknown zero byte — and one output vector for the data buffer, which must be
  32-byte aligned.
- **Bulk/interrupt** (`__IntrBlkMsgInt`, ioctls 1/2): input vectors for endpoint (u8)
  and length (u16), output vector for the buffer. R4QK01 routes transfers over
  0xFFFF to `__LongBlkMsgInt` (ioctl 10) which carries a u32 length instead.

Readers `DCInvalidateRange` the buffer, writers `DCFlushRange` it; all vector and
work-buffer allocations are 32-byte-rounded and flushed before the ioctl. The public
API is the `IUSB_*` set in `include/revolution/USB/usb.h`
([IUSB\_ReadIntrMsgAsync](../src/revolution/USB/usb_donor.c "[[IUSB_ReadIntrMsgAsync]]"), [IUSB\_ReadBlkMsgAsync](../src/revolution/USB/usb_donor.c "[[IUSB_ReadBlkMsgAsync]]"), [IUSB\_WriteBlkMsgAsync](../src/revolution/USB/usb_donor.c "[[IUSB_WriteBlkMsgAsync]]"),
[IUSB\_WriteCtrlMsgAsync](../src/revolution/USB/usb_donor.c "[[IUSB_WriteCtrlMsgAsync]]"), [IUSB\_CloseDeviceAsync](../src/revolution/USB/usb_donor.c "[[IUSB_CloseDeviceAsync]]")).
