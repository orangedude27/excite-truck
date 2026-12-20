#include <revolution/OS.h>
#include <revolution/PAD.h>
#include <revolution/SI.h>
#include <string.h>

#define PAD_MAX_CONTROLLER 4

#define PAD_BUTTON_A 0x0100
#define PAD_BUTTON_B 0x0200
#define PAD_BUTTON_X 0x0400
#define PAD_BUTTON_Y 0x0800
#define PAD_BUTTON_START 0x1000
#define PAD_TRIGGER_L 0x0040
#define PAD_TRIGGER_R 0x0020

#define PAD_CHAN0_BIT 0x80000000
#define PAD_CHAN1_BIT 0x40000000
#define PAD_CHAN2_BIT 0x20000000
#define PAD_CHAN3_BIT 0x10000000

/* Forward declarations */
void UpdateOrigin(s32 chan);
void padProbeCallback(s32 chan, u32 status);
void padDeviceProbeCallback(s32 chan, u32 status);
void padTypeCallback(s32 chan, u32 type);
BOOL padBeginProbe(u32 mask);
BOOL padStartProbe(u32 chanMask);
BOOL fn_800569D0(void);
void SPEC0_MakeStatus(s32 chan, PADStatus* status, u32 data[2]);
void SPEC1_MakeStatus(s32 chan, PADStatus* status, u32 data[2]);
void PADMakeStatus(s32 chan, PADStatus* status, u32 data[2]);
BOOL padShutdown(BOOL final, u32 event);
void SamplingHandler(s16 intr, OSContext* ctx);
BOOL __PADDisableRecalibration(BOOL disable);
BOOL siTransferBusy(void);

extern void SIRefreshSamplingRate(void);
extern void SIWriteOutBuffer(s32 chan, u32 command);
extern void clearRetraceValidFlag(void);
extern int __cntlzw(unsigned int);
extern BOOL lbl_8055DB2C;

/* .data */
char sPadVersionString[] =
    "<< RVL_SDK - PAD \trelease build: Sep  7 2006 07:20:50 (0x4200_60422) >>";

OSShutdownFunctionInfo sPadShutdownInfo = {
    padShutdown,
    127,
    NULL,
    NULL
};

/* .bss */
static PADStatus Origin[PAD_MAX_CONTROLLER];
static u32 Type[PAD_MAX_CONTROLLER];
static u32 CmdProbeDevice[PAD_MAX_CONTROLLER];
static PADStatus Prev[PAD_MAX_CONTROLLER];
#define lbl_8038F080 ((u8*)Origin)
#define lbl_8038F0C0 CmdProbeDevice

/* .sdata */
const char* sPadVersion = sPadVersionString;
s32 sProbeChan = 32;
u32 lbl_80558F78 = PAD_CHAN0_BIT | PAD_CHAN1_BIT | PAD_CHAN2_BIT | PAD_CHAN3_BIT;
static u32 sPadConfig = 0x00000300;
u32 sPadSpec = 5;
void (*sMakeStatusFn)(s32 chan, PADStatus* status, u32 data[2]) = PADMakeStatus;
char sProbeCmdA[4] = "A";
char sProbeCmdB[4] = "B";

/* .sbss */
BOOL sReprobeStarted;
BOOL sPadCallback;
u32 __PADSpec;
u32 sStickZeroedMask;
u32 sProbeFailMask;
u32 sProbeSkipMask;   /* channels kept out of the probe queue along with sProbeDoneMask (never written) */
u32 sProbeDoneMask;
u32 sRecalibrateMask;
u32 sProbeQueueMask;
u32 sPollChanMask;
u32 sPadInitDone[2];

#define PAD_ORIGIN(chan) ((PADStatus*)(lbl_8038F080 + (chan) * 12))

/* PAD per-channel state block: origin status, SI type and previous status. */
typedef struct PADBlock {
    PADStatus status[PAD_MAX_CONTROLLER]; /* 0x00 */
    u32 type[PAD_MAX_CONTROLLER];         /* 0x30 */
    u32 unk_0x40[PAD_MAX_CONTROLLER];     /* 0x40 */
    PADStatus prev[PAD_MAX_CONTROLLER];   /* 0x50 */
} PADBlock;

#define PAD_BLOCK ((PADBlock*)(void*)lbl_8038F080)


