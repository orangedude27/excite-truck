#include "types.h"
extern u32 lbl_8055D6E8;
extern s32 lbl_8055D6AC;
extern s32 lbl_8055D6DC;
extern void *trkEventCallback;
extern void TRKInitializeEventQueue(void);
extern u32 lbl_80558DD8;
extern u32 lbl_8035BF20[];
extern void TRKReleaseBuffer(void *);
extern void TRKAppendBuffer1_ui64(void);
extern void TRKAppendBuffer_ui32(void);
extern void OSRegisterVersion(s32);
extern void noopAxHelper(void);
extern void noopAxSpbHook(void);
extern void usr_puts_serial(void);
extern void __AXVPBInit(void);
extern void __AXSPBInit(void);
extern void TRKGetInput(void);
extern void AXOutInit(s32);
extern void noopTrkReadCallback(void);
extern void AXOutQuit(void);
extern void CircleBufferWriteBytes(void);
extern void *lbl_8055D740;
extern u8 gCCBuffers[];
extern u16 lbl_8055D730;
extern u16 gCCMask2;
extern s32 lbl_8055D738;
extern void *gCCWritePtr;
extern s32 gCCBufferIndex;
extern s32 AXRmtCpuPtr;
extern s32 AXRmtDspPtr;
extern s32 AXRmtBuffLen;
extern s32 AXOutAiDmaCallback;
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void OSSleepThread(void *);
extern void AIStopDMA(void);
extern void __DSPHandler(void *);
extern volatile u32 AXOutFrameTimeHi;
extern volatile u32 AXOutFrameTimeLo;
extern volatile u32 AXOutDmaBufIndex;
extern u32 AXOutDspState;
extern u32 AXOutputRingMode;
extern u8 AXOutDmaBufs[];
extern u8 AXDspTask[];
extern u64 OSGetTime(void);
extern void AXOutNewFrame(u32);
extern void DSPAssertTask(void *);
extern void AIInitDMA(void *, u32);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned short gCCMask1;
extern void *lbl_8055D728;
extern void *lbl_8055D71C;
extern void *lbl_8055D724;
extern void *lbl_8055D718;
extern void *lbl_8055D720;
extern void *lbl_8055D714;
extern u8 lbl_8035BFA0[];
extern s32 lbl_8055D6F0;
extern s32 lbl_8055D6F4;
extern s32 lbl_8055D6F8;
extern void *lbl_8055D6FC;
extern void *lbl_8055D700;
extern void *lbl_8055D704;
extern void *lbl_8055D708;
extern void *lbl_8055D70C;
extern void *lbl_8055D710;
extern void DCInvalidateRange(void *, u32);
extern void DCFlushRangeNoSync(void *, u32);
typedef void (*TRKCommFn)(void **, void *);

extern void *lbl_8055D73C;
extern void *lbl_8055D6A8;
extern u32 lbl_80558DD0;
extern s32 lbl_8055D6B0, lbl_8055D6B4, lbl_8055D6B8, lbl_8055D6BC;
extern s32 lbl_8055D6C0, lbl_8055D6C4, lbl_8055D6C8, lbl_8055D6CC;
extern s32 lbl_8055D6D0, lbl_8055D6D4;

/* The debugger's EXI window - control, address, data and length - that the host
 * and the nub handshakes over (TRKInitializeNub strobes control bits 0 and 1
 * and waits for data to change). */
#define DBGIF_CONTROL (*(volatile u32 *)0xCD006C00)
#define DBGIF_ADDRESS (*(volatile u32 *)0xCD006C04)
#define DBGIF_DATA    (*(volatile u32 *)0xCD006C08)
#define DBGIF_LENGTH  (*(volatile u32 *)0xCD006C0C)
#define SYS_SPEED     (*(volatile u32 *)0x800000F8) /* the SoC clock register */

/* The five 64-bit time spans (high word, low word) TRKInitializeNub measures
 * the handshake against; TRKPostEvent fills the low words with the SoC clock
 * scaled by the multiplier in the name, and clears the high ones. */
#define sSpan3000Hi   lbl_8055D6B0
#define sSpan3000Lo   lbl_8055D6B4
#define sSpan63000Hi  lbl_8055D6B8
#define sSpan63000Lo  lbl_8055D6BC
#define sSpan42000Hi  lbl_8055D6C0
#define sSpan42000Lo  lbl_8055D6C4
#define sSpan42024Hi  lbl_8055D6C8
#define sSpan42024Lo  lbl_8055D6CC
#define sSpan31524Hi  lbl_8055D6D0
#define sSpan31524Lo  lbl_8055D6D4
#define sStarted      lbl_8055D6A8 /* TRKConstructEvent clears it again */
#define sVersionBanner lbl_80558DD0 /* "<< RVL_SDK - ... build: ..." string */
#define sPendingEvent lbl_8055D6DC /* callback, or 1 to build the event queue */
#define sEventCallback trkEventCallback /* what TRKGetNextEvent calls back */

void TRKPostEvent(s32 event) {
    /* Bring the MetroTRK debug nub up, once: register the library's version
     * banner, work out from the SoC clock the five time spans TRKInitializeNub
     * measures its handshake against, reset and enable the debugger's EXI
     * window, start the nub over it if the window was not already live, take
     * note of the event to run when the host pokes us, and unmask the interrupt
     * it rings.  TRKConstructEvent clears the started flag so this can run
     * again. */
    extern void TRKInitializeNub(void);
    extern void __OSSetInterruptHandler(int, void (*)(void *, void *));
    extern void __OSUnmaskInterrupts(u32);
    extern void TRKGetNextEvent(void *, void *);
    s32 irq;
    u32 ticks;
    if ((s32)sStarted != 1) {
        u32 zero = 0;
        OSRegisterVersion(sVersionBanner);
        ticks = (SYS_SPEED >> 2) / 125000;
        sSpan31524Lo = (ticks * 31524) / 8000;
        sSpan31524Hi = zero;
        sSpan42024Hi = zero;
        sSpan42000Hi = zero;
        sSpan63000Hi = zero;
        sSpan3000Hi = zero;
        sSpan42024Lo = (ticks * 42024) / 8000;
        sSpan42000Lo = (ticks * 42000) / 8000;
        sSpan63000Lo = (ticks * 63000) / 8000;
        sSpan3000Lo = (ticks * 3000) / 8000;
        DBGIF_CONTROL &= ~0x15;   /* clear the request, TC and enable bits */
        DBGIF_ADDRESS = zero;
        DBGIF_LENGTH = zero;
        DBGIF_CONTROL = (DBGIF_CONTROL & 0xFFFFFFDF) | 0x20; /* enable it */
        if ((((DBGIF_CONTROL >> 6) & 1) ^ 1) != 0) {         /* nub not live? */
            DBGIF_CONTROL &= 0xFFFFFFBF;
            irq = OSDisableInterrupts();
            TRKInitializeNub();
            DBGIF_CONTROL |= 0x40;
            OSRestoreInterrupts(irq);
        }
        sEventCallback = (void *)zero;
        sPendingEvent = event;
        __OSSetInterruptHandler(5, TRKGetNextEvent); /* the debug interface's */
        __OSUnmaskInterrupts(0x04000000);            /* == OS_INTR_MASK(5) */
        sStarted = (void *)1;
    }
}
#undef DBGIF_CONTROL
#undef DBGIF_ADDRESS
#undef DBGIF_DATA
#undef DBGIF_LENGTH
#undef SYS_SPEED
#undef sSpan3000Hi
#undef sSpan3000Lo
#undef sSpan63000Hi
#undef sSpan63000Lo
#undef sSpan42000Hi
#undef sSpan42000Lo
#undef sSpan42024Hi
#undef sSpan42024Lo
#undef sSpan31524Hi
#undef sSpan31524Lo
#undef sStarted
#undef sVersionBanner
#undef sPendingEvent
#undef sEventCallback

void TRKConstructEvent(void) {
    /* Reset the TRK event flag so the next TRKPostEvent reinitializes the debug nub. */
#define sTrkEventFlag lbl_8055D6A8
    sTrkEventFlag = 0;
#undef sTrkEventFlag
}

/* Handle a debug-interface interrupt on a scratch OS context: invoke the pending
   TRK callback (or build the event queue), then restore the previous context. */
