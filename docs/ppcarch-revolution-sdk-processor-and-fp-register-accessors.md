# PPCArch: Revolution SDK processor and FP register accessors

The unit `src/revolution/BASE/PPCArch.c` holds the Revolution SDK's thin wrappers for Broadway/Gekko CPU and floating-point registers. There is no C intrinsic for most of these instructions, so they stay hand-written CodeWarrior inline assembly (`asm` functions with `nofralloc`, no frame) permanently; the game code calls them like any SDK function.

**Pure-asm SPR/PPR accessors** (each is `nofralloc; <instruction> r3/val; blr`):
- [PPCMfmsr](../src/revolution/BASE/PPCArch.c "[[PPCMfmsr]]") / `PPCMtmsr` — read/write the Machine State Register.
- [PPCMfhid0](../src/revolution/BASE/PPCArch.c "[[PPCMfhid0]]") / `PPCMthid0` — HID0 (e.g. the speculation-disable bit used by [PPCDisableSpeculation](../src/revolution/BASE/PPCArch.c "[[PPCDisableSpeculation]]")).
- [PPCMfl2cr](../src/revolution/BASE/PPCArch.c "[[PPCMfl2cr]]") / `PPCMtl2cr` — Level-2 CR register.
- [PPCMtdec](../src/revolution/BASE/PPCArch.c "[[PPCMtdec]]") — write the Decrementer.
- `PPCMfhid2` / `PPCMthid2` — HID2 via SPR 0x398.
- [PPCMfwpar](../src/revolution/BASE/PPCArch.c "[[PPCMfwpar]]") / `PPCMtwpar` — the Watchdog and Processor (PPR) registers; [PPCMfwpar](../src/revolution/BASE/PPCArch.c "[[PPCMfwpar]]") issues a `sync` before `mfwpar` so the version read is ordered. It is the only wrapper called from game code here (`GXGetVtxDescv`), to fetch the CPU's PVR version.
- `PPCMtmmcr0`/`PPCMtmmcr1`, `PPCMtpmc1`–`PPCMtpmc4` — MMCR0/1 and the four PMCs.
- [PPCHalt](../src/revolution/BASE/PPCArch.c "[[PPCHalt]]") — `sync` then an infinite `nop; li r3, 0; b loop` stall (the SDK's halt).
- `PPCSync` — plain `sc` (system call).

**Mixed C/asm helpers:**
- [PPCMffpscr](../src/revolution/BASE/PPCArch.c "[[PPCMffpscr]]") — `mffs f31` stored to a `register u64` local; returns the low 32 bits of FPSCR.
- `PPCMtfpscr` — writes a 32-bit value back via the `PPC_MTFSF` macro (`mtfsf`).
- [PPCSetFpNonIEEEMode](../src/revolution/BASE/PPCArch.c "[[PPCSetFpNonIEEEMode]]") — `mtfsb1 29`, switches FP to non-IEEE mode (Broadway errata workaround).
- [PPCMthid4](../src/revolution/BASE/PPCArch.c "[[PPCMthid4]]") — sets HID4 but refuses to clear the H4A bit: it `OSReport`s a warning and force-sets it because of the Broadway errata.

For a PC port, all of these are no-ops or constant substitutions (PVR version query, FPSCR mode bits, HID bits); they exist only because the original ran on real hardware.