void UpdateOrigin(s32 chan) {
    u32 mask = PAD_CHAN0_BIT >> chan;
    PADStatus* origin = PAD_ORIGIN(chan);

    switch (sPadConfig & 0x00000700u) {
    case 0x00000000u:
    case 0x00000500u:
    case 0x00000600u:
    case 0x00000700u:
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x00000100u:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->analogA &= ~15;
        origin->analogB &= ~15;
        break;
    case 0x00000200u:
        origin->substickX &= ~15;
        origin->substickY &= ~15;
        origin->triggerLeft &= ~15;
        origin->triggerRight &= ~15;
        break;
    case 0x00000300u:
    case 0x00000400u:
        break;
    }

    origin->stickX -= 128;
    origin->stickY -= 128;
    origin->substickX -= 128;
    origin->substickY -= 128;

    if (lbl_80558F78 & mask) {
        if (origin->stickX > 64 && (SIGetType(chan) & 0xFFFF0000) == 0x09000000) {
            origin->stickX = 0;
        }
    }
}

/* SI transfer callback: on success, refresh PAD origin/response and enable polling, then advance probing to the next pending channel. */
void padProbeCallback(s32 chan, u32 status) {
    u32 response[2];
    s32 enabledChan;

    if ((status & 0xF) == 0) {
        UpdateOrigin(sProbeChan);
        enabledChan = sProbeChan;
        sPollChanMask |= PAD_CHAN0_BIT >> enabledChan;
        SIGetResponse(enabledChan, response);
        SIWriteOutBuffer(enabledChan, sPadConfig | 0x00400000);
        SIEnablePolling(sPollChanMask);
    }
    sProbeChan = __cntlzw(sProbeQueueMask);
    if (sProbeChan != 32) {
        sProbeQueueMask &= ~(PAD_CHAN0_BIT >> sProbeChan);
        memset(PAD_ORIGIN(sProbeChan), 0, sizeof(PADStatus));
        SIGetTypeAsync(sProbeChan, padTypeCallback);
    }
}

/* SI device-probe callback: on success reads the channel response, enables polling for it, then advances to the next queued channel and asks for its type. */ void padDeviceProbeCallback(s32 chan, u32 status) {
    u32 response[2];
    s32 runningChan;

    if ((status & 0xF) == 0) {
        runningChan = sProbeChan;
        sPollChanMask |= PAD_CHAN0_BIT >> runningChan;
        SIGetResponse(runningChan, response);
        SIWriteOutBuffer(runningChan, sPadConfig | 0x00400000);
        SIEnablePolling(sPollChanMask);
        sProbeDoneMask |= PAD_CHAN0_BIT >> sProbeChan;
    }
    sProbeChan = __cntlzw(sProbeQueueMask);
    if (sProbeChan != 32) {
        sProbeQueueMask &= ~(PAD_CHAN0_BIT >> sProbeChan);
        memset(PAD_ORIGIN(sProbeChan), 0, sizeof(PADStatus));
        SIGetTypeAsync(sProbeChan, padTypeCallback);
    }
}