void TRKGetNextEvent(void *unused, void *restoreContext) {
#define sEventCallback trkEventCallback
#define sPendingEvent lbl_8055D6DC
#define sInCallback lbl_8055D6AC
    u8 context[0x2D0];
    s32 value;
    void (*cb)(void);
    *(volatile u16 *)0xCC00500A = (*(volatile u16 *)0xCC00500A & ~0xA0) | 8;
    OSClearContext(context);
    OSSetCurrentContext(context);
    cb = (void (*)(void))sEventCallback;
    if (cb != 0 && sInCallback == 0) {
        value = sPendingEvent;
        sInCallback = 1;
        if (value != 0) ((void (*)(void (*)(void)))TRKInitializeEventQueue)(cb);
        else cb();
        sInCallback = 0;
    }
    OSClearContext(context);
    OSSetCurrentContext(restoreContext);
#undef sInCallback
#undef sPendingEvent
#undef sEventCallback
}

extern s32 sStackSwitchSaveSP;
/* Best attempt (score 1433) for the 25-insn function at 0x8003027C. Target asm per
 * three prior agents: CodeWarrior asm with fralloc - prologue stwu/mflr/stw r31,
 * mr r31,r1 then mr r31,r3 (callback); stores r1 into sStackSwitchSaveSP, loads
 * r1 = *lbl_8055D6DC - 8, calls the callback on that new stack via mtlr r31/blrl,
 * then reloads r1 from sStackSwitchSaveSP and unwinds. Writing r1 and branching through
 * LR (blrl) cannot be produced from plain C; needs_inline_asm is the path, and the
 * symbol name is likely wrong (a stack-switch call stub, not TRKInitializeEventQueue).
 * The C below is the closest plain-C shape tried so far, not a verified match. */
void TRKInitializeEventQueue(void) {
    u32 saved;
    void (*callback)(void);
    *(volatile u32 *)0x8055D6D8 = (u32)&saved - 8;
    callback = (void (*)(void))*(volatile u32 *)0x8055D6DC;
    callback();
    saved = *(volatile u32 *)0x8055D6D8;
}

extern s32 lbl_8055D6B0, lbl_8055D6B4, lbl_8055D6B8, lbl_8055D6BC;
extern s32 lbl_8055D6C0, lbl_8055D6C4, lbl_8055D6C8, lbl_8055D6CC;
extern s32 lbl_8055D6D0, lbl_8055D6D4;
#pragma push
#pragma use_lmw_stmw off
void TRKInitializeNub(void)
{
  s64 now = 0;
  s32 state = 0;
  s64 duration = 0;
  s64 start = 0;
  s64 elapsed;
  s64 deadline = 0;
  s64 limit;
  goto continuation;
  measure:
  *((volatile u32 *) 0xCD006C00) = ((*((volatile u32 *) 0xCD006C00)) & (~0x20U)) | 0x20U;

  *((volatile u32 *) 0xCD006C00) = (*((volatile u32 *) 0xCD006C00)) & (~2U);
  *((volatile u32 *) 0xCD006C00) = ((*((volatile u32 *) 0xCD006C00)) & (~1U)) | 1U;
  {
    register u32 a, b;
    do {
      a = *((volatile u32 *) 0xCD006C08);
      a &= 0x7FFFFFFFU;
      b = *((volatile u32 *) 0xCD006C08);
      b &= 0x7FFFFFFFU;
    } while (a == b);
  }

  start = (s64) OSGetTime();
  *((volatile u32 *) 0xCD006C00) = ((*((volatile u32 *) 0xCD006C00)) & (~2U)) | 2U;
  *((volatile u32 *) 0xCD006C00) = ((*((volatile u32 *) 0xCD006C00)) & (~1U)) | 1U;
  while ((*((volatile u32 *) 0xCD006C08)) == ((*((volatile u32 *) 0xCD006C08)) & 0x7FFFFFFFU))
  {
  }

  now = (s64) OSGetTime();
  elapsed = now - start;
  *((volatile u32 *) 0xCD006C00) = (*((volatile u32 *) 0xCD006C00)) & (~2U);
  *((volatile u32 *) 0xCD006C00) = (*((volatile u32 *) 0xCD006C00)) & (~1U);
  limit = (s64) ((*((u64 *) (&lbl_8055D6D0))) - (*((u64 *) (&lbl_8055D6B0))));
  if (limit > elapsed)
  {
    duration = (s64) ((((u64) ((u32) lbl_8055D6C0)) << 32) | ((u32) lbl_8055D6C4));
    state = 1;
    goto continuation;
  }
  if ((elapsed >= ((s64) ((*((u64 *) (&lbl_8055D6D0))) + (*((u64 *) (&lbl_8055D6B0)))))) && (elapsed < ((s64) ((*((u64 *) (&lbl_8055D6C8))) - (*((u64 *) (&lbl_8055D6B0)))))))
  {
    duration = (s64) ((((u64) ((u32) lbl_8055D6B8)) << 32) | ((u32) lbl_8055D6BC));
    state = 1;
    goto continuation;
  }
  state = 0;
  if ((now && now) && now)
  {
  }
  continuation:
  if (state == 0)
  {
    goto measure;
  }

  deadline = now + duration;
  do
  {
    now = (s64) OSGetTime();
  }
  while (now < deadline);
}
#pragma pop
void TRKMessageSend(void) {
/* The game bundles an older RVL_SDK AX library (build 0x4200_60422); this is
 * that library's AXInitEx(0). It registers the version string, then brings up
 * each AX subsystem in order: allocator, voice pool (VPB), SPB, aux, CL and
 * output/DMA (TRKAppendBuffer_ui32=__AXAllocInit, fn_800331A0=__AXVPBInit,
 * TRKGetInput=__AXAuxInit, CircleBufferWriteBytes=__AXClInit,
 * AXOutInit=__AXOutInit). */
#define __AXVersion_4200 lbl_80558DD8
    OSRegisterVersion(__AXVersion_4200);
    TRKAppendBuffer_ui32();
    __AXVPBInit();
    __AXSPBInit();
    TRKGetInput();
    CircleBufferWriteBytes();
    AXOutInit(0);
#undef __AXVersion_4200
}

void TRKReadBuffer_ui32(void) {
    /* Leftover diagnostic sequence: append a ui64 to a TRK buffer, run assorted TRK/AX helpers, clear the serial output flags and shut down audio DMA. */
    TRKAppendBuffer1_ui64();
    noopAxHelper();
    noopAxSpbHook();
    usr_puts_serial();
    noopTrkReadCallback();
    AXOutQuit();
}

extern int lbl_8035BEA0[4];
/* Return the head pointer of TRK message-buffer free-list pool index (lbl_8035BEA0). */
int TRKReadBuffer_ui8(int index) { return lbl_8035BEA0[index]; }

/* Drains the pending TRK message-buffer queue (lbl_8055D6E8): for each active buffer, invokes its callback, releases it, returns it to free-list pool 0 (lbl_8035BEA0[0]), and clears active. */
void TRKReadBuffer1_ui64(void) {
    typedef struct TRKBuf {
        struct TRKBuf *next;
        u32 unk4;
        struct TRKBuf *queue_next;
        u32 active;
        void (*callback)(struct TRKBuf *);
    } TRKBuf;
    TRKBuf *buf = (TRKBuf *)lbl_8055D6E8;
    if (buf != 0) lbl_8055D6E8 = (u32)buf->queue_next;
    while (buf != 0) {
        if (buf->active != 0) {
            if (buf->callback != 0) buf->callback(buf);
            TRKReleaseBuffer(buf);
            buf->next = (TRKBuf *)lbl_8035BEA0[0];
            lbl_8035BEA0[0] = (s32)buf;
            buf->active = 0;
        }
        buf = (TRKBuf *)lbl_8055D6E8;
        if (buf != 0) lbl_8055D6E8 = (u32)buf->queue_next;
    }
}

#pragma push
#pragma scheduling on
void TRKAppendBuffer_ui32(void) {
    /* __AXAllocInit: clear the 32 per-priority voice stacks (heads and tails)
     * and the pending-buffer queue head. */
#define __AXStackHead lbl_8035BEA0
#define __AXStackTail lbl_8035BF20
#define sPendingQueue lbl_8055D6E8
    u32 *tail = __AXStackTail;
    u32 *head = (u32 *)__AXStackHead;
    int i;
    sPendingQueue = 0;
    for (i = 0; i < 32; i++) {
        tail[i] = 0; head[i] = 0;
    }
#undef sPendingQueue
#undef __AXStackHead
#undef __AXStackTail
}

void TRKAppendBuffer1_ui64(void) {
    /* __AXAllocInit: clear the 32 per-priority voice stacks (heads and tails)
     * and the pending-buffer queue head. */
#define __AXStackHead lbl_8035BEA0
#define __AXStackTail lbl_8035BF20
#define sPendingQueue lbl_8055D6E8
    u32 *tail = __AXStackTail;
    u32 *head = (u32 *)__AXStackHead;
    int i;
    sPendingQueue = 0;
    for (i = 0; i < 32; i++) {
        tail[i] = 0; head[i] = 0;
    }
#undef sPendingQueue
#undef __AXStackHead
#undef __AXStackTail
}

