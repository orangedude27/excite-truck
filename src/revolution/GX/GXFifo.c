#include <revolution/gx.h>

#include <revolution/base/PPCArch.h>
#include <revolution/os.h>

#include <string.h>

static GXBool CPGPLinked;

static OSThread* __GXCurrentThread;
static BOOL GXOverflowSuspendInProgress;

static GXBreakPtCallback BreakPointCB;

__GXFifoObj CPUFifo;
__GXFifoObj GPFifo;

void* __GXCurrentBP;
u32 __GXOverflowCount;
extern u32 __GXBreakPtAddress;

static GXBool GPFifoReady;
static GXBool CPUFifoReady;

// Clear the CP FIFO high/low watermark interrupt flags (cpClr bits 0/1).
static void __GXWriteFifoIntReset(u8 hiWatermarkClr, u8 loWatermarkClr)
{
    SET_REG_FIELD(__GXData->cpClr, 1, 0, hiWatermarkClr);
    SET_REG_FIELD(__GXData->cpClr, 1, 1, loWatermarkClr);
    GX_SET_CP_REG(2, __GXData->cpClr);
}

// Enable/disable the FIFO overflow (hiWatermarkEn, cpEnable bit 2) and underflow
// (loWatermarkEn, bit 3) interrupts.
static void __GXWriteFifoIntEnable(u8 hiWatermarkEn, u8 loWatermarkEn)
{
    SET_REG_FIELD(__GXData->cpEnable, 1, 2, hiWatermarkEn);
    SET_REG_FIELD(__GXData->cpEnable, 1, 3, loWatermarkEn);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

// Enable/disable the CPU-GP FIFO link (cpEnable bit 4).
static void __GXFifoLink(u8 en)
{
    SET_REG_FIELD(__GXData->cpEnable, 1, 4, (en != 0) ? 1 : 0);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

// Enable CP FIFO reads (cpEnable bit 0).
static void __GXFifoReadEnable()
{
    SET_REG_FIELD(__GXData->cpEnable, 1, 0, 1);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

// Disable CP FIFO reads (cpEnable bit 0).
static void __GXFifoReadDisable()
{
    SET_REG_FIELD(__GXData->cpEnable, 1, 0, 0);
    GX_SET_CP_REG(1, __GXData->cpEnable);
}

// FIFO overflow interrupt: count it, mask overflow interrupts, clear the hi
// watermark flag and suspend the thread that filled the FIFO.
static void GXOverflowHandler(__OSInterrupt interrupt, OSContext* context)
{
    __GXOverflowCount++;
    __GXWriteFifoIntEnable(0, 1);
    __GXWriteFifoIntReset(1, 0);
    GXOverflowSuspendInProgress = TRUE;

    OSSuspendThread(__GXCurrentThread);
}

// FIFO underflow interrupt: resume the suspended thread, clear both watermark
// flags and re-enable the underflow interrupt.
static void GXUnderflowHandler(s16 interrupt, OSContext* context)
{
    OSResumeThread(__GXCurrentThread);
    GXOverflowSuspendInProgress = FALSE;
    __GXWriteFifoIntReset(1, 1);
    __GXWriteFifoIntEnable(1, 0);
}

// CP break-point interrupt: disable break-point interrupts, then call the user
// callback on a clean OS context.
static void GXBreakPointHandler(__OSInterrupt interrupt, OSContext* context)
{
    OSContext exceptionContext;

    SET_REG_FIELD(__GXData->cpEnable, 1, 5, 0);
    GX_SET_CP_REG(1, __GXData->cpEnable);
    if (BreakPointCB != NULL)
    {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        BreakPointCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

// CP interrupt entry: latch cpStatus and dispatch underflow, overflow and
// break-point handlers per the cpEnable/cpStatus bits.
void GXCPInterruptHandler(__OSInterrupt interrupt, OSContext* context)
{
    __GXData->cpStatus = GX_GET_CP_REG(0);
    if (GET_REG_FIELD(__GXData->cpEnable, 1, 3) && GET_REG_FIELD(__GXData->cpStatus, 1, 1))
    {
        GXUnderflowHandler(interrupt, context);
    }
    if (GET_REG_FIELD(__GXData->cpEnable, 1, 2) && GET_REG_FIELD(__GXData->cpStatus, 1, 0))
    {
        GXOverflowHandler(interrupt, context);
    }
    if (GET_REG_FIELD(__GXData->cpEnable, 1, 5) && GET_REG_FIELD(__GXData->cpStatus, 1, 4))
    {
        GXBreakPointHandler(interrupt, context);
    }
}

// Initialize a FIFO descriptor over [base, base+size): set its limits to the
// default watermarks (size-16K hi, half size lo) and its pointers to base.
void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size)
{
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;

    realFifo->base = base;
    realFifo->top = (void*)((u32)base + size - 4);
    realFifo->size = size;
    realFifo->count = 0;

    GXInitFifoLimits(fifo, size - (16 * 1024), OSRoundDown32B(size / 2));
    GXInitFifoPtrs(fifo, base, base);
}

// Set a FIFO's read/write pointers (interrupts off) and recompute its pending
// byte count, wrapping around the buffer size when needed.
void GXInitFifoPtrs(GXFifoObj* fifo, void* readPtr, void* writePtr)
{
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    BOOL enabled = OSDisableInterrupts();

    realFifo->rdPtr = readPtr;
    realFifo->wrPtr = writePtr;
    realFifo->count = (u8*)writePtr - (u8*)readPtr;
    if (realFifo->count < 0)
    {
        realFifo->count += realFifo->size;
    }

    OSRestoreInterrupts(enabled);
}

// Set a FIFO's high and low watermark values.
void GXInitFifoLimits(GXFifoObj* fifo, u32 hiWatermark, u32 loWatermark)
{
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;

    realFifo->hiWatermark = hiWatermark;
    realFifo->loWatermark = loWatermark;
}

/* Check that the CPU and GP FIFOs are linked: same base/top (and watermarks)
 * means they share one FIFO, otherwise report the two ranges when they overlap. */
GXBool CPGPLinkCheck()
{
    u32 check = 0;
    s32 range1, range2, overlap;

    if (!CPUFifoReady || !GPFifoReady)
    {
        return GX_FALSE;
    }

    if (CPUFifo.base == GPFifo.base)
    {
        check++;
    }

    if (CPUFifo.top == GPFifo.top)
    {
        check++;
    }

    if (check == 2)
    {
        if (CPUFifo.hiWatermark == GPFifo.hiWatermark)
        {
            check++;
        }

        if (CPUFifo.loWatermark == GPFifo.loWatermark)
        {
            check++;
        }

        return GX_TRUE;
    }

    range1 = (s32)((u8*)CPUFifo.top - (u8*)GPFifo.base);
    range2 = (s32)((u8*)GPFifo.top - (u8*)CPUFifo.base);
    overlap = ((range1 > 0) && (range2 > 0) || (range1 < 0 && (range2 < 0)));

    if (overlap)
    {
        OSReport("CPUFifo: %08X - %08X\n", (u32)CPUFifo.base, (u32)CPUFifo.top);
        OSReport("GP Fifo: %08X - %08X\n", (u32)GPFifo.base, (u32)GPFifo.top);
    }

    return GX_FALSE;
}

// Point the CPU pipeline at a FIFO (NULL clears it): with interrupts off, copy
// the descriptor into CPUFifo, program PI regs 3/4/5, and link the CPU and GP
// FIFOs when CPGPLinkCheck() says they describe the same buffer.
#if defined(VERSION_R4QK01)
void GXSetCPUFifo(const GXFifoObj* fifo)
#else
void GXSetCPUFifo(GXFifoObj* fifo)
#endif
{
    const __GXFifoObj* realFifo = (const __GXFifoObj*)fifo;
    BOOL enabled = OSDisableInterrupts();
    u32 reg;

    if (fifo == NULL)
    {
        CPUFifoReady = GX_FALSE;
        CPGPLinked = GX_FALSE;
        CPUFifo.bind_cpu = CPUFifo.bind_gp = GX_FALSE;
        OSRestoreInterrupts(enabled);
        return;
    }

    CPUFifo = *realFifo;
    CPUFifoReady = GX_TRUE;
    CPUFifo.bind_cpu = GX_TRUE;

    if (CPGPLinkCheck())
    {
        CPGPLinked = GX_TRUE;
        CPUFifo.bind_gp = GX_TRUE;

        reg = 0;

        GX_SET_PI_REG(3, (u32)CPUFifo.base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)CPUFifo.top & 0x3FFFFFFF);

        SET_REG_FIELD(reg, 24, 5, (u32)CPUFifo.wrPtr >> 5);
        SET_REG_FIELD(reg, 1, 29, 0);
        GX_SET_PI_REG(5, reg);

        __GXWriteFifoIntReset(GX_TRUE, GX_TRUE);
        __GXWriteFifoIntEnable(GX_TRUE, GX_FALSE);
        __GXFifoLink(GX_TRUE);
    }
    else
    {
        CPUFifo.bind_gp = GX_FALSE;

        if (CPGPLinked)
        {
            __GXFifoLink(GX_FALSE);
            CPGPLinked = GX_FALSE;
        }

        __GXWriteFifoIntEnable(GX_FALSE, GX_FALSE);

        reg = 0;

        GX_SET_PI_REG(3, (u32)CPUFifo.base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)CPUFifo.top & 0x3FFFFFFF);
        SET_REG_FIELD(reg, 24, 5, (u32)CPUFifo.wrPtr >> 5);
        SET_REG_FIELD(reg, 1, 29, 0);
        GX_SET_PI_REG(5, reg);
    }

    PPCSync();

    OSRestoreInterrupts(enabled);
}

/* The R4QK01 SDK revision takes the FIFO as const; keep both prototypes. */
#if defined(VERSION_R4QK01)
typedef const GXFifoObj GXFifoObjIn;
#else
typedef GXFifoObj GXFifoObjIn;
#endif

/* Point the GP (graphics) pipeline at a geometry FIFO: with interrupts off,
 * copy the FIFO descriptor into GPFifo, program the CP FIFO registers
 * (base/top/count/wrPtr/rdPtr/watermarks, low and high halves), then link the
 * CPU and GP FIFOs if CPGPLinkCheck() says they describe the same buffer.
 * A NULL fifo disables the GP FIFO and unlinks it. */
void GXSetGPFifo(GXFifoObjIn* fifo)
{
    const __GXFifoObj* realFifo = (const __GXFifoObj*)fifo;
    BOOL enabled = OSDisableInterrupts();
    u32 cpEnable;

    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(0, 0);

    if (fifo == NULL)
    {
        GPFifoReady = GX_FALSE;
        CPGPLinked = GX_FALSE;
        __GXFifoLink(GX_FALSE);
        GPFifo.bind_gp = GPFifo.bind_cpu = GX_FALSE;
        OSRestoreInterrupts(enabled);
        return;
    }

    GPFifo = *realFifo;
    GPFifoReady = GX_TRUE;
    GPFifo.bind_gp = GX_TRUE;

    GX_SET_CP_REG(16, (u32)GPFifo.base & 0xFFFF);
    GX_SET_CP_REG(18, (u32)GPFifo.top & 0xFFFF);
    GX_SET_CP_REG(24, GPFifo.count & 0xFFFF);
    GX_SET_CP_REG(26, (u32)GPFifo.wrPtr & 0xFFFF);
    GX_SET_CP_REG(28, (u32)GPFifo.rdPtr & 0xFFFF);
    GX_SET_CP_REG(20, (u32)GPFifo.hiWatermark & 0xFFFF);
    GX_SET_CP_REG(22, (u32)GPFifo.loWatermark & 0xFFFF);
    GX_SET_CP_REG(17, ((u32)GPFifo.base & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(19, ((u32)GPFifo.top & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(25, GPFifo.count >> 16);
    GX_SET_CP_REG(27, ((u32)GPFifo.wrPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(29, ((u32)GPFifo.rdPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(21, (u32)GPFifo.hiWatermark >> 16);
    GX_SET_CP_REG(23, (u32)GPFifo.loWatermark >> 16);

    PPCSync();

    if (CPGPLinkCheck())
    {
        CPGPLinked = GX_TRUE;
        GPFifo.bind_cpu = GX_TRUE;
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    }
    else
    {
        CPGPLinked = GX_FALSE;
        GPFifo.bind_cpu = GX_FALSE;
        __GXWriteFifoIntEnable(0, 0);
        __GXFifoLink(0);
    }

    cpEnable = __GXData->cpEnable;
    SET_REG_FIELD(cpEnable, 1, 1, 0);
    SET_REG_FIELD(cpEnable, 1, 5, 0);
    GX_SET_CP_REG(1, cpEnable);
    GX_SET_CP_REG(1, __GXData->cpEnable);

    __GXWriteFifoIntReset(1, 1);
    __GXFifoReadEnable();
    OSRestoreInterrupts(enabled);
}

#define GX_SAVE_CP_FIFO_RDPTR(fifo)            \
    {                                          \
        u32 temp = GX_GET_CP_REG(29) << 16;    \
        temp |= GX_GET_CP_REG(28);             \
        fifo.rdPtr = OSPhysicalToCached(temp); \
    }

#define GX_SAVE_CP_FIFO_COUNT(fifo)         \
    {                                       \
        u32 temp = GX_GET_CP_REG(25) << 16; \
        temp |= GX_GET_CP_REG(24);          \
        fifo.count = temp;                  \
    }

/* Read the CP's view of the GP FIFO read pointer and its pending byte count into GPFifo. */
static void __GXSaveFifoCPStat()
{
    GX_SAVE_CP_FIFO_RDPTR(GPFifo);
    GX_SAVE_CP_FIFO_COUNT(GPFifo);
}

// Read the PI's CPU-FIFO write pointer and wrap flag (PI reg 5) into CPUFifo.
static void __GXSaveFifoPIStat()
{
    u32 reg = GX_GET_PI_REG(5);
    CPUFifo.wrPtr = OSPhysicalToCached(reg & 0x1FFFFFE0);
    CPUFifo.wrap = (reg & 0x20000000) ? GX_TRUE : GX_FALSE;
}

/* Snapshot the CPU and GP FIFO pointers/counts into CPUFifo and GPFifo with
 * interrupts disabled, taking the read pointer, wrap flag and pending byte count
 * either from the other FIFO (when the two are linked) or from the CPU FIFO. */
static void __GXSaveFifo()
{
    BOOL enabled = OSDisableInterrupts();

    if (CPUFifoReady)
    {
        __GXSaveFifoPIStat();
    }

    if (GPFifoReady)
    {
        __GXSaveFifoCPStat();
    }

    if (CPGPLinked)
    {
        CPUFifo.rdPtr = GPFifo.rdPtr;
        CPUFifo.count = GPFifo.count;
        GPFifo.wrPtr = CPUFifo.wrPtr;
        GPFifo.wrap = CPUFifo.wrap;
    }
    else if (CPUFifoReady)
    {
        CPUFifo.count = (s32)CPUFifo.wrPtr - (s32)CPUFifo.rdPtr;
        if (CPUFifo.count < 0)
        {
            CPUFifo.count += CPUFifo.size;
        }
    }

    OSRestoreInterrupts(enabled);
}

// True when a GP FIFO has been set with GXSetGPFifo.
GXBool __GXIsGPFifoReady()
{
    return GPFifoReady;
}

// Latch cpStatus and report the overflow, underflow, read-idle, command-idle
// and break-point status flags.
void GXGetGPStatus(GXBool* overhi, GXBool* underlow, GXBool* readIdle, GXBool* cmdIdle, GXBool* brkpt)
{
    __GXData->cpStatus = GX_GET_CP_REG(0);
    *overhi = GET_REG_FIELD(__GXData->cpStatus, 1, 0);
    *underlow = (int)GET_REG_FIELD(__GXData->cpStatus, 1, 1);
    *readIdle = (int)GET_REG_FIELD(__GXData->cpStatus, 1, 2);
    *cmdIdle = (int)GET_REG_FIELD(__GXData->cpStatus, 1, 3);
    *brkpt = (int)GET_REG_FIELD(__GXData->cpStatus, 1, 4);
}

// Return the CPU FIFO state (flushing first) in fifo; false when none is set.
GXBool GXGetCPUFifo(GXFifoObj* fifo)
{
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    if (!CPUFifoReady)
    {
        return GX_FALSE;
    }

#if !defined(VERSION_R4QK01)
    GXFlush();
#endif
    __GXSaveFifo();

    *realFifo = CPUFifo;

    return GX_TRUE;
}

// Return the GP FIFO descriptor pointer.
GXFifoObj* GXGetGPFifo()
{
    return (GXFifoObj*)&GPFifo;
}

// Pending byte count of a FIFO.
u32 GXGetFifoCount(const GXFifoObj* fifo)
{
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    return (u32)realFifo->count;
}

// True when a FIFO's write pointer has wrapped past its end.
GXBool GXGetFifoWrap(const GXFifoObj* fifo)
{
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    return realFifo->wrap;
}

// Install the CP break-point callback, returning the previous one.
GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback cb)
{
    GXBreakPtCallback oldcb = BreakPointCB;
    BOOL enabled = OSDisableInterrupts();

    BreakPointCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

// Set up the CP interrupt handler, remember the current thread and clear the
// FIFO state.
void __GXFifoInit()
{
    __OSSetInterruptHandler(__OS_INTERRUPT_PI_CP, GXCPInterruptHandler);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_CP);
    __GXCurrentThread = OSGetCurrentThread();

    GXOverflowSuspendInProgress = FALSE;

    memset(&CPUFifo, 0, sizeof(__GXFifoObj));
    memset(&GPFifo, 0, sizeof(__GXFifoObj));

    CPUFifoReady = GX_FALSE;
    GPFifoReady = GX_FALSE;
}

// Drain the GP FIFO: with FIFO reads and interrupts off, set its read pointer to
// the write pointer and count to 0 in GPFifo and the CP regs, relink the CPU FIFO
// when linked, then re-enable break-point/overflow handling and FIFO reads.
void __GXCleanGPFifo()
{
    BOOL enabled;

    if (!GPFifoReady)
    {
        return;
    }

    enabled = OSDisableInterrupts();
    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(GX_FALSE, GX_FALSE);
    GPFifo.rdPtr = GPFifo.wrPtr;
    GPFifo.count = 0;
    GX_SET_CP_REG(24, GPFifo.count);
    GX_SET_CP_REG(26, (u32)GPFifo.wrPtr & 0x3FFFFFFF);
    GX_SET_CP_REG(28, (u32)GPFifo.rdPtr & 0x3FFFFFFF);
    GX_SET_CP_REG(25, GPFifo.count >> 16);
    GX_SET_CP_REG(27, ((u32)GPFifo.wrPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(29, ((u32)GPFifo.rdPtr & 0x3FFFFFFF) >> 16);

    PPCSync();

    if (CPGPLinked)
    {
        u32 reg = 0;
        CPUFifo.rdPtr = GPFifo.rdPtr;
        CPUFifo.wrPtr = GPFifo.wrPtr;
        CPUFifo.count = GPFifo.count;
        SET_REG_FIELD(reg, 24, 5, (u32)CPUFifo.wrPtr >> 5);
        SET_REG_FIELD(reg, 1, 29, 0);
        GX_SET_PI_REG(5, reg);
        __GXWriteFifoIntEnable(GX_TRUE, GX_FALSE);
        __GXFifoLink(GX_TRUE);
    }

    SET_REG_FIELD(__GXData->cpEnable, 1, 1, 0);
    SET_REG_FIELD(__GXData->cpEnable, 1, 5, 0);
    GX_SET_CP_REG(1, __GXData->cpEnable);
    __GXCurrentBP = 0;
    __GXWriteFifoIntReset(GX_TRUE, GX_TRUE);
    __GXFifoReadEnable();
    OSRestoreInterrupts(enabled);
}

// Return the FIFO's read and write pointers.
void GXGetFifoPtrs(const GXFifoObj* fifo, void** readPtr, void** writePtr)
{
    const __GXFifoObj* realFifo = (const __GXFifoObj*)fifo;
    *readPtr = realFifo->rdPtr;
    *writePtr = realFifo->wrPtr;
}

// Return the FIFO's base address.
void* GXGetFifoBase(const GXFifoObj* fifo)
{
    return ((const __GXFifoObj*)fifo)->base;
}

// Return the FIFO's size in bytes.
u32 GXGetFifoSize(const GXFifoObj* fifo)
{
    return ((const __GXFifoObj*)fifo)->size;
}

// Enable the CP break point at break_pt (interrupts off): clear the existing
// break-point state, write the address into the CP registers, remember it in
// __GXBreakPtAddress and turn break-point interrupts on.
void GXEnableBreakPt(void *break_pt)
{
    u32 address = (u32)break_pt;
    s32 interruptState = OSDisableInterrupts();
    s32 value;
    s32 cleared;
    u32 addressField;
    unsigned char *gxData;

    gxData = (unsigned char *)__GXData;
    addressField = (address >> 16) & 0x3FFF;
    value = *(u32 *)(gxData + 8);
    cleared = __rlwinm(value, 0, 0, 30);
    *(u32 *)(gxData + 8) = cleared;
    *(volatile s16 *)((u8 *)__cpReg + 2) = (s16)cleared;
    *(volatile s16 *)((u8 *)__cpReg + 0x3C) = (s16)address;
    *(volatile s16 *)((u8 *)__cpReg + 0x3E) = (s16)addressField;

    value = *(u32 *)(gxData + 8);
    value = __rlwinm(value, 0, 31, 29);
    cleared = __rlwinm(value, 0, 27, 25);
    *(u32 *)(gxData + 8) = cleared;
    *(volatile s16 *)((u8 *)__cpReg + 2) = (s16)cleared;

    value = *(u32 *)(gxData + 8) | 0x22;
    *(u32 *)(gxData + 8) = value;
    *(volatile s16 *)((u8 *)__cpReg + 2) = (s16)value;

    __GXBreakPtAddress = address;
    value = *(u32 *)(gxData + 8) | 1;
    *(u32 *)(gxData + 8) = value;
    *(volatile s16 *)((u8 *)__cpReg + 2) = (s16)value;

    ((void (*)(s32))OSRestoreInterrupts)(interruptState);
}
// Disable the CP break point: clear its enable bit in the CP status register
// and forget the address.
void GXDisableBreakPt(void)
{
    int savedInterruptState;
    unsigned int cpStatus;
    unsigned int clearedCpStatus;
    unsigned int *gxData;
    savedInterruptState = OSDisableInterrupts();
    gxData = (unsigned int *)__GXData;
    cpStatus = gxData[2];
    cpStatus = __rlwinm(cpStatus, 0, 31, 29);
    clearedCpStatus = __rlwinm(cpStatus, 0, 27, 25);
    gxData[2] = clearedCpStatus;
    *(unsigned short *)((char *)__cpReg + 2) = (unsigned short)clearedCpStatus;
    __GXBreakPtAddress = 0;
    ((void (*)(int))OSRestoreInterrupts)(savedInterruptState);
}
// Return the thread that owns the GX FIFO interrupts.
OSThread* GXGetCurrentGXThread(void)
{
    return __GXCurrentThread;
}

// Clear the current GX thread and return the previous one (name is the original symbol).
void *GXInitVtxDescList(void)
{
    void *previousThread = __GXCurrentThread;
    __GXCurrentThread = 0;
    return previousThread;
}
