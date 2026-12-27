# GX FIFOs: CPU and GP geometry pipelines and the sc barrier

The Revolution SDK's GX layer drives the graphics pipeline through two DMA-style FIFOs described by `__GXFifoObj` descriptors (base, top, count, rdPtr, wrPtr, hi/lo watermarks): a **CPU FIFO** (the PI interface the game writes command streams into) and a **GP FIFO** (the geometry pipeline's own buffer).

- [\_\_GXFifoInit](../src/revolution/GX/GXFifo.c "[[__GXFifoInit]]") installs the CP interrupt handler (`GXCPInterruptHandler` on `__OS_INTERRUPT_PI_CP`), remembers the current thread, and zeroes both descriptors with their `Ready` flags clear.
- [GXSetGPFifo](../src/revolution/GX/GXFifo.c "[[GXSetGPFifo]]") points the GP pipeline at a geometry FIFO: with interrupts and FIFO reads off, it copies the descriptor into `GPFifo` and programs the CP FIFO registers (base/top/count/wrPtr/rdPtr/watermarks, each as low and high 16-bit halves via `GX_SET_CP_REG`), then links the CPU and GP FIFOs when `CPGPLinkCheck()` says both describe the same buffer. A NULL fifo disables and unlinks the GP FIFO.
- [GXSetCPUFifo](../src/revolution/GX/GXFifo.c "[[GXSetCPUFifo]]") is the CPU-side twin: it programs the PI registers (`GX_SET_PI_REG` 3/4/5) from `CPUFifo` and links/unlinks the CPU FIFO to the GP one.
- [\_\_GXCleanGPFifo](../src/revolution/GX/GXFifo.c "[[__GXCleanGPFifo]]") drains the GP FIFO: rdPtr is set to wrPtr and count to 0 in both the descriptor and the CP regs, the CPU FIFO is re-synced when linked, then break-point/overflow state and FIFO reads are restored.
- [GXGetFifoPtrs](../src/revolution/GX/GXFifo.c "[[GXGetFifoPtrs]]") reads a descriptor's rdPtr/wrPtr back out.

Every one of these ends its register programming with [PPCSync](../src/revolution/BASE/PPCArch.c "[[PPCSync]]") — an `asm` wrapper around the PowerPC `sc` (system call) instruction at 0x80033F2C. On Broadway/Gekko the GX code uses `sc` with event 0xCC010000 as a context-synchronising barrier so the CPU's writes to the FIFO registers are visible to the graphics hardware before the next command is issued; see also `PPCHalt`, which spins on `sync` instead.

The draw-sync APIs ([GXSetDrawSync](../src/auto/text_80040734.c "[[GXSetDrawSync]]") and friends) ride on the same mechanism: a sync object is signalled through the CP interrupt handler when the FIFO reaches the programmed point.