#pragma pop
void TRKReadBuffer(void *buffer) {
    /* Return a TRK message buffer to free-list pool 0: link it ahead of the current head and clear its pool index. */
    u32 oldHead = lbl_8035BEA0[0];
    *(u32 *)buffer = oldHead;
    lbl_8035BEA0[0] = (u32)buffer;
    *(u32 *)((u8 *)buffer + 0xC) = 0;
}

void TRKAppendBuffer(void *buf) {
    /* Push a TRK message buffer onto the front of the pending queue (linked via +0x08). */
#define sPendingQueue lbl_8055D6E8
    *(u32 *)((u8 *)buf + 8) = sPendingQueue;
    sPendingQueue = (u32)buf;
#undef sPendingQueue
}

/* Remove a message buffer from the per-pool doubly-linked list indicated by buffer->poolIndex (+0xC). */
void TRKReleaseBuffer(void *buffer) {
    s32 poolIndex = *(s32 *)((u8 *)buffer + 0xC);
    u32 head = ((u32 *)lbl_8035BEA0)[poolIndex];
    u32 tail = lbl_8035BF20[poolIndex];
    if (head == tail) {
        lbl_8035BF20[poolIndex] = 0;
        ((u32 *)lbl_8035BEA0)[poolIndex] = 0;
        return;
    }
    if ((u32)buffer == head) {
        void *next = *(void **)buffer;
        ((u32 *)lbl_8035BEA0)[poolIndex] = (u32)next;
        *(u32 *)((u8 *)next + 4) = 0;
        return;
    }
    if ((u32)buffer == tail) {
        void *prev = *(void **)((u8 *)buffer + 4);
        lbl_8035BF20[poolIndex] = (u32)prev;
        *(u32 *)prev = 0;
        return;
    }
    {
        void *prev = *(void **)((u8 *)buffer + 4);
        void *next = *(void **)buffer;
        *(void **)prev = next;
        *(void **)((u8 *)next + 4) = prev;
    }
}

extern void AXSetPBDefault(void *);
#pragma push
#pragma scheduling on
/* Really AX's AXFreeVoice (AXAlloc.c): takes a voice off its priority stack,
 * asks for a depop if it was still playing, resets its parameter block and
 * pushes it onto the free stack (priority 0). */
void TRKGetFreeBuffer(void *voice) {
#define __AXRemoveFromStack TRKReleaseBuffer
#define __AXSetPBDefault    AXSetPBDefault
#define __AXStackHead       lbl_8035BEA0 /* AXVPB *[32], one list per priority */
    struct AXVPB {
        struct AXVPB *next;  /* 0x00 */
        struct AXVPB *prev;  /* 0x04 */
        struct AXVPB *next1; /* 0x08 */
        u32 priority;        /* 0x0C */
        u8 pad10[0x10];
        u32 depop;           /* 0x20 */
        u8 pad24[0x124];
        u16 state;           /* 0x148: pb.state, 1 = running */
    } *vpb = voice;
    s32 level = OSDisableInterrupts();
    __AXRemoveFromStack(voice);
    if (vpb->state == 1) {
        vpb->depop = 1;
    }
    __AXSetPBDefault(voice);
    {
        void *head = (void *)__AXStackHead[0];
        vpb->next = head;
        __AXStackHead[0] = (s32)voice;
    }
    vpb->priority = 0;
    OSRestoreInterrupts(level);
#undef __AXStackHead
#undef __AXSetPBDefault
#undef __AXRemoveFromStack
}
#pragma push
#pragma use_lmw_stmw off
void *TRKInitializeMessageBuffers(u32 priority, s32 callback, s32 callbackArg, s32 arg3) {
    /* AX voice-stack recycle: take a voice off the top of its priority stack (scanning the
       other per-priority stacks when empty), reset it, then push it onto `priority`'s stack
       with the supplied callback fields. */
#define __AXSetPBDefault AXSetPBDefault
#define __AXStackHead    lbl_8035BEA0
#define __AXStackTail    lbl_8035BF20
    extern s32 OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(s32);
    extern void AXSetPBDefault(void *);
    s32 level = OSDisableInterrupts();
    u32 index;
    void *voice = (void *)__AXStackHead[0];
    if (voice != 0)
        __AXStackHead[0] = *(u32 *)voice;
    if (voice == 0) {
        u32 *firstp = (u32 *)__AXStackHead + 1;
        u32 *lastp = __AXStackTail + 1;
        for (index = 1; index < priority; ++index, ++firstp, ++lastp) {
            u32 first = *firstp;
            voice = 0;
            if (first != 0) {
                u32 last = *lastp;
                if (first == last) {
                    *lastp = 0;
                    voice = (void *)first;
                    *firstp = 0;
                } else if (last != 0) {
                    voice = (void *)last;
                    last = *(u32 *)((u8 *)last + 4);
                    *lastp = last;
                    *(u32 *)last = 0;
                }
            }
            if (voice != 0) {
                if (*(u16 *)((u8 *)voice + 0x148) == 1)
                    *(u32 *)((u8 *)voice + 0x20) = 1;
                if (*(void (**)(void *))((u8 *)voice + 0x10) != 0)
                    (*(void (**)(void *))((u8 *)voice + 0x10))(voice);
                break;
            }
        }
    }
    if (voice != 0) {
        void *stackHead = (void *)__AXStackHead[priority];
        *(void **)voice = stackHead;
        *(u32 *)((u8 *)voice + 4) = 0;
        if (stackHead != 0) {
            stackHead = (void *)__AXStackHead[priority];
            *(void **)((u8 *)stackHead + 4) = voice;
            __AXStackHead[priority] = (u32)voice;
        } else {
            __AXStackHead[priority] = (u32)voice;
            __AXStackTail[priority] = (u32)voice;
        }
        *(u32 *)((u8 *)voice + 0xC) = priority;
        *(s32 *)((u8 *)voice + 0x10) = callback;
        *(s32 *)((u8 *)voice + 0x14) = callbackArg;
        __AXSetPBDefault(voice);
    }
    OSRestoreInterrupts(level);
    return voice;
#undef __AXSetPBDefault
#undef __AXStackHead
#undef __AXStackTail
}
#pragma pop

#pragma pop
/* Enqueue a TRK message buffer onto the specified input queue, updating the
 * queue head/tail lists (lbl_8035BEA0/lbl_8035BF20) with interrupts disabled. */
void TRKProcessInput(void *buffer, s32 queueId) {
    s32 interrupts;
    s32 index;
    void *head;
    interrupts = OSDisableInterrupts();
    TRKReleaseBuffer(buffer);
    index = queueId * 4;
    head = *(void **)((u8 *)&lbl_8035BEA0 + index);
    *(void **)buffer = head;
    *(void **)((u8 *)buffer + 4) = 0;
    if (head != 0) {
        *(void **)((u8 *)*(void **)((u8 *)&lbl_8035BEA0 + index) + 4) = buffer;
        *(void **)((u8 *)&lbl_8035BEA0 + index) = buffer;
    } else {
        *(void **)((u8 *)&lbl_8035BEA0 + index) = buffer;
        *(void **)((u8 *)&lbl_8035BF20 + index) = buffer;
    }
    *(s32 *)((u8 *)buffer + 0xC) = queueId;
    OSRestoreInterrupts(interrupts);
}

#pragma push
#pragma opt_unroll_loops off
#pragma ctrloop on
void TRKGetInput(void) {
    extern u8 lbl_8035BFA0[];
    extern s32 lbl_8055D6F8;
    extern s32 lbl_8055D6F4;
    extern s32 lbl_8055D6F0;
    int i;

    lbl_8055D728 = 0;
    lbl_8055D724 = 0;
    lbl_8055D720 = 0;
    lbl_8055D71C = 0;
    lbl_8055D718 = 0;
    lbl_8055D714 = 0;
    lbl_8055D6F8 = 0;
    lbl_8055D6F4 = 1;
    lbl_8055D6F0 = 2;

    for (i = 0; i < 0x120; i++) {
        ((u32 *)lbl_8035BFA0)[i] = 0;
        ((u32 *)(lbl_8035BFA0 + 0x1B00))[i] = 0;
        ((u32 *)(lbl_8035BFA0 + 0xD80))[i] = 0;
    }
}
#pragma pop


/* Disable serial input by clearing the three AX aux input callbacks (A/B/C). */
void usr_puts_serial(void) {
    lbl_8055D728 = 0;
    lbl_8055D724 = 0;
    lbl_8055D720 = 0;
}

