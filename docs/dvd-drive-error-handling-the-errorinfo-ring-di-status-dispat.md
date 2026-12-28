# DVD drive error handling: the __ErrorInfo ring, DI status dispatch and the retry/motor/cover paths

# DVD drive error handling

The SDK drive layer in the bulk `0x80034194` auto unit has one shape repeated in almost every
callback: *record the DI status in the error log, then dispatch on it*. This page describes that
ring plus the retry/reset/motor/cover paths hanging off it, so a port can replace them with
something simpler without losing behaviour.

Most of the functions named below are still NonMatching in the bulk unit (their bodies sit in
`src/auto/text_80034194.c`, and copies live in the neighbouring auto dumps). Where the same code
is already matched under its real SDK name it is linked here: the bulk unit's `fn_80035C64` and
`fn_80035C78` are [cbForStoreErrorCode1](../src/revolution/DVD/dvd_donor_2.c "[[cbForStoreErrorCode1]]") and [cbForStoreErrorCode2](../src/revolution/DVD/dvd_donor_2.c "[[cbForStoreErrorCode2]]") (identical addresses
`0x80035C64`/`0x80035C78`), the store itself is [\_\_DVDStoreErrorCode](../src/auto/text_80039F3C.c "[[__DVDStoreErrorCode]]") and the fatal handler is
[\_\_DVDHandleFatalCommandResult](../src/auto/text_80034194.c "[[__DVDHandleFatalCommandResult]]").

## The error-log ring (`__ErrorInfo`)

`__ErrorInfo` is a 5-entry ring of 0x14-byte records followed by one extra status word. The
index is a global (`errorLogCount`). Two idioms recur everywhere:

* **Patch the status of the most recent command.** If the index is 0 write
  `__ErrorInfo + 0x78`, otherwise write `__ErrorInfo + index*0x14 + 0x14`. Both spellings address
  the same word: record *i* starts at `0x14 + i*0x14`, so `0x78` is the word just past the fifth
  record ("no record yet"). Seen in `__DVDHandleError`, `fn_80035E6C`, `__DVDHandleDriveError`,
  `fn_80035DA8`, `fn_80036550`, `handleDvdPartitionStatusReset`, `__DVDRecordStatusEvent`.
* **Start a new record.** With interrupts disabled: wrap the index to 0 when it is >= 5, store the
  command/error code and two parameters at `index*0x14 + {0x1C, 0x20, 0x24}`, store `OSGetTick()`
  at `+0x2C`, then increment the index. So a record is
  `{status, command, param0, param1, tick}`, where the status is written by the low-level
  callback and the rest by whoever queued the command.

Every update disables interrupts and restores them afterwards, which is what makes the log safe
to touch from a callback/ISR context.

## The common DI-status dispatch

`__DVDHandleError`, `__DVDHandleDriveError`, `__DVDHandleMotorError`,
`__DVDHandleCommandStatus`, `fn_80036D24`, `handleDvdPartitionStatus`,
`handleDvdPartitionStatusReset` and `__DVDRecordStatusEvent` all begin with the same chain:

| status | action |
|---|---|
| `0x10` | [\_\_DVDStoreErrorCode](../src/auto/text_80039F3C.c "[[__DVDStoreErrorCode]]")(0x1234568, [cbForStoreErrorCode2](../src/revolution/DVD/dvd_donor_2.c "[[cbForStoreErrorCode2]]")) — write the NAND error report |
| `0x20` | [\_\_DVDStoreErrorCode](../src/auto/text_80039F3C.c "[[__DVDStoreErrorCode]]")(0x1234569, [cbForStoreErrorCode2](../src/revolution/DVD/dvd_donor_2.c "[[cbForStoreErrorCode2]]")) |
| bit 0 set | the command failed: cancel / retry / reset path |
| otherwise | [logErrorInfo](../src/auto/text_80034194.c "[[logErrorInfo]]")(0x27, 0, 0) then queue a full drive reset (`fn_8003B218(fn_80035E6C)`) |

The store callbacks re-arm the drive: [cbForStoreErrorCode1](../src/revolution/DVD/dvd_donor_2.c "[[cbForStoreErrorCode1]]") issues
`DVDLowRawReadAsync(0, 0, __DVDHandleFatalCommandResult)`, while [cbForStoreErrorCode2](../src/revolution/DVD/dvd_donor_2.c "[[cbForStoreErrorCode2]]") first
clears the pending command and command queue (`fn_8003B380(0)`, `fn_8003B38C(...)`) and then
clears the "retried without a reset" and "target drive state" flags.

## Retry policy (`fn_80035CB4`)

The DI error code's low 24 bits are classified into 0 = ignore, 1 = clear/recover, 2 = retry,
3 = fatal. The occurrence counter is reset to 0 by every successful callback, so it counts
*consecutive* failures:

* `0x20400` → 1 directly.
* `0x62800`, `0x23A00`, `0x53000`, `0xB5A01` → 0 (benign for this media/drive).
* `0x52000` → 0 when the executing command is `0x25`, or when the platform error callback is
  `fn_80037A8C` (the variant installed for one drive firmware).
* First failure of a *new* code → 2; second failure of the *same* code → 1; after that `0x31100`
  and any failure while command 5 runs → 2, everything else → 3.

