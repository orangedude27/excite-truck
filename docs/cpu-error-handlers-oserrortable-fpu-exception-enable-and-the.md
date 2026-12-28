# CPU error handlers: __OSErrorTable, FPU-exception enable and the unhandled-exception dump

The game's runtime exception surface lives in one small SDK unit (`main/revolution/OS/OSError`, 5/5 matched). It is what a port needs to reproduce to keep the game's failure behaviour: panic text on the debug console, a per-exception handler table, and the floating-point-exception handover protocol.

## The handler table

`__OSErrorTable[OS_ERR_MAX]` holds one `OSErrorHandler` per `OSErrorType` (DSI, ISI, alignment, program, FP unavailable, decrementer, protection). [OSSetErrorHandler](../src/revolution/OS/OSError.c "[[OSSetErrorHandler]]") writes an entry and returns the previous handler, so callers can chain.

The `OS_ERR_FP_EXCEPTION` entry is special, because "is an FP-exception handler installed?" is what turns floating-point exception reporting on or off for the whole system. Installing or removing it (with interrupts disabled) walks the active thread list (`OS_THREAD_QUEUE.head`, following `nextActive`) and rewrites every thread's saved context:

* install: `srr1 |= MSR_FE0|MSR_FE1`, and `fpscr |= __OSFpscrEnableBits & FPSCR_ENABLE`, `fpscr &= FPSCR_KEEP`. A thread that owns no FPU state yet (`OS_CONTEXT_STATE_FP_SAVED` clear) is marked as owning it, all 32 `fprs` and `psfs` are filled with all-ones QNaNs and its `fpscr` is set to `FPSCR_NI`, so the thread's first floating-point instruction raises an invalid operation.
* remove: the same bits are cleared.

`__OSFpscrEnableBits` is initialised to every FPSCR exception enable (`VE|OE|UE|ZE|XE`). FPSCR itself can only be touched with the FPU turned on, so the function reads `PPCMfmsr()`, sets `MSR_FP`, edits FPSCR, and finally writes `fpscr & FPSCR_KEEP` back with `PPCMtfpscr` and restores MSR before `OSRestoreInterrupts`.

## The unhandled-exception path

[\_\_OSUnhandledException](../src/revolution/OS/OSError.c "[[__OSUnhandledException]]") is the last resort reached from the default exception handler with the exception's `OSErrorType`, the saved `OSContext`, and the DSISR/DAR that describe the fault. It takes the time base first, then:

1. **Not restartable.** Without `MSR[RI]` in the saved `srr1` the interrupted state cannot be resumed, so it reports `Non-recoverable Exception %d` and falls through to the dump.
2. **Program exception that needs the FPU.** If the trapping instruction uses the FPU (SRR1 bit 11, `SRR1_FP_UNAVAILABLE`) while the thread does not own it, and an FP-exception handler is installed, the fault is re-dispatched as `OS_ERR_FP_EXCEPTION`: the FPU is enabled long enough to save the current FPU context and to clear the exception bits of FPSCR (`fpscr & FPSCR_KEEP`). If the faulting thread is the FPU owner the handler runs with the scheduler disabled, then `MSR[FP]` is cleared, `OS_CURRENT_FPU_CONTEXT` is cleared, the saved `fpscr` is trimmed and the scheduler resumed; otherwise the context just loses `MSR[FP]`. Either way the thread continues with `OSLoadContext`.
3. **A handler is installed.** It runs with the scheduler disabled and then `__OSReschedule` + `OSLoadContext` take over. A decrementer exception simply resumes the thread.

If no handler claims the exception, everything known about it is printed and the machine halts: `OSDumpContext(ctx)`, DSISR/DAR, the time base, then one message chosen by exception type (the faulting address from `srr0` and the data address from DAR for DSI/ISI/alignment/program). For `OS_ERR_PROTECTION` it also prints the AI, ARAM and DI DMA addresses straight out of `DSP_HW_REGS` and `DI_HW_REGS`, then the last interrupt number/SRR0/time base, and finally `PPCHalt()`.

## Panics and logging

[OSPanic](../src/revolution/OS/OSError.c "[[OSPanic]]") is the assertion / `NW4HBMPanicMessage` sink: it disables interrupts, prints the message plus ` in "<file>" on line <n>.`, walks the stack back chain for up to 16 frames (`Address / Back Chain / LR Save`) and halts. Both [OSReport](../src/revolution/OS/OSError.c "[[OSReport]]") (weak, variadic) and [OSPanic](../src/revolution/OS/OSError.c "[[OSPanic]]") print through MSL's `vprintf`; [\_\_VprintfThunk](../src/revolution/OS/OSError.c "[[__VprintfThunk]]") exposes that same C-linkage `vprintf` to the C++ units that log through it.

All of the above is read from src/revolution/OS/OSError.c: the two globals and the `SRR1_FP_UNAVAILABLE` mask at lines 10-13, `OSSetErrorHandler`'s thread walk at 64-126, `__OSUnhandledException` at 128-242 and `OSPanic`'s back-chain dump at 30-49.