void TRKDispatchMessage(void **out) {
    /* Return the current AUX-A DSP input buffer through *out, or NULL when no
     * AUX-A callback is registered. lbl_8055D728 = AUX-A callback,
     * lbl_8055D6F8 = DSP write ring index, lbl_8035BFA0 = AUX-A buffer array
     * (0x480 bytes per ring slot). */
    extern u8 lbl_8035BFA0[];
    extern s32 lbl_8055D6F8;
    if (lbl_8055D728 != 0) {
        *out = lbl_8035BFA0 + lbl_8055D6F8 * 0x480;
        return;
    }
    *out = 0;
}

void __AXGetAuxAOutput(void **out) {
    /* Return the current read-ring slot of the AUX-A output buffer lbl_8035BFA0
     * (0x480 bytes per slot, read ring index lbl_8055D6F4) through *out. */
    extern u8 lbl_8035BFA0[];
    extern s32 lbl_8055D6F4;
    *out = lbl_8035BFA0 + lbl_8055D6F4 * 0x480;
}

extern u8 lbl_8035DAA0[];
extern u8 lbl_8035BFA0[];
extern s32 lbl_8055D6F8;
extern s32 lbl_8055D6F4;
void __AXGetAuxAInputDpl2(void **out) {
    /* Return a pointer into the current write-ring slot of the AUX-A Dolby Pro
     * Logic 2 input buffer lbl_8035DAA0 (0x480 bytes/slot), at byte offset 0x180. */
    *out = lbl_8035DAA0 + lbl_8055D6F8 * 0x480 + 0x180;
}

void __AXGetAuxAOutputDpl2R(void **out) {
    /* Return a pointer into the current read-ring slot of the AUX-A Dolby Pro
     * Logic 2 output buffer lbl_8035BFA0 (0x480 bytes/slot), at byte offset 0x180. */
    *out = lbl_8035BFA0 + lbl_8055D6F4 * 0x480 + 0x180;
}

// Returns the AUX-A Dolby Pro Logic II left-surround output buffer through *out:
// the current ring slot (lbl_8055D6F4) of the 0x480-byte-per-slot AUX-A output
// array (lbl_8035BFA0), plus the 0x300-byte Ls block offset.
void __AXGetAuxAOutputDpl2Ls(void **out) {
    *out = lbl_8035BFA0 + lbl_8055D6F4 * 0x480 + 0x300;
}

void __AXGetAuxAOutputDpl2Rs(void **out) {
    /* Write the AUX-A DPL2 rear-surround (Rs) output buffer for the current DSP
     * read position into *out; REXE01 keeps AX state as raw labels. */
    *out = lbl_8035DAA0 + lbl_8055D6F4 * 0x480 + 0x180;
}

/* Return the DSP's current auxiliary-A input buffer through *out, or NULL when
 * no AUX-A callback is registered. REXE01 keeps the AX state as raw labels:
 * lbl_8055D724 = AUX-A callback, lbl_8055D6F8 = DSP write ring index and
 * lbl_8035CD20 = AUX-A buffer array (0x480 bytes per ring slot). */
void __AXGetAuxAInput(void **out) {
    extern u8 lbl_8035CD20[];
    extern s32 lbl_8055D6F8;
    if (lbl_8055D724 != 0) {
        *out = lbl_8035CD20 + lbl_8055D6F8 * 0x480;
        return;
    }
    *out = 0;
}

void __AXGetAuxBOutput(void **out) {
    extern u8 lbl_8035CD20[];
    extern s32 lbl_8055D6F4;
    /* Return the current read-ring slot of the AUX-B output buffer lbl_8035CD20
     * (0x480 bytes per slot) through *out. */
    *out = lbl_8035CD20 + lbl_8055D6F4 * 0x480;
}

void __AXGetAuxBInputDpl2(void **out) {
    /* Return a pointer into the current write-ring slot of the AUX-B Dolby Pro
     * Logic 2 input buffer lbl_8035DAA0 (0x480 bytes/slot), at byte offset 0x300. */
    *out = lbl_8035DAA0 + lbl_8055D6F8 * 0x480 + 0x300;
}

extern u8 lbl_8035CD20[];
void __AXGetAuxBOutputDpl2R(void **out) {
    /* Return a pointer into the current read-ring slot of the AUX-B Dolby Pro
     * Logic 2 output buffer lbl_8035CD20 (0x480 bytes/slot), at byte offset 0x180. */
    *out = lbl_8035CD20 + lbl_8055D6F4 * 0x480 + 0x180;
}

// Returns the AUX-B Dolby Pro Logic II left-surround output buffer through *out:
// the current ring slot (lbl_8055D6F4) of the 0x480-byte-per-slot AUX-B output
// array (lbl_8035CD20), plus the 0x300-byte Ls block offset.
void __AXGetAuxBOutputDpl2Ls(void **out) {
    *out = lbl_8035CD20 + lbl_8055D6F4 * 0x480 + 0x300;
}

void __AXGetAuxBOutputDpl2Rs(void **out) {
    /* Write the AUX-B DPL2 rear-surround (Rs) output buffer for the current DSP
     * read position into *out; REXE01 keeps AX state as raw labels. */
    *out = lbl_8035DAA0 + lbl_8055D6F4 * 0x480 + 0x300;
}

// Returns the current AuxB DSP input buffer in *out, or NULL when no AuxB callback is registered.
void __AXGetAuxBInput(void **out) {
    extern u8 lbl_8035DAA0[];
    extern s32 lbl_8055D6F8;
    if (lbl_8055D720 != 0) {
        *out = lbl_8035DAA0 + lbl_8055D6F8 * 0x480;
        return;
    }
    *out = 0;
}

/* Return the DSP's current AUX-C output buffer (0x480 bytes per ring slot) through *out. */
void __AXGetAuxCOutput(void **out) {
    extern u8 lbl_8035DAA0[];
    extern s32 lbl_8055D6F4;
    *out = lbl_8035DAA0 + lbl_8055D6F4 * 0x480;
}

#pragma opt_common_subs off
void InitMetroTRKCommTable(void)
{
  void *a[4];
  void *c[3];
  void *b[4];
  void *d[3];
  void *e[3];
  struct TRKBases
  {
    u8 *b0;
    u8 *b1;
    u8 *b2;
  };
  struct TRKBases bs;
  u8 *base = lbl_8035BFA0;
  s32 i8 = lbl_8055D6F8 * 0x480;
  s32 i4 = lbl_8055D6F4 * 0x480;
  bs.b0 = lbl_8035BFA0;
  bs.b1 = bs.b0 + 0xD80;
  bs.b2 = bs.b0 + 0x1B00;
  lbl_8055D700 = bs.b2 + i8;
  lbl_8055D70C = bs.b0 + i4;
  lbl_8055D708 = bs.b1 + i8;
  lbl_8055D710 = bs.b0 + i8;
  lbl_8055D6FC = bs.b2 + i4;
  lbl_8055D704 = bs.b1 + i4;
  if (lbl_8055D728 != 0)
  {
    if (((u32) lbl_8055D740) == 2)
    {
      s32 o = lbl_8055D6F0 * 0x480;
      u8 *p = bs.b0 + o;
      u8 *q = bs.b2 + o;
      a[0] = p;
      a[1] = p + 0x180;
      a[2] = p + 0x300;
      a[3] = q + 0x180;
      DCInvalidateRange(a[0], 0x480);
      DCInvalidateRange(a[3], 0x180);
      ((TRKCommFn) lbl_8055D728)(a, lbl_8055D71C);
      DCFlushRangeNoSync(a[0], 0x480);
      DCFlushRangeNoSync(a[3], 0x180);
    }
    else
    {
      u8 *p = bs.b0 + (lbl_8055D6F0 * 0x480);
      c[0] = p;
      c[1] = p + 0x180;
      c[2] = p + 0x300;
      DCInvalidateRange(c[0], 0x480);
      ((TRKCommFn) lbl_8055D728)(c, lbl_8055D71C);
      DCFlushRangeNoSync(c[0], 0x480);
    }
  }
  if (lbl_8055D724 != 0)
  {
    u8 *b2 = base + (0x1B00 & 0xFF);
    u8 *b1 = base + 0xD80;
    if (((u32) lbl_8055D740) == 2)
    {
      s32 o = ((lbl_8055D6F0 * 9) << 7);
      u8 *p = b1 + o;
      u8 *q = b2 + o;
      b[0] = p;
      b[1] = p + 0x180;
      b[2] = p + 0x300;
      b[3] = q + 0x300;
      DCInvalidateRange(b[0], 0x480);
      DCInvalidateRange(b[3], 0x180);
      ((TRKCommFn) lbl_8055D724)(b, lbl_8055D718);
      DCFlushRangeNoSync(b[0], 0x480);
      DCFlushRangeNoSync(b[3], 0x180);
    }
    else
    {
      u8 *p = b1 + (lbl_8055D6F0 * 0x480);
      d[0] = p;
      d[1] = p + 0x180;
      d[2] = p + 0x300;
      DCInvalidateRange(d[0], 0x480);
      if (1)
      {
        ((TRKCommFn) lbl_8055D724)(d, lbl_8055D718);
        DCFlushRangeNoSync(d[0], (long long) 0x480);
      }
    }
  }
  if (lbl_8055D720 != 0)
  {
    if (((u32) lbl_8055D740) != 2)
    {
      u8 *b2 = lbl_8035BFA0 + 0x1B00;
      u8 *p = b2 + (lbl_8055D6F0 * 0x480);
      e[0] = p;
      e[1] = p + 0x180;
      e[2] = p + 0x300;
      DCInvalidateRange(e[0], 0x480);
      ((TRKCommFn) lbl_8055D720)(e, lbl_8055D714);
      DCFlushRangeNoSync(e[0], 0x480);
    }
  }
  lbl_8055D6F8 = (((u32) lbl_8055D6F8) + 1) % 3;
  lbl_8055D6F4 = (((u32) lbl_8055D6F4) + 1) % 3;
  lbl_8055D6F0 = (((u32) lbl_8055D6F0) + 1) % 3;
}
#pragma opt_common_subs reset
void AXRegisterAuxACallback(void *callback, void *context) {
    /* Register the AX auxiliary-A bus DSP callback and the user context passed to it. */
    lbl_8055D728 = callback;
    lbl_8055D71C = context;
}