Callers map the category to a recovery: 1 → [\_\_DVDStoreErrorCode](../src/auto/text_80039F3C.c "[[__DVDStoreErrorCode]]") + [cbForStoreErrorCode1](../src/revolution/DVD/dvd_donor_2.c "[[cbForStoreErrorCode1]]");
2 → re-read the raw status through `fn_80035DA8`; 3 → report the wrong disk ID
(`logErrorInfo(2, ...)` + `DVDLowSeekAsync`) or hand the block to the platform error callback in
`lbl_8055D8CC`; anything else falls through to the motor/cover table.

## Motor, cover and no-disk categories

The top byte of the DI status selects the drive-state recovery (`fn_80035E6C` and the inlined
helpers `HandleErrorCategory` / `StartMotorAlarm`):

| top byte | meaning | block state | follow-up |
|---|---|---|---|
| `0x01000000` | motor stopped | 5 | arm the 100 ms periodic cover/motor alarm |
| `0x02000000` | cover opened | 3 | `fn_8003773C` (cover-closed state entry) |
| `0x03000000` | no disk | 4 | arm the periodic alarm |
| `0x00053000` | motor error | — | `logErrorInfo(0x10,0,0)` + `DVDLowRawReadAsync(0,0,__DVDHandleMotorError)` |
| other | fatal | — | write the NAND report, re-arm |

The periodic alarm is `OSCreateAlarm` on a static `OSAlarm` plus
`OSSetPeriodicAlarm(0x10624DD3, 0, OSGetTick(), (busClock/4/1000)*100, fn_8003801C)`, a 100 ms
period derived from the bus clock at `0x800000F8`. It is armed only when neither the "armed" flag
nor the "waiting on cover interrupt" word is already set, so one poll serves both the motor-stop
delay and the disk-error/cover polling.

## Disk identity check (`fn_8003684C`)

After a cover-close/insert event the drive re-reads the disk and this layer compares IDs:
`DVDCompareDiskID(idBase + 0x80, block->diskID)` in mode 3, `memcmp(idBase + 0x80,
IDShouldBe, 0x20)` otherwise. On a match it copies the new ID into `IDShouldBe`, sets the block
state to 1, invalidates the 0x20-byte DMA buffer and re-reads 0x20 bytes at `idBase + 0xA0` from
physical offset `0x10000` with `DVDLowUnencryptedReadAsync(..., __DVDHandleCommandStatus)`. A
mismatch logs `(0x10, 0, 0)` and goes to the motor path. [onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]") is the
matching callback on the header read that precedes this check.

## Reset plumbing

* [\_\_DVDHandleFatalCommandResult](../src/auto/text_80034194.c "[[__DVDHandleFatalCommandResult]]") marks the executing block `DVD_STATE_FATAL`; the `0x10`/`0x20`
  statuses go to the NAND report, otherwise it prints the fatal message, raises the global fatal
  flag, completes the block with `DVD_RESULT_FATAL_ERROR`, runs a waiting cancel callback and
  restarts the queue.
* `__DVDHandleDriveError` clears the error counter, remembers when a command may be retried
  *without* a drive reset (commands 4, 5, 13, 15, 33, 34, 37), and otherwise completes an
  in-flight cancel with `DVD_RESULT_CANCELED` or marks the block `DVD_STATE_DISK_ERROR` and arms
  the periodic poll.
* `fn_800379A8` records `__OSGetSystemTime()` and arms a 100 ms one-shot `OSSetAlarm` whose
  handler is `DVDInitErrorPath`.
* `DVDInitErrorPath` branches on the boot code word `*(u16 *)0x800030E6 == 0x8003` (drive/firmware
  variant — guessed meaning) and installs either the `fn_80037A8C` +
  `fn_8003B69C(0x20000, __DVDRecordStatusEvent)` path or the `fn_80037CEC` +
  `DVDLowAsyncIoctl` path, then fetches the drive's own error info.
* Queue and cancel bookkeeping is shared with the matched code: [\_\_DVDPopWaitingQueue](../src/revolution/DVD/dvdqueue.c "[[__DVDPopWaitingQueue]]"),
  [DVDCancel](../src/auto/text_80039424.c "[[DVDCancel]]") and [\_\_DVDPrepareReset](../src/revolution/DVD/dvd_donor.c "[[__DVDPrepareReset]]") drive the same `ExecutingBlock` / `Canceling` state
  machine that the error handlers cut into. [DVDInit](../src/auto/text_80034194.c "[[DVDInit]]") installs it at boot, and
  [\_\_DVDGetCoverStatus](../src/revolution/DVD/dvd_donor.c "[[__DVDGetCoverStatus]]") / [\_\_DVDTestAlarm](../src/revolution/DVD/dvd_donor.c "[[__DVDTestAlarm]]") expose the cover state and the timeout alarm to the
  rest of the SDK.

## Porting notes

The subsystem exists to survive a failing optical drive on real hardware: retry counters, NAND
error reports, a 100 ms poll that spins the motor down and watches the cover, and a fatal flag
that poisons the command queue. A native port with no optical drive can stub the report store
([\_\_DVDStoreErrorCode](../src/auto/text_80039F3C.c "[[__DVDStoreErrorCode]]") and its callbacks), the periodic alarm and the disk-ID comparison, while
keeping the queue/state transitions so blocked command callbacks still complete with the same
result codes (`DVD_RESULT_GOOD`, `DVD_RESULT_CANCELED`, `DVD_RESULT_FATAL_ERROR`).
