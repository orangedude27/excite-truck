# WUD Bluetooth init: importing paired devices from System Configuration

# WUD Bluetooth init: importing paired devices from System Configuration

The Wii U Docking (WUD) layer keeps its Bluetooth state in the control block `wudCB`
(0x1000 bytes). Offset 0x10 holds a small boot state machine run by
[wudBootFiber](../src/auto/text_80068D68.c "[[wudBootFiber]]") on a dedicated fiber stack:

- **State 1** — wait until System Configuration is ready (`SCCheckStatus() == 0`).
- **State 2** — call [wudPopulateDevInfo](../src/auto/text_80068D68.c "[[wudPopulateDevInfo]]"), which imports the paired-device list and
  returns 3.
- **State 3** — cancel the pending alarm at `wudCB + 0x690`, set `wudCB[0x688] = 1`,
  call `BTA_EnableBluetooth(wudBtEnableCallback)`, then move to state 4.

An OSSAlarm switches onto the fiber: [wudInitAlarm](../src/auto/text_80068D68.c "[[wudInitAlarm]]") -> `wudInitFiber` (init steps),
[wudBootAlarm](../src/auto/text_80068D68.c "[[wudBootAlarm]]") -> `wudBootFiber` (the machine above).

## The paired-device buffer format

[wudPopulateDevInfo](../src/auto/text_80068D68.c "[[wudPopulateDevInfo]]") reads the list through `SCGetBtDeviceInfoArray` into the
scratch buffer `gBtDeviceInfoArray` (cleared to 0x461 bytes first):

- byte 0: number of records (u8);
- then `count` records of stride 0x46: a 6-byte Bluetooth address (BD_ADDR) at
  record +1 and a 0x40-byte `SCDevInfo` config block at record +7.

For each record it takes a free device slot from [WUDiGetNewDevInfo](../src/auto/text_80068D68.c "[[WUDiGetNewDevInfo]]") (a
`WUDDevInfoSlot`, 0x60 bytes: `conf[0x40]`, `devAddr[6]`, `linkKey[16]`, handle,
subclass, appID, status, flags, `hhAttrMask`), copies the address and config in,
and marks it registered (`status = 1`, `flags[1] = 0`, `flags[2] = 2`). A device
whose config name matches the 0x13-byte string at `gWudStringTable + 0x37C` is
tagged as an HID device (`subclass = 2`, `hhAttrMask = 0x8074`, `appID = 3`);
each device is logged with the format strings at `gWudStringTable + 0x1CC` and
`+ 0x390`.

## Slot allocation

[WUDiGetNewDevInfo](../src/auto/text_80068D68.c "[[WUDiGetNewDevInfo]]") runs with interrupts disabled. If `wudCB[0x669]` is 0 (not
the SMP/new-device mode) it scans the 10 standard slots at a 0x60 stride from
`wudCB + 0x64`, taking the first whose `status` byte (slot +0x59, i.e.
`wudCB + 0xBD + i*0x60`) is 0; otherwise it returns the current new-device slot
pointed to by `*(void **)*(void ***)(wudCB + 0x18)`.

## Saving back

[wudSaveBtInfo](../src/auto/text_80068D68.c "[[wudSaveBtInfo]]") (substate at `wudCB[0x11]`, driven by a shutdown alarm) writes
the same `gBtDeviceInfoArray` buffer back to System Configuration with
`SCSetBtDeviceInfoArray` once SC is ready, flushing asynchronously
(`SCFlushAsync(wudFlushCallback)`) if the write fails.