void AXRegisterAuxBCallback(void *callback, void *context) {
    /* Register the AX auxiliary-B bus DSP callback and the user context passed to it. */
    lbl_8055D724 = callback;
    lbl_8055D718 = context;
}

void AXRegisterAuxCCallback(void *callback, void *context) {
    /* Register the AX auxiliary-C bus DSP callback and the user context passed to it. */
    lbl_8055D720 = callback;
    lbl_8055D714 = context;
}

/* Retrieve the registered AUX A DSP callback and its user context. */
void AXGetAuxACallback(void **callback, void **context) {
    *callback = lbl_8055D728;
    *context = lbl_8055D71C;
}

/* Retrieve the registered AUX B DSP callback and its user context. */
void AXGetAuxBCallback(void **callback, void **context) {
    *callback = lbl_8055D724;
    *context = lbl_8055D718;
}

/* Retrieve the AX auxiliary-C bus callbacks registered via AXRegisterAuxCCallback:
   lbl_8055D720 is the callback and lbl_8055D714 the argument passed to it. */
void AXGetAuxCCallback(void **outCallback, void **outArg) {
    *outCallback = lbl_8055D720;
    *outArg = lbl_8055D714;
}

/* Running total of the items written into the current gdev CC audio-state
 * message (lbl_8055D73C, ccMessageId in CircleBufferReadBytes). */
void* getCCMessageItemCount(void) {
    /* Getter for the item count of the current CC audio-state message. */
    return lbl_8055D73C;
}

#pragma dont_inline on
/* Hand out the next MetroTRK gdev "CC" ring buffer: return the buffer that is
 * current right now, then swap to the other 0x300-byte buffer and point the write
 * pointer at its start so the next CC message lands there. */
void *gdev_cc_initialize(void) {
    u8 *buffer = &gCCBuffers[gCCBufferIndex * 0x300];

    gCCBufferIndex = (gCCBufferIndex + 1) & 1;
    gCCWritePtr = &gCCBuffers[gCCBufferIndex * 0x300];
    return buffer;
}

extern void DCFlushRange(void *, u32);
extern void *__AXFXGetLfoSinTable_8003313C(void);
extern void *__AXGetStudio_800324C4(void);
extern u8 lbl_802FEDA0[];
/* Item tags of the MetroTRK gdev CC audio-state message written by
 * CircleBufferReadBytes: a list of 16-bit words, every item a tag followed by
 * its value as a high and a low half word. */
enum {
    CC_TAG_STUDIO = 0,           /* the AX studio, __AXGetStudio() */
    CC_TAG_BLOCK_0 = 1,          /* voice block address; one tag per audio mode */
    CC_TAG_BLOCK_1 = 2,
    CC_TAG_BLOCK_2 = 3,
    CC_TAG_LFO_SIN = 4,          /* __AXFXGetLfoSinTable() */
    CC_TAG_AUX_BEGIN = 5,        /* no value: the AUX buffers below follow */
    CC_TAG_AUX_A = 6,            /* stereo: AUX-A input + output */
    CC_TAG_AUX_B = 7,            /* stereo: AUX-B input + output */
    CC_TAG_AUX_C = 8,            /* stereo: AUX-C input + output */
    CC_TAG_AUX_A_DPL2 = 9,       /* Dolby Pro Logic II: AUX-A input + 5 outputs */
    CC_TAG_AUX_B_DPL2 = 10,      /* Dolby Pro Logic II: AUX-B input + 5 outputs */
    CC_TAG_WAVE_TABLE = 0xA,     /* address of the 4032-byte sine table lbl_802FEDA0 */
    CC_TAG_MASK = 0xB,           /* the 0x8000 "all channels" mask */
    CC_TAG_BUFFERS_STEREO = 0xC, /* voice block + AI DMA buffer, stereo mode */
    CC_TAG_BUFFERS_DPL2 = 0xD,   /* voice block + AI DMA buffer, DPL2 mode */
    CC_TAG_RING_LISTS = 0xE,     /* the four sound ring lists */
    CC_TAG_END = 0xF             /* no value: closes the message */
};
#pragma dont_inline on
/* Builds the MetroTRK gdev "CC" audio-state message in the current 0x300-byte CC
 * ring buffer: a list of tagged 16-bit items (see the CC_TAG_ enum) describing
 * where the audio system's buffers are, so the host tool can go and read them -
 * the AX studio, the voice block, the LFO sine table, every AUX input and output
 * buffer actually in use (the set depends on the audio mode, 2 = Dolby Pro Logic
 * II), the four sound ring lists and the AI DMA buffer that is about to be
 * filled.  lbl_8055D73C keeps a running total of the items written, which
 * getCCMessageItemCount hands back, and the buffer is flushed to memory at the end.
 * Called by AXOutNewFrame and by the audio start-up AXOutInit. */
