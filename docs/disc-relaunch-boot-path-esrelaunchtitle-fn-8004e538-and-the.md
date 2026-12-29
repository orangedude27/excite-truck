# Disc relaunch boot path: __ESRelaunchTitle, fn_8004E538 and the hand-off to the next image

# Disc relaunch boot path

How the game restarts itself (or launches a title) from the disc: it re-reads the bootstrap partition
header into memory, optionally loads a whole new image, builds a new `OSExecParams` block and finally
branches into the new entry point without returning. Written from the emitted code of
`src/auto/text_8004DC08.c`, whose four largest entries (`fn_8004E538`, `fn_8004DDFC`, `__OSLaunchMenu`,
`fn_8004DD88`) are still unmatched, so read this as assembly-level description rather than recovered
source.

## 1. `__ESRelaunchTitle` — relaunch through /dev/es

[\_\_ESRelaunchTitle](../src/auto/text_8004DC08.c "[[__ESRelaunchTitle]]") is the small, self-contained route: `IOS_Open` of `/dev/es`, get the running
title id with `IOS_Ioctlv(fd, 0x20, 0, 1, ...)` into a `u64`, read the single ticket view with
`_ES_GetTicketViews` (once to query the count, once to fetch into a 0xD8-byte buffer), then
`_ES_LaunchTitle`. On success it spins forever, because control never comes back.

## 2. `fn_8004E538` — the disc-relaunch state machine

[\_\_OSBootDolInternal](../src/auto/text_8004DC08.c "[[__OSBootDolInternal]]") takes seven words of boot arguments and does the following, in order:

1. Disable interrupts and allocate the 0x1C-byte parameter block from the MEM1 arena
   (`OSAllocFromMEM1ArenaLo(0x1C, 1)`): word 0 is 1, word 1 is `arg1`, words 3–5 are `arg2`–`arg4`.
   When `arg4 == 0` it also allocates 0x2000 bytes and fills it with [PackArgs](../src/auto/text_8004DC08.c "[[PackArgs]]") `(buf, arg5, arg6)`,
   storing the pointer in word 6 — the argv-style argument block the next image will read.
2. Bring up the drive: `DVDInit`, `DVDSetAutoInvalidation(1)`, `DVDResume`.
3. Wait for the audio DSP: clear `AXDspInitDone`, register [\_\_AXDSPInitCallback\_8004DDC4](../src/auto/text_8004DC08.c "[[__AXDSPInitCallback_8004DDC4]]") through
   `__DVDPrepareResetAsync`, mask/unmask interrupt bit 0x10, enable interrupts and spin until
   `AXDspInitDone == 1`. The callback's only job is to store 1 into that flag.
4. [fn\_8004DDFC](../src/auto/text_8004DC08.c "[[fn_8004DDFC]]") — read the disc id, the partition info (unencrypted read at sector 0x10000), the
   partition entry table and the ticket views/TMD through the async `DVDLow*` calls, each one posted
   with [asyncLaunchResultCallback](../src/auto/text_8004DC08.c "[[asyncLaunchResultCallback]]") and polled through the volatile word it publishes; any error is
   reported with `OSReport` and turns into `__OSLaunchMenu()`.
5. Read the bootstrap partition header: `BootGetPartOffsetC` yields the partition offset (cached in
   `lbl_8055DA28`; otherwise it reads 0x40 bytes at `*(s32 *)0x800030F4 >> 2` and uses the word at
   +0x38, falling back to 0x910), then 0x20 bytes of header are read into the arena and the first
   body chunk to `0x81200000` (`(hdr[5] + 0x1F) & ~0x1F` bytes), followed by `ICInvalidateRange`.
6. Compare the header's first 10 bytes with the string at `lbl_803049E4` and branch:

   * **different image** — `hdr[4]` is a function pointer taking three out pointers
     (`&sp8, &spC, &sp10`): a "publish callbacks" routine. `sp8(OSReport)` installs the reporter,
     `spC(&ptr, &len, &offset)` iterates the files to load (`BootReadAbsC` per chunk) and `sp10()`
     returns the entry point. This arm reuses the boot arguments (adding the partition-relative
     offset when `arg0` is `0xFFFF`), copies the parameter block to a fresh arena allocation, stores
     that pointer at `0x800030F0`, lowers the arena to it, writes 7 to the hardware register at
     `0xCC003024`, disables interrupts and calls [fn\_8004DD88](../src/auto/text_8004DC08.c "[[fn_8004DD88]]") with the entry point.
   * **same image** — it writes `arg2`/`arg3` to `0x812FDFF0`/`0x812FDFEC`, sets the relaunch flag
     byte `0x800030E2 = 1`, loads the module to `0x81330000`, invalidates that range, disables
     interrupts, calls `ICFlashInvalidate()` and then [fn\_8004DD88](../src/auto/text_8004DC08.c "[[fn_8004DD88]]") with `0x81330000`.

## 3. `fn_8004DD88` — the last instruction sequence

[fn\_8004DD88](../src/auto/text_8004DC08.c "[[fn_8004DD88]]") is the final hand-off: `ICFlashInvalidate()`, `__sync()`, `__isync()` and a call to the
entry point it was given. It never returns, which is why both callers stop right after it.

## 4. How the next image receives the arguments

`0x800030F0` is the pointer slot that [\_\_OSGetExecParams](../src/auto/text_8004DC08.c "[[__OSGetExecParams]]") reads: it copies the 0x1C-byte block from
`*0x800030F0` into the caller's `OSExecParams` when the pointer looks like RAM (`>= 0x80000000`), and
zeroes word 0 when there is none. So the parameter block built in step 1, republished right before the
jump, is exactly the structure the freshly loaded image finds on startup.
