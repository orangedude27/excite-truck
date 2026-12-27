# MetroTRK debug nub: EXI-window handshake and event delivery

# MetroTRK debug nub: EXI-window handshake and event delivery

The game carries the Revolution SDK's MetroTRK debugger stub in `src/auto/text_800301FC.c`.
It talks to a host debugger over the Wii's DBGIF EXI window (control/address/data/length at
`0xCD006C00`–`0xCD006C0C`) and delivers debug events through system interrupt 5.

## Bring-up: [TRKPostEvent](../src/auto/text_800301FC.c "[[TRKPostEvent]]")

`TRKPostEvent(event)` runs once (guarded by the started flag `lbl_8055D6A8`, which
[TRKConstructEvent](../src/auto/text_800301FC.c "[[TRKConstructEvent]]") clears to re-arm):

1. Registers the TRK version banner (`lbl_80558DD0`) with `OSRegisterVersion`.
2. Computes five handshake time spans from the SoC clock register `0x800000F8`:
   `ticks = (SYS_SPEED >> 2) / 125000`, and for each N in {31524, 42024, 42000, 63000, 3000}
   stores `hi = 0`, `lo = (ticks * N) / 8000` into the hi/lo pairs at `lbl_8055D6B0`–`lbl_8055D6D4`.
3. Resets the DBGIF window: clears control bits `0x15` (request, TC, enable), zeroes
   address/length, then re-enables with bit `0x20`.
4. If the nub is not live (control bit 6 clear): clears bit 6, disables interrupts, runs
   [TRKInitializeNub](../src/auto/text_800301FC.c "[[TRKInitializeNub]]"), sets control bit `0x40`, restores interrupts.
5. Records the event to run (`sPendingEvent = lbl_8055D6DC`, clearing the callback
   `trkEventCallback`), installs [TRKGetNextEvent](../src/auto/text_800301FC.c "[[TRKGetNextEvent]]") as interrupt handler 5 and unmasks
   `0x04000000` (SI5).

## Handshake: [TRKInitializeNub](../src/auto/text_800301FC.c "[[TRKInitializeNub]]") (open, draft in file)

Toggles control bits 0/1 of the DBGIF window and polls the data register (masking bit 31)
until it changes twice — the host acknowledges. It times the exchange with `OSGetTime`,
compares the elapsed span against the measured windows (`lbl_8055D6B0`–`lbl_8055D6D4`),
picks a wait duration (42000-span → `lbl_8055D6C0/C4`, 63000-span → `lbl_8055D6B8/BC`)
and busy-waits until the deadline.

## Event delivery: [TRKGetNextEvent](../src/auto/text_800301FC.c "[[TRKGetNextEvent]]")

The SI5 handler: masks some `0xCC00500A` bits, runs on a scratch `OSContext`
(`0x2D0` bytes on the stack), and if a callback (`trkEventCallback`) is set and not already
running (re-entrancy flag `lbl_8055D6AC`): when `sPendingEvent != 0` it goes through the
stub at `0x8003027C` (currently named `TRKInitializeEventQueue`, best attempt score 1433 —
target asm is a stack-switch call stub using `mtlr r31`/`blrl` that plain C cannot emit,
and the name is likely wrong); otherwise it calls the callback directly. It then restores
the previous context.

Matched: `TRKPostEvent`, `TRKConstructEvent`, `TRKGetNextEvent`. Open: the `0x8003027C`
stub, `TRKInitializeNub` (hand-written goto-loop draft in the file, 113 insns).