/* Build the DSP command buffer describing voice block, DMA buffer, AUX inputs and ring lists, then flush it to the DSP. */ /* Build the DSP command buffer describing voice block, DMA buffer, AUX inputs and ring lists, then flush it to the DSP. */ void CircleBufferReadBytes(u32 voiceBlock, u32 dmaBuffer, void *ringLists) {
#define ccWritePtr  gCCWritePtr /* write position in the current CC buffer */
#define ccMessageId lbl_8055D73C /* running total of the items written */
#define ccMode      lbl_8055D740 /* audio mode; 2 selects the DPL2 items */
#define ccReady     lbl_8055D738 /* send the wave table item when set */
#define ccMask1     gCCMask1 /* AUX-A/B/C channel masks, 0x8000 by default */
#define ccMask2     gCCMask2
#define ccMask3     lbl_8055D730
#define ccWaveTable lbl_802FEDA0 /* 4032-byte sine table the host reads */
    void *value;
    void *flushStart;

    flushStart = ccWritePtr;
    ccMessageId = (void *)0x1E83;
    value = __AXGetStudio_800324C4();
    *(u16 *)ccWritePtr = CC_TAG_STUDIO;
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)(u32)value;
    ccWritePtr = (u8 *)ccWritePtr + 2;
    ccMessageId = (void *)((u32)ccMessageId + 0x1096);

    switch ((s32)ccMode) {
    case 0:
        *(u16 *)ccWritePtr = CC_TAG_BLOCK_0;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)(voiceBlock >> 16);
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)voiceBlock;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        ccMessageId = (void *)((u32)ccMessageId + 0x2DD);
        break;
    case 1:
        *(u16 *)ccWritePtr = CC_TAG_BLOCK_1;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)(voiceBlock >> 16);
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)voiceBlock;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        ccMessageId = (void *)((u32)ccMessageId + 0x33D);
        break;
    case 2:
        *(u16 *)ccWritePtr = CC_TAG_BLOCK_2;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)(voiceBlock >> 16);
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)voiceBlock;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        ccMessageId = (void *)((u32)ccMessageId + 0x39D);
        break;
    }

    value = __AXFXGetLfoSinTable_8003313C();
    *(u16 *)ccWritePtr = CC_TAG_LFO_SIN;
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)(u32)value;
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = CC_TAG_AUX_BEGIN;
    ccWritePtr = (u8 *)ccWritePtr + 2;

    if ((u32)ccMode == 2) {
        TRKDispatchMessage(&value); /* AUX-A input */
        if (value != 0) {
            *(u16 *)ccWritePtr = CC_TAG_AUX_A_DPL2;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = ccMask1;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxAInputDpl2(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxAOutput(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxAOutputDpl2R(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxAOutputDpl2Ls(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxAOutputDpl2Rs(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            ccMessageId = (void *)((u32)ccMessageId + 0x6D3);
        }
        __AXGetAuxAInput(&value); /* AUX-B input */
        if (value != 0) {
            *(u16 *)ccWritePtr = CC_TAG_AUX_B_DPL2;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = ccMask2;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxBInputDpl2(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxBOutput(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxBOutputDpl2R(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxBOutputDpl2Ls(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxBOutputDpl2Rs(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            ccMessageId = (void *)((u32)ccMessageId + 0x6D3);
        }
    } else {
        TRKDispatchMessage(&value); /* AUX-A input */
        if (value != 0) {
            *(u16 *)ccWritePtr = CC_TAG_AUX_A;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = ccMask1;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxAOutput(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            ccMessageId = (void *)((u32)ccMessageId + 0x4E1);
        }
        __AXGetAuxAInput(&value); /* AUX-B input */
        if (value != 0) {
            *(u16 *)ccWritePtr = CC_TAG_AUX_B;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = ccMask2;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxBOutput(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            ccMessageId = (void *)((u32)ccMessageId + 0x4E1);
        }
        __AXGetAuxBInput(&value); /* AUX-C input */
        if (value != 0) {
            *(u16 *)ccWritePtr = CC_TAG_AUX_C;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = ccMask3;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            __AXGetAuxCOutput(&value);
            *(u16 *)ccWritePtr = (u16)((u32)value >> 16);
            ccWritePtr = (u8 *)ccWritePtr + 2;
            *(u16 *)ccWritePtr = (u16)(u32)value;
            ccWritePtr = (u8 *)ccWritePtr + 2;
            ccMessageId = (void *)((u32)ccMessageId + 0x4E1);
        }
    }

    if (ccReady != 0) {
        *(u16 *)ccWritePtr = CC_TAG_MASK;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = 0x8000;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = CC_TAG_WAVE_TABLE;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)((u32)ccWaveTable >> 16);
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)(u32)ccWaveTable;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        ccMessageId = (void *)((u32)ccMessageId + 0x73A);
    }

    *(u16 *)ccWritePtr = CC_TAG_RING_LISTS;
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)(((u32 *)ringLists)[0] >> 16);
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)((u32 *)ringLists)[0];
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)(((u32 *)ringLists)[1] >> 16);
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)((u32 *)ringLists)[1];
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)(((u32 *)ringLists)[2] >> 16);
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)((u32 *)ringLists)[2];
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)(((u32 *)ringLists)[3] >> 16);
    ccWritePtr = (u8 *)ccWritePtr + 2;
    *(u16 *)ccWritePtr = (u16)((u32 *)ringLists)[3];
    ccWritePtr = (u8 *)ccWritePtr + 2;
    ccMessageId = (void *)((u32)ccMessageId + 0x199);

    if ((u32)ccMode == 2) {
        *(u16 *)ccWritePtr = CC_TAG_BUFFERS_DPL2;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)(voiceBlock >> 16);
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)voiceBlock;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)(dmaBuffer >> 16);
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)dmaBuffer;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        ccMessageId = (void *)((u32)ccMessageId + 0x2AF);
    } else {
        *(u16 *)ccWritePtr = CC_TAG_BUFFERS_STEREO;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)(voiceBlock >> 16);
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)voiceBlock;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)(dmaBuffer >> 16);
        ccWritePtr = (u8 *)ccWritePtr + 2;
        *(u16 *)ccWritePtr = (u16)dmaBuffer;
        ccWritePtr = (u8 *)ccWritePtr + 2;
        ccMessageId = (void *)((u32)ccMessageId + 0x299);
    }

    *(u16 *)ccWritePtr = CC_TAG_END;
    ccWritePtr = (u8 *)ccWritePtr + 2;
    ccMessageId = (void *)((u32)ccMessageId + 0x1E);
    DCFlushRange(flushStart, 0x300);
#undef ccWaveTable
#undef ccMask3
#undef ccMask2
#undef ccMask1
#undef ccReady
#undef ccMode
#undef ccMessageId
#undef ccWritePtr
}
#pragma dont_inline reset
void CircleBufferWriteBytes(void) {
    /* Initialize the MetroTRK gdev CC ring-buffer state: reset the mode and
       buffer index, point the trace writer at the static 0x300-byte buffer,
       flag it ready, and load the three 16-bit CC mask values (0x8000). */
#define ccMode        lbl_8055D740
#define ccBufferIndex gCCBufferIndex
#define ccWritePtr    gCCWritePtr
#define ccReady       lbl_8055D738
#define ccMask1       gCCMask1
#define ccMask2       gCCMask2
#define ccMask3       lbl_8055D730
    ccMode = 0;
    ccBufferIndex = 0;
    ccWritePtr = gCCBuffers;
    ccReady = 1;
    ccMask1 = 0x8000;
    ccMask2 = 0x8000;
    ccMask3 = 0x8000;
#undef ccMask3
#undef ccMask2
#undef ccMask1
#undef ccReady
#undef ccWritePtr
#undef ccBufferIndex
#undef ccMode
}

/* No-op MetroTRK stub invoked by the TRKReadBuffer_ui32 diagnostic sequence. */
void noopTrkReadCallback(void) {
}

extern void *lbl_8055D740;
void TRKSetCCMode(void* mode) {
    /* Set the MetroTRK communication-channel mode global (ccMode); 2 selects the DPL2 items. */
    lbl_8055D740 = mode;
}

/* Getter for MetroTRK's first debug CC AUX channel mask (gCCMask1, 0x8000 by default). */
u16 TRKGetCCMask1(void) {
    return gCCMask1;
}

/* Getter for MetroTRK's second debug CC channel mask (gCCMask2). */
u16 TRKGetCCMask2(void) {
    return gCCMask2;
}

u16 TRKGetCCMask3(void) {
    /* Getter for the third debug CC channel mask (ccMask3 at lbl_8055D730). */
    return lbl_8055D730;
}

void TRKSetCCMask1(unsigned short mask) {
    /* Setter for the first MetroTRK debug CC AUX channel mask (ccMask1 at gCCMask1). */
    gCCMask1 = mask;
}

void TRKSetCCMask2(unsigned short mask) {
    /* Setter for the second MetroTRK debug CC channel mask (ccMask2 at gCCMask2). */
    gCCMask2 = mask;
}

void TRKSetCCMask3(unsigned short mask) {
    /* Setter for the third MetroTRK debug CC channel mask (ccMask3 at lbl_8055D730). */
    lbl_8055D730 = mask;
}

typedef struct _AXPROFILE_80031C {
    s64 timeBegin;
    s64 timeProcessAuxBegin;
    s64 timeProcessAuxEnd;
    s64 timeUserFrameBegin;
    s64 timeUserFrameEnd;
    s64 timeEnd;
    s32 numVoices;
    u32 pad_34;
} AXPROFILE_80031C;

typedef struct _AXOutBss {
    AXPROFILE_80031C profile;
    u8 pad_38[8];
    s16 rmtOutBuffer[4][180];
    u8 outSBuffer[768];
    u32 outBuffer[3][96];
} AXOutBss;

u64 AXLocalProfile[7] __attribute__((aligned(32)));
static s16 __AXRmtOutBuffer[4][180] __attribute__((aligned(32)));
static u8 __AXOutSBuffer[768] __attribute__((aligned(32)));
static u32 __AXOutBuffer[3][96] __attribute__((aligned(32)));
extern volatile u32 AXOutFrame;
extern s32 AXRmtDspPtr, AXRmtBuffLen, AXRmtCpuPtr;
extern void __AXSyncPBs_80032EAC(u32);
extern void __AXPrintStudio(void);
extern void *gdev_cc_initialize(void);
extern void DSPSendMailToDSP(u32);
extern s32 DSPCheckMailToDSP(void);
extern void TRKReadBuffer1_ui64(void);
extern void InitMetroTRKCommTable(void);
extern s32 AXGetNumVoices(void);
extern void CircleBufferReadBytes(u32, u32, void *);
extern void *__AXGetCurrentProfile(void);
/* One frame of the debug (MetroTRK) AX output path: stamp the frame profile,
 * sync the DSP voice parameter blocks, hand the DSP the command list and the
 * MetroTRK CC list, drain the TRK buffers, call the registered frame callback,
 * publish the next 0x12-sample slice of each RMT ring buffer, restart AI DMA in
 * 2-slot mode and copy the frame timings into the host's profile slot.
 * `baseCycles` is the DSP startup time passed to __AXSyncPBs. */