#pragma optimization_level 3
/* SI controller-type probe callback: records the detected type, starts the probe transfer for supported devices (recalibrating when flagged), and advances to the next queued channel. */ void padTypeCallback(s32 chan, u32 type) {
    u32 chanBit;
    u32 resetChan;
    u32 recalibrate;
    BOOL rc;
    u32 response[2];
    (void)chan;
    resetChan = sProbeChan;
    chanBit = PAD_CHAN0_BIT >> resetChan;
    recalibrate = sRecalibrateMask & chanBit;
    sRecalibrateMask &= ~chanBit;
    rc = TRUE;
    if (type & 0x0F) {
        sProbeChan = __cntlzw(sProbeQueueMask);
        if (sProbeChan != 32) {
            sProbeQueueMask &= ~(PAD_CHAN0_BIT >> sProbeChan);
            memset(&Origin[sProbeChan], 0, sizeof(PADStatus));
            SIGetTypeAsync(sProbeChan, padTypeCallback);
        }
        return;
    }
    type &= ~0xFF;
    Type[resetChan] = type;
    if (((type & 0x18000000) != 0x08000000) || !(type & 0x01000000)) {
        sProbeChan = __cntlzw(sProbeQueueMask);
        if (sProbeChan != 32) {
            sProbeQueueMask &= ~(PAD_CHAN0_BIT >> sProbeChan);
            memset(&Origin[sProbeChan], 0, sizeof(PADStatus));
            SIGetTypeAsync(sProbeChan, padTypeCallback);
        }
        return;
    }
    if (sPadSpec < 2) {
        sPollChanMask |= chanBit;
        SIGetResponse(resetChan, response);
        SIWriteOutBuffer(resetChan, sPadConfig | 0x00400000);
        SIEnablePolling(sPollChanMask);
        sProbeChan = __cntlzw(sProbeQueueMask);
        if (sProbeChan != 32) {
            sProbeQueueMask &= ~(PAD_CHAN0_BIT >> sProbeChan);
            memset(&Origin[sProbeChan], 0, sizeof(PADStatus));
            SIGetTypeAsync(sProbeChan, padTypeCallback);
        }
        return;
    }
    if (!(type & 0x80000000) || (type & 0x04000000)) {
        if (recalibrate) {
            rc = SITransfer(sProbeChan, &sProbeCmdB, 3, &Origin[sProbeChan], 10, padProbeCallback, 0);
        } else {
            rc = SITransfer(sProbeChan, &sProbeCmdA, 1, &Origin[sProbeChan], 10, padProbeCallback, 0);
        }
    } else if ((type & 0x00100000) && !(type & 0x00080000) && !(type & 0x00040000)) {
        if (type & 0x40000000) {
            rc = SITransfer(resetChan, &sProbeCmdA, 1, &Origin[resetChan], 10, padProbeCallback, 0);
        } else {
            rc = SITransfer(resetChan, &CmdProbeDevice[resetChan], 3, &Origin[resetChan], 8, padDeviceProbeCallback, 0);
        }
    }
    if (!rc) {
        sProbeFailMask |= chanBit;
        sProbeChan = __cntlzw(sProbeQueueMask);
        if (sProbeChan != 32) {
            sProbeQueueMask &= ~(PAD_CHAN0_BIT >> sProbeChan);
            memset(&Origin[sProbeChan], 0, sizeof(PADStatus));
            SIGetTypeAsync(sProbeChan, padTypeCallback);
        }
    }
}
/* Queue channels for a controller-type probe: fold in pending masks, stop polling them, and start the next pending channel's async type query. */ BOOL padBeginProbe(u32 chanMask) {
    u32 disable;
    BOOL enabled = OSDisableInterrupts();
    chanMask |= sProbeFailMask;
    chanMask &= ~(sProbeDoneMask | sProbeSkipMask);
    sProbeFailMask = 0;
    sProbeQueueMask |= chanMask;
    disable = sProbeQueueMask & sPollChanMask;
    sPollChanMask &= ~chanMask;
    sStickZeroedMask &= ~chanMask;
    if (sPadSpec == 4) {
        sRecalibrateMask |= chanMask;
    }
    SIDisablePolling(disable);
    if (sProbeChan == 32) {
        sProbeChan = __cntlzw(sProbeQueueMask);
        if (sProbeChan != 32) {
            sProbeQueueMask &= ~(PAD_CHAN0_BIT >> sProbeChan);
            memset(PAD_ORIGIN(sProbeChan), 0, sizeof(PADStatus));
            SIGetTypeAsync(sProbeChan, padTypeCallback);
        }
    }
    OSRestoreInterrupts(enabled);
    return TRUE;
}

/* SDK PADReset(mask): queue the given controller channels for type probing - merge in
 * the channels whose probe failed, drop the ones already probed/skipped, stop polling
 * them, arm the recalibration mask unless recalibration is disabled by the OS flags
 * (OS_PAD_FLAGS bit 0x40, see __PADDisableRecalibration), then start type detection on
 * the first queued channel. The PAD shutdown handler calls it with all four bits. */
/* Queue the given controller channels for type probing (merging failed probes), stop polling them, arm recalibration unless disabled, and start async type detection on the first queued channel. */ BOOL padStartProbe(u32 chanMask) {
    BOOL enabled = OSDisableInterrupts();
    u32 pollingMask;

    chanMask |= sProbeFailMask;
    sProbeFailMask = 0;
    chanMask &= ~(sProbeDoneMask | sProbeSkipMask);
    sProbeQueueMask |= chanMask;
    pollingMask = sProbeQueueMask & sPollChanMask;
    sPollChanMask &= ~chanMask;
    sStickZeroedMask &= ~chanMask;
    if ((OS_PAD_FLAGS & PAD_FLAG_NO_RECALIBRATE) == 0) {
        sRecalibrateMask |= chanMask;
    }
    SIDisablePolling(pollingMask);
    if (sProbeChan == 32) {
        sProbeChan = __cntlzw(sProbeQueueMask);
        if (sProbeChan != 32) {
            sProbeQueueMask &= ~(PAD_CHAN0_BIT >> sProbeChan);
            memset(PAD_ORIGIN(sProbeChan), 0, sizeof(PADStatus));
            SIGetTypeAsync(sProbeChan, padTypeCallback);
        }
    }
    OSRestoreInterrupts(enabled);
    return TRUE;
}