void AXOutNewFrame(u32 baseCycles) {
    AXPROFILE_80031C *currentProfile;
    void *commandList;
    void *rmtBuffers[4];
    s32 nextRmtDspPtr;

#define profile ((AXPROFILE_80031C *)AXLocalProfile)

    profile->timeBegin = OSGetTime();
    __AXSyncPBs_80032EAC(baseCycles);
    __AXPrintStudio();

    /* 0xBABE0080 is the DSP mail header announcing "command list address follows". */
    commandList = gdev_cc_initialize();
    DSPSendMailToDSP(0xBABE0080);
    while (DSPCheckMailToDSP() != 0) {}
    DSPSendMailToDSP((u32)commandList);
    while (DSPCheckMailToDSP() != 0) {}

    TRKReadBuffer1_ui64();

    profile->timeProcessAuxBegin = OSGetTime();
    InitMetroTRKCommTable();
    profile->timeProcessAuxEnd = OSGetTime();

    profile->timeUserFrameBegin = OSGetTime();
    if (AXOutAiDmaCallback != 0) {
        ((void (*)(void))AXOutAiDmaCallback)();
    }
    profile->timeUserFrameEnd = OSGetTime();

    /* Publish the 0x12-sample slice each RMT ring buffer has just received, then
       advance the DSP read pointer (wrapping at the buffer end). */
    rmtBuffers[0] = &__AXRmtOutBuffer[0][AXRmtDspPtr];
    rmtBuffers[1] = &__AXRmtOutBuffer[1][AXRmtDspPtr];
    rmtBuffers[2] = &__AXRmtOutBuffer[2][AXRmtDspPtr];
    rmtBuffers[3] = &__AXRmtOutBuffer[3][AXRmtDspPtr];

    nextRmtDspPtr = AXRmtDspPtr + 0x12;
    if (nextRmtDspPtr >= AXRmtBuffLen) {
        nextRmtDspPtr = 0;
    }

    if (AXRmtCpuPtr >= AXRmtDspPtr && AXRmtCpuPtr < AXRmtDspPtr + 0x12) {
        AXRmtCpuPtr = nextRmtDspPtr;
    }

    AXRmtDspPtr = nextRmtDspPtr;
    CircleBufferReadBytes((u32)__AXOutSBuffer, (u32)__AXOutBuffer[AXOutFrame], rmtBuffers);
    AXOutFrame++;

    /* 3-slot ring mode just wraps; 2-slot AI DMA mode must re-arm the next block. */
    if (AXOutputRingMode == 1) {
        AXOutFrame %= 3;
    } else {
        AXOutFrame &= 1;
        AIInitDMA(__AXOutBuffer[AXOutFrame], 0x180);
    }

    profile->timeEnd = OSGetTime();
    profile->numVoices = AXGetNumVoices();

    currentProfile = (AXPROFILE_80031C *)__AXGetCurrentProfile();
    if (currentProfile != 0) {
        u8 *__dst = (u8 *)currentProfile;
        u8 *__src = (u8 *)AXLocalProfile;
        int i;
        for (i = 0; i < (int)sizeof(AXPROFILE_80031C); i++) {
            *__dst = *__src;
            __dst++;
            __src++;
        }
    }

#undef profile
}
/* AI (audio interface) interrupt callback of the AX output path: when idle it
 * (re)stamps the frame-start time, then either runs one output frame here (DSP
 * task up) or asserts the DSP task and waits for the DSP to take over; in ring
 * mode it also hands the next 0x180-byte DMA block to the AI engine. */
void AXOutAiCallback(void) {
    #define AX_OUT_DSP_IDLE     0U  /* idle: capture the frame-start time */
    #define AX_OUT_DSP_UP       1U  /* DSP task up: run the frame in the callback */
    #define AX_OUT_DSP_WAITING  2U  /* task asserted: waiting for the DSP to take it */
    u64 time;
    if ((s32)AXOutDspState == 0) {
        time = OSGetTime();
        AXOutFrameTimeLo = (u32)time;
        AXOutFrameTimeHi = (u32)(time >> 32);
    }
    if (AXOutDspState == AX_OUT_DSP_UP) {
        AXOutDspState = AX_OUT_DSP_IDLE;
        AXOutNewFrame(0);
    } else {
        AXOutDspState = AX_OUT_DSP_WAITING;
        DSPAssertTask(AXDspTask);
    }
    if (AXOutputRingMode == 1U) {
        AIInitDMA(AXOutDmaBufs + AXOutDmaBufIndex * 0x180, 0x180);
        AXOutDmaBufIndex += 1;
        AXOutDmaBufIndex %= 3;
    }
    #undef AX_OUT_DSP_IDLE
    #undef AX_OUT_DSP_UP
    #undef AX_OUT_DSP_WAITING
}

extern s32 AXOutDspInitDone;
extern s32 AXOutDspDoneFlag;
extern s32 AXOutDspSleepQueue;
extern volatile u32 AXOutFrameTimeHi;
extern volatile u32 AXOutFrameTimeLo;
extern volatile u32 AXOutDmaBufIndex;
extern u32 AXOutDspState;
extern u32 AXOutputRingMode;
extern u8 AXOutDmaBufs[];
extern u8 AXDspTask[];
extern u64 OSGetTime(void);
extern void AXOutNewFrame(u32);
extern void OSWakeupThread(void *);
extern void DSPAssertTask(void *);
extern void AIInitDMA(void *, u32);
/* DSP-init callback for the audio task: signal that the DSP has run its init
 * routine, releasing AXOutDspTaskInit which spins on this flag until it is set. */
void __AXDSPInitCallback_80031F90(void) {
#define s_dspInitDone AXOutDspInitDone
    s_dspInitDone = 1;
#undef s_dspInitDone
}

/* AXOut DSP-task resume callback: if waiting on the assert, run the audio frame here; otherwise just mark the task up. */ void AXOutDspResumeCallback(void) {
    /* AXOut.c's DSP-task resume callback: AXOutDspTaskInit stores it at
     * __AXDSPTask + 0x2C, between __AXDSPInitCallback_80031F90 and
     * __AXDSPDoneCallback, and the DSP interrupt runs it when the audio task
     * resumes on the DSP.  Names this build lost: AXOutDspState is
     * __AXOutDspReady, AXOutFrameTimeHi/7C the time stamp AXOutAiCallback
     * (__AXOutAiCallback) takes when it asserts the task, and
     * AXOutNewFrame() is __AXOutNewFrame(). */
#define __AXOutDspReady       AXOutDspState
#define __AXDSPAssertTimeHi   AXOutFrameTimeHi
#define __AXDSPAssertTimeLo   AXOutFrameTimeLo
#define AX_OUT_DSP_IDLE       0U  /* nothing pending */
#define AX_OUT_DSP_UP         1U  /* DSP task is up: the AI callback runs the frame */
#define AX_OUT_DSP_W4_TASK    2U  /* task asserted: waiting for the DSP to take it */

    /* Waiting on the assert: run the audio frame here, giving __AXOutNewFrame()
     * the time the DSP took to take the task over.  Otherwise just mark the task
     * up and leave the next frame to the AI callback. */
    if (__AXOutDspReady == AX_OUT_DSP_W4_TASK) {
        __AXOutDspReady = AX_OUT_DSP_IDLE;
        AXOutNewFrame((u32)(OSGetTime() - (((u64)__AXDSPAssertTimeHi << 32) | __AXDSPAssertTimeLo)) >> 2);
    } else {
        __AXOutDspReady = AX_OUT_DSP_UP;
    }
#undef __AXOutDspReady
#undef __AXDSPAssertTimeHi
#undef __AXDSPAssertTimeLo
#undef AX_OUT_DSP_IDLE
#undef AX_OUT_DSP_UP
#undef AX_OUT_DSP_W4_TASK
}

/* DSP-task done callback: mark the audio task finished and wake the thread
 * sleeping on the DSP sleep queue. */
void __AXDSPDoneCallback(void) {
#define s_dspDoneFlag AXOutDspDoneFlag
#define s_dspSleepQueue AXOutDspSleepQueue /* queue __AXDSPDoneCallback wakes */
    s_dspDoneFlag = 1;
    OSWakeupThread(&s_dspSleepQueue);
#undef s_dspDoneFlag
#undef s_dspSleepQueue
}

/* Empty DSPTask.requestCallback (task + 0x34) of the AX output DSP task:
   AXOutDspTaskInit stores it with the init/resume/done callbacks, and the DSP
   invokes it on a request mail, for which AX output has no work. */