#pragma push
#pragma opt_propagation on
BOOL fn_800569D0(void) {
    s64 time;
    u32 id;
    if (sPadInitDone[0]) {
        return TRUE;
    }
    OSRegisterVersion(sPadVersion);
    if (__PADSpec != 0) {
        u32 spec = __PADSpec;
        __PADSpec = 0;
        switch (spec) {
        case 0:
            sMakeStatusFn = SPEC0_MakeStatus;
            break;
        case 1:
            sMakeStatusFn = SPEC1_MakeStatus;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            sMakeStatusFn = PADMakeStatus;
            break;
        }
        sPadSpec = spec;
    }
    sPadInitDone[0] = TRUE;
    if (lbl_8055DB2C) {
        time = OSGetTime();
        *(u16*)0x800030E0 = ((time & 0xFFFFLL) + ((time >> 16) & 0xFFFFLL) + ((time >> 32) & 0xFFFFLL) + ((time >> 48) & 0xFFFFLL)) & 0x3FFF;
        sRecalibrateMask = 0xF0000000;
    }
    id = (*(u16*)0x800030E0 & 0x3FFF) << 8;
    lbl_8038F0C0[0] = id | 0x4D000000;
    lbl_8038F0C0[1] = id | 0x4D400000;
    lbl_8038F0C0[2] = id | 0x4D800000;
    lbl_8038F0C0[3] = id | 0x4DC00000;
    SIRefreshSamplingRate();
    OSRegisterShutdownFunction(&sPadShutdownInfo);
    return padBeginProbe(0xF0000000);
}
void SPEC0_MakeStatus(s32 chan, PADStatus *status, u32 data[2])
{
  (void) chan;
  status->button = 0;
  status->button |= (data[0] & 0x00080000) ? (PAD_BUTTON_A) : (0);
  status->button |= (data[0] & 0x00200000) ? (PAD_BUTTON_B) : (0);
  status->button |= (data[0] & 0x01000000) ? (PAD_BUTTON_X) : (0);
  status->button |= (data[0] & 0x00010000) ? (PAD_BUTTON_Y) : (0);
  status->button |= (data[0] & 0x00100000) ? (PAD_BUTTON_START) : (0);
  status->stickX = (s8) (data[1] >> 16);
  status->stickY = (s8) (data[1] >> 24);
  status->substickX = (s8) data[1];
  status->substickY = (s8) (data[1] >> 8);
  status->triggerLeft = (u8) (data[0] >> 8);
  status->triggerRight = (u8) data[0];
  status->analogA = 0;
  status->analogB = 0;
  if (0xAA <= status->triggerLeft)
  {
    status->button |= PAD_TRIGGER_L;
  }
  if (0xAA <= status->triggerRight)
  {
    status->button |= PAD_TRIGGER_R;
  }
  status->stickX -= 128;
  if (data)
  {
  }
  status->stickY -= 128;
  status->substickX -= 128;
  status->substickY -= 128;
}

void SPEC1_MakeStatus(s32 chan, PADStatus* status, u32 data[2]) {
    (void)chan;
    status->button = 0;
    status->button |= (data[0] & 0x00800000) ? PAD_BUTTON_A : 0;
    status->button |= (data[0] & 0x01000000) ? PAD_BUTTON_B : 0;
    status->button |= (data[0] & 0x00200000) ? PAD_BUTTON_X : 0;
    status->button |= (data[0] & 0x00100000) ? PAD_BUTTON_Y : 0;
    status->button |= (data[0] & 0x02000000) ? PAD_BUTTON_START : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerLeft = (u8)(data[0] >> 8);
    status->triggerRight = (u8)data[0];
    status->analogA = 0;
    status->analogB = 0;
    if (0xAA <= status->triggerLeft) {
        status->button |= PAD_TRIGGER_L;
    }
    if (0xAA <= status->triggerRight) {
        status->button |= PAD_TRIGGER_R;
    }
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

static inline s8 ClampS8(s8 var, s8 org) {
    if (0 < org) {
        s8 min = (s8)(-128 + org);
        if (var < min) {
            var = min;
        }
    } else if (org < 0) {
        s8 max = (s8)(127 + org);
        if (max < var) {
            var = max;
        }
    }
    return (s8)(var - org);
}

static inline u8 ClampU8(u8 var, u8 org) {
    if (var < org) {
        return 0;
    }
    return (u8)(var - org);
}

static inline s32 abs_diff_sqr(s32 a, s32 b) {
    s32 diff = a - b;
    if (diff < 0) {
        diff = -diff;
    }
    return diff * diff;
}

static inline s32 sqabs(s32 d) {
    s32 sign = d >> 31;
    return (sign ^ d) - sign;
}

#pragma optimization_level 4
#pragma opt_propagation on
/* Default sMakeStatusFn (used for PAD specs 2..5): decode the two raw SI poll words
 * into `status` following the analog mode selected in sPadConfig bits 8..10, subtract
 * the 0x80 stick center, apply the channel's origin calibration, and when the reading
 * differs enough from the previous one, poke the video layer (clearRetraceValidFlag) and cache
 * it in Prev. */
void PADMakeStatus(s32 chan, PADStatus* status, u32 data[2]) {
    status->button = (data[0] >> 16) & 0x3fff;
    status->stickX = data[0] >> 8;
    status->stickY = data[0];

    switch (sPadConfig & 0x700) {
    case 0x000: // mode 0/5/6/7: 8 bits per channel
    case 0x500:
    case 0x600:
    case 0x700:
        status->substickX = data[1] >> 24;
        status->substickY = data[1] >> 16;
        status->triggerLeft = (data[1] >> 8) & 0xf0;
        status->triggerRight = (data[1] >> 4) & 0xf0;
        status->analogA = data[1] & 0xf0;
        status->analogB = data[1] * 0x10;
        break;
    case 0x100: // mode 1: sub-stick 4-bit, triggers 8-bit
        status->substickX = (data[1] >> 24) & 0xf0;
        status->substickY = (data[1] >> 20) & 0xf0;
        status->triggerLeft = data[1] >> 16;
        status->triggerRight = data[1] >> 8;
        status->analogA = data[1] & 0xf0;
        status->analogB = data[1] * 0x10;
        break;
    case 0x200: // mode 2: 4 bits per channel
        status->substickX = (data[1] >> 24) & 0xf0;
        status->substickY = (data[1] >> 20) & 0xf0;
        status->triggerLeft = (data[1] >> 16) & 0xf0;
        status->triggerRight = (data[1] >> 12) & 0xf0;
        status->analogA = data[1] >> 8;
        status->analogB = data[1];
        break;
    case 0x300: // mode 3: sub-stick and triggers 8-bit, no A/B
        status->substickX = data[1] >> 24;
        status->substickY = data[1] >> 16;
        status->triggerLeft = data[1] >> 8;
        status->triggerRight = data[1];
        status->analogA = 0;
        status->analogB = 0;
        break;
    case 0x400: // mode 4: sub-stick and A/B 8-bit, no triggers
        status->substickX = data[1] >> 24;
        status->substickY = data[1] >> 16;
        status->triggerLeft = 0;
        status->triggerRight = 0;
        status->analogA = data[1] >> 8;
        status->analogB = data[1];
        break;
    }

    status->stickX -= 0x80;
    status->stickY -= 0x80;
    status->substickX -= 0x80;
    status->substickY -= 0x80;

    /* GC "zeroed stick" state: the controller reports its sticks as centered while
     * the C-stick is held down, so report the sticks as zero and remember it. */
    if ((Type[chan] & 0xffff0000u) == 0x09000000u &&
        ((status->button & 0x80) ^ 0x80) != 0) {
        sStickZeroedMask |= PAD_CHAN0_BIT >> chan;
        status->stickX = 0;
        status->stickY = 0;
        status->substickX = 0;
        status->substickY = 0;
        return;
    }

    sStickZeroedMask &= ~(PAD_CHAN0_BIT >> chan);

    {
        PADStatus* origin = &Origin[chan];
        u8 originTrig;
        u8 value;

        /* Calibrate the sticks against the channel's origin and shift the triggers
         * so that they read 0 at the origin. */
        status->stickX = ClampS8(status->stickX, origin->stickX);
        status->stickY = ClampS8(status->stickY, origin->stickY);
        status->substickX = ClampS8(status->substickX, origin->substickX);
        status->substickY = ClampS8(status->substickY, origin->substickY);

        originTrig = origin->triggerLeft;
        value = status->triggerLeft;
        if (value < originTrig) value = originTrig;
        status->triggerLeft = value - originTrig;

        originTrig = origin->triggerRight;
        value = status->triggerRight;
        if (value < originTrig) value = originTrig;
        status->triggerRight = value - originTrig;

        /* A stick squared moved by 9 or more counts, or any button change, counts as
         * a real change: tell the video layer and remember this reading. */
        if (sqabs((s32)status->stickX * status->stickX - (s32)Prev[chan].stickX * Prev[chan].stickX) >= 9 ||
            sqabs((s32)status->stickY * status->stickY - (s32)Prev[chan].stickY * Prev[chan].stickY) >= 9 ||
            sqabs((s32)status->substickX * status->substickX - (s32)Prev[chan].substickX * Prev[chan].substickX) >= 9 ||
            sqabs((s32)status->substickY * status->substickY - (s32)Prev[chan].substickY * Prev[chan].substickY) >= 9 ||
            sqabs(status->triggerLeft * status->triggerLeft - Prev[chan].triggerLeft * Prev[chan].triggerLeft) >= 9 ||
            sqabs(status->triggerRight * status->triggerRight - Prev[chan].triggerRight * Prev[chan].triggerRight) >= 9 ||
            status->button != Prev[chan].button) {
            clearRetraceValidFlag();
        }
        memcpy(&Prev[chan], status, sizeof(PADStatus));
    }
}
#pragma optimization_level 3
#pragma opt_propagation off
static BOOL PADSync(void) {
    return sProbeQueueMask == 0 && sProbeChan == 32;
}

/* PAD shutdown/reset handler: finalize on shutdown or report sync/reset readiness. */
/* PAD shutdown/reset handler (priority 127): drop the sampling polling callback; when not finalizing, re-probe controllers once PADSync and the SI driver are idle and report readiness. */ BOOL padShutdown(BOOL final, u32 event) {
    BOOL ready;

    if (sPadCallback) {
        sPadCallback = FALSE;
        SIUnregisterPollingHandler(SamplingHandler);
    }
    if (!final) {
        ready = FALSE;
        if (PADSync() && !siTransferBusy()) {
            ready = TRUE;
        }
        if (!sReprobeStarted && ready) {
            sReprobeStarted = padStartProbe(0xF0000000);
            return FALSE;
        }
        return ready;
    }
    sReprobeStarted = FALSE;
    return TRUE;
}

void SamplingHandler(s16 intr, OSContext* context) {
    /* Run the registered PAD sampling callback on a temporary OS context
       during an SI polling interrupt, then restore the interrupted context. */
    unsigned char tempContext[0x2D0];
    (void)intr;
    if (sPadCallback != 0) {
        OSClearContext((OSContext*)tempContext);
        OSSetCurrentContext((OSContext*)tempContext);
        ((void (*)(void))sPadCallback)();
        OSClearContext((OSContext*)tempContext);
        OSSetCurrentContext(context);
    }
}

/* Enables or disables PAD origin recalibration. Returns TRUE if recalibration was previously disabled. */
BOOL __PADDisableRecalibration(BOOL disable) {
    BOOL interrupts = OSDisableInterrupts();
    BOOL wasDisabled = (OS_PAD_FLAGS & 0x40) ? TRUE : FALSE;
    OS_PAD_FLAGS &= ~0x40;
    if (disable) {
        OS_PAD_FLAGS |= 0x40;
    }
    OSRestoreInterrupts(interrupts);
    return wasDisabled;
}

#pragma dont_inline on
extern SIMain Si_80311630;
/* TRUE while the SI driver has a transfer in flight: the SI context (SIBios.c's
 * Si) holds the active channel in .chan, or SI_CHAN_NONE when idle. The PAD
 * shutdown handler waits for this to be FALSE before re-polling. */
/* TRUE while the SI driver has a transfer in flight (SIMain.chan != SI_CHAN_NONE); the PAD shutdown handler waits for this to clear. */ BOOL siTransferBusy(void) {
    return Si_80311630.chan != SI_CHAN_NONE;
}
#pragma dont_inline off