void AXOutDspRequestCallback(void) {
}

extern u8 sAXDspWorkArea[];
extern u8 sAXDspIramImage[];
extern u16 lbl_80558DE0;
extern u16 lbl_80558DE2;
extern u16 lbl_80558DE4;
extern void OSInitThreadQueue(void *);
extern s32 DSPReset(void);
extern void DSPInit(void);
extern void DSPAssertInt(void *);
#pragma push
#pragma opt_propagation off
/* Initialize the AX output DSP task: give it its IRAM image (0x2000 bytes) and
   work area, install the init/resume/done/request callbacks, reset and boot the
   DSP, then spin until the init callback sets AXOutDspInitDone. */
void AXOutDspTaskInit(void)
{
  u16 iramParam;
  struct 
  {
    u8 pad[4];
    u32 state;
    u8 pad8[4];
    void *iramImage;
    u32 iramParamField;
    u32 pad14;
    void *workArea;
    u32 iramLen;
    u32 pad20;
    u16 field24;
    u16 field26;
    void (*initCallback)(void);
    void (*resumeCallback)(void);
    void (*doneCallback)(void);
    void (*requestCallback)(void);
  } *task = (void *) AXDspTask;
  register void **iram = (void **) sAXDspIramImage;
  task->state = 0;
  AXOutDspInitDone = 0;
  iramParam = lbl_80558DE4;
  task->iramImage = iram;
  task->iramParamField = iramParam;
  task->pad14 = 0;
  task->workArea = sAXDspWorkArea;
  task->iramLen = 0x2000;
  task->pad20 = 0;
  task->field24 = lbl_80558DE0;
  task->field26 = lbl_80558DE2;
  task->initCallback = __AXDSPInitCallback_80031F90;
  task->resumeCallback = AXOutDspResumeCallback;
  task->doneCallback = __AXDSPDoneCallback;
  task->requestCallback = AXOutDspRequestCallback;
  AXOutDspDoneFlag = 0;
  OSInitThreadQueue(&AXOutDspSleepQueue);
  if (DSPReset() == 0)
  {
    DSPInit();
  }
  DSPAssertInt(AXDspTask);
  while (*(volatile s32 *)&AXOutDspInitDone == 0)
  {
  }

}
extern u32 setCallbackIntDisabled(u32);
extern void AIStartDMA(void);
extern s32 lbl_8055D768;
/* Initialize the AX output engine: reset frame/ring state, zero the three DSP output buffers and flush them, init the DSP task, register the AI callback, set the remote buffer pointers and start the AI DMA. */ void AXOutInit(s32 ringMode) {
    u32 i;
    void *buffers[4];
    u32 *p1;
    u32 *p2;
    u32 *p3;

    AXOutFrame = 0;
    AXOutDmaBufIndex = 0;
    AXOutputRingMode = ringMode;
    lbl_8055D768 = 0;

    p1 = (u32 *)__AXOutBuffer;
    for (i = 0; i < sizeof(__AXOutBuffer) / sizeof(u32); i++) {
        *p1++ = 0;
    }
    DCFlushRange(__AXOutBuffer, sizeof(__AXOutBuffer));

    p2 = (u32 *)__AXOutSBuffer;
    for (i = 0; i < sizeof(__AXOutSBuffer) / sizeof(u32); i++) {
        *p2++ = 0;
    }
    DCFlushRange(__AXOutSBuffer, sizeof(__AXOutSBuffer));

    p3 = (u32 *)__AXRmtOutBuffer;
    for (i = 0; i < sizeof(__AXRmtOutBuffer) / sizeof(u32); i++) {
        *p3++ = 0;
    }
    DCFlushRange(__AXRmtOutBuffer, sizeof(__AXRmtOutBuffer));

    AXOutDspTaskInit();
    setCallbackIntDisabled((u32)AXOutAiCallback);

    buffers[0] = __AXRmtOutBuffer[0];
    buffers[1] = __AXRmtOutBuffer[1];
    buffers[2] = __AXRmtOutBuffer[2];
    buffers[3] = __AXRmtOutBuffer[3];
    AXRmtCpuPtr = 0x12;
    AXRmtDspPtr = 0x12;
    AXRmtBuffLen = 0xB4;

    if (AXOutputRingMode == 1) {
        CircleBufferReadBytes((u32)__AXOutSBuffer, (u32)__AXOutBuffer[2], buffers);
    } else {
        CircleBufferReadBytes((u32)__AXOutSBuffer, (u32)__AXOutBuffer[1], buffers);
    }

    AXOutDspState = 1;
    AXOutAiDmaCallback = 0;
    if (AXOutputRingMode == 1) {
        AIInitDMA(__AXOutBuffer[AXOutDmaBufIndex], sizeof(__AXOutBuffer[0]));
        AXOutDmaBufIndex++;
        AXOutDmaBufIndex &= 1;
    } else {
        AIInitDMA(__AXOutBuffer[AXOutFrame], sizeof(__AXOutBuffer[0]));
    }
    AIStartDMA();
}

#pragma scheduling reset
/* Stops the AX audio output with interrupts kept off throughout: drops the AI
 * DMA callback so no more samples are requested, cancels the AX DSP task (its
 * 0x8 flags word, the SDK's DSP_TASK_CANCELED bit) so the DSP finishes it,
 * sleeps until that task's done callback __AXDSPDoneCallback wakes this thread,
 * and then stops the AI DMA. */
void AXOutQuit(void) {
    s32 enabled = OSDisableInterrupts();

    AXOutAiDmaCallback = 0;
    __DSPHandler(AXDspTask);
    OSSleepThread(&AXOutDspSleepQueue);
    AIStopDMA();
    OSRestoreInterrupts(enabled);
}

/* Registers the AI DMA completion callback, returning the previously registered callback. */
u32 AIRegisterDMACallback(u32 callback) {
    u32 oldCallback = AXOutAiDmaCallback;
    BOOL enabled = OSDisableInterrupts();
    AXOutAiDmaCallback = callback;
    OSRestoreInterrupts(enabled);
    return oldCallback;
}

/* Returns the unread sample count in the remote audio ring buffer: the write pointer (less a 0x24 margin)
 * minus the read pointer, wrapping around the buffer size on underflow. */
s32 AXRmtGetSamplesLeft(void) {
    s32 result;
    s32 available = AXRmtDspPtr - 0x24;
    if (available < 0) {
        available += AXRmtBuffLen;
    }
    result = available - AXRmtCpuPtr;
    if (result < 0) {
        return result + AXRmtBuffLen;
    }
    return result;
}

extern u8 lbl_8035EE60[];
extern void DCInvalidateRange(void *, u32);
#pragma opt_common_subs off
/* Copy up to `requested` 16-bit samples of AXR remote audio channel `channel` from
   the ring buffer into `dst`, clamping to the samples currently available, and
   invalidate the DCache over the channel's buffer afterwards; returns the count copied. */
s32 AXRmtGetSamples(s32 channel, s16 *dst, s32 requested) {
    s32 count;
    s32 index;
    s32 i;
    count = AXRmtDspPtr - 0x24;
    if (count < 0) count += AXRmtBuffLen;
    count = count - AXRmtCpuPtr;
    if (count < 0) count += AXRmtBuffLen;
    if (requested > count) {
        goto done_clamp;
    }
    count = requested;
done_clamp:
    index = *(volatile s32 *)&AXRmtCpuPtr;
    for (i = count; i > 0; i--) {
        *dst++ = *(s16 *)((index << 1) + (u32)(lbl_8035EE60 + channel * 0x168));
        index++;
        if (index >= AXRmtBuffLen) index = 0;
    }
    DCInvalidateRange(lbl_8035EE60 + channel * 0x168, AXRmtBuffLen << 1);
    return count;
}
#pragma opt_common_subs reset
void AXRmtAdvancePtr(s32 samples) {
    /* Advance the remote audio read pointer, clamping to the available sample space in the ring buffer. */
    s32 available;
    available = AXRmtDspPtr - 0x24;
    if (available < 0) available += AXRmtBuffLen;
    available -= AXRmtCpuPtr;
    if (available < 0) available += AXRmtBuffLen;
    if (samples > available) samples = available;
    AXRmtCpuPtr += samples;
    if (AXRmtCpuPtr >= AXRmtBuffLen) {
        AXRmtCpuPtr -= AXRmtBuffLen;
    }
}

extern u8 sAXStudioStorage[];
void *__AXGetStudio_800324C4(void) {
    /* Return the pointer to the AX studio parameter block (AXSPB). */
    #define s_axStudio sAXStudioStorage
    return s_axStudio;
    #undef s_axStudio
}

