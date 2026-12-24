#include <revolution/IPC.h>
#include <revolution/OS.h>
#include <revolution/VI.h>

typedef enum {
    STM_IOCTL_REG_STM_EVENT = 0x1000,
    STM_IOCTL_HOT_RESET = 0x2001,
    STM_IOCTL_SHUTDOWN_TO_SBY = 0x2003,
    STM_IOCTL_UNREG_STM_EVENT = 0x3002,
    STM_IOCTL_SET_VI_DIM = 0x5001,
    STM_IOCTL_SET_IDLE_LED_MODE = 0x6002,
} OSStateTMIoctl;

/* State-event codes carried in the eventhook output buffer. */
#define STM_EVENT_RESET 0x20000
#define STM_EVENT_POWER 0x800

/* Error the STM helpers return when the STM devices were never opened. */
#define STM_ERR_NOT_READY (-6)

static u8 StmEhInBuf[32] ALIGN(32);
static u8 StmEhOutBuf[32] ALIGN(32);

static u8 StmImInBuf[32] ALIGN(32);
static u8 StmImOutBuf[32] ALIGN(32);

static u8 StmVdInBuf[32] ALIGN(32);
static u8 StmVdOutBuf[32] ALIGN(32);

static OSStateCallback ResetCallback;
static OSStateCallback PowerCallback;

static BOOL StmVdInUse;

static BOOL StmEhRegistered;

static s32 StmEhDesc;  /* "/dev/stm/eventhook" handle */

static s32 StmImDesc;  /* "/dev/stm/immediate" handle */

static BOOL StmReady;
static BOOL ResetDown;

static s32 AccessVIDimRegs(void);
static s32 __OSVIDimReplyHandler(s32 result, void* arg);
static void __OSRegisterStateEvent(void);
static void __OSDefaultResetCallback(void);
static void __OSDefaultPowerCallback(void);
static s32 __OSStateEventHandler(s32 result, void* arg);
static void LockUp(void);

/* Set the reset-state callback, registering the STM event handler if needed, and return the previous callback. */
OSStateCallback OSSetResetCallback(OSStateCallback callback) {
    BOOL enabled;
    OSStateCallback old;

    enabled = OSDisableInterrupts();

    old = ResetCallback;
    ResetCallback = callback;

    if (!StmEhRegistered) {
        __OSRegisterStateEvent();
    }

    OSRestoreInterrupts(enabled);
    return old;
}

OSStateCallback OSSetPowerCallback(OSStateCallback callback) {
    /* Set the power-off state callback, registering the STM event handler if needed, and return the previous callback. */
    BOOL enabled;
    OSStateCallback old;

    enabled = OSDisableInterrupts();

    old = PowerCallback;
    PowerCallback = callback;

    if (!StmEhRegistered) {
        __OSRegisterStateEvent();
    }

    OSRestoreInterrupts(enabled);
    return old;
}

    /* Reads and clears the latched reset button state, registering the STM event
     * handler if it has not been registered yet. */
BOOL OSGetResetButtonState(void) {
    BOOL enabled;
    BOOL state;

    enabled = OSDisableInterrupts();

    state = ResetDown;
    ResetDown = FALSE;

    OSRestoreInterrupts(enabled);

    if (!StmEhRegistered) {
        __OSRegisterStateEvent();
    }

    return state;
}

/* Initialize the STM (state transition manager): set default callbacks and open
   the immediate/eventhook devices so state events can be registered. */
BOOL __OSInitSTM(void) {
    BOOL success;

    PowerCallback = __OSDefaultPowerCallback;
    ResetCallback = __OSDefaultResetCallback;
    ResetDown = FALSE;

    if (StmReady) {
        return TRUE;
    }

    StmVdInUse = FALSE;
    StmImDesc = IOS_Open("/dev/stm/immediate", IPC_OPEN_NONE);
    if (StmImDesc < 0) {
        StmReady = FALSE;
        success = FALSE;
        goto exit;
    }

    StmEhDesc = IOS_Open("/dev/stm/eventhook", IPC_OPEN_NONE);
    if (StmEhDesc < 0) {
        StmReady = FALSE;
        success = FALSE;
        goto exit;
    }

    __OSRegisterStateEvent();
    StmReady = TRUE;
    success = TRUE;

exit:
    return success;
}

/* Puts the console into standby (SBY): blanks the display, asks the STM
 * firmware to shut down and then halts the CPU here while the firmware powers
 * the system off. Never returns. */
void __OSShutdownToSBY(void) {
#define in_args ((u32*)StmImInBuf)

    VI_HW_REGS[VI_DCR] = 0;  /* display off */

    // clang-format off
#line 276
    OS_ASSERT(StmReady, "Error: The firmware doesn't support shutdown feature.\n");
    // clang-format on

    in_args[0] = 0;  /* ioctl argument word: nothing to ask for */
    IOS_Ioctl(StmImDesc, STM_IOCTL_SHUTDOWN_TO_SBY, StmImInBuf,
              sizeof(StmImInBuf), StmImOutBuf, sizeof(StmImOutBuf));
    LockUp();

#undef in_args
}

/* Reboot the system via STM: blank the display, issue the hot-reset ioctl, and halt. */
void __OSHotReset(void) {
    VI_HW_REGS[VI_DCR] = 0;

    // clang-format off
#line 340
    OS_ASSERT(StmReady, "Error: The firmware doesn't support reboot feature.\n");
    // clang-format on

    IOS_Ioctl(StmImDesc, STM_IOCTL_HOT_RESET, StmImInBuf, sizeof(StmImInBuf),
              StmImOutBuf, sizeof(StmImOutBuf));
    LockUp();
}

/* Raw reset-button latch straight from the PI interrupt status (does not clear it). */
BOOL __OSGetResetButtonStateRaw(void) {
    return (!(PI_HW_REGS[PI_INTSR] & PI_INTSR_RSWST)) ? TRUE : FALSE;
}

/* Sets the VI force-dimming state via the STM device; returns 0 if busy, -10 if STM not ready. */
s32 __OSSetVIForceDimming(u32 enabled, u32 yShift, u32 xShift) {
#define in_args ((u32*)StmVdInBuf)

    BOOL interrupts;

    if (!StmReady) {
        return -10;
    }

    interrupts = OSDisableInterrupts();

    if (StmVdInUse) {
        OSRestoreInterrupts(interrupts);
        return 0;
    }

    StmVdInUse = TRUE;
    OSRestoreInterrupts(interrupts);

    /* Screen brightness */
    in_args[0] = yShift << 3 | xShift | enabled << 7;

    in_args[1] = 0;
    in_args[2] = 0;
    in_args[3] = 0;
    in_args[4] = 0;

    in_args[5] = 0xFFFFFFFF;
    in_args[6] = 0xFFFF0000;

    in_args[7] = 0;

    return AccessVIDimRegs();

#undef in_args
}

s32 __OSSetIdleLEDMode(u32 mode) {
#define in_args ((u32*)StmImInBuf)

    if (!StmReady) {
        return STM_ERR_NOT_READY;
    }

    in_args[0] = mode;

    return IOS_Ioctl(StmImDesc, STM_IOCTL_SET_IDLE_LED_MODE, StmImInBuf,
                     sizeof(StmImInBuf), StmImOutBuf, sizeof(StmImOutBuf));

#undef in_args
}

/* Un-register the STM state-event hook: asks the STM firmware, over the
   immediate device, to stop sending reset/power state events. Returns
   IPC_RESULT_OK when no hook was registered, STM_ERR_NOT_READY when the STM
   devices are not open, and otherwise the ioctl result; the registered flag is
   cleared only once the firmware accepted the request. */
s32 __OSUnRegisterStateEvent(void) {
    IPCResult result;

    if (!StmEhRegistered) {
        return IPC_RESULT_OK;
    }

    if (!StmReady) {
        return STM_ERR_NOT_READY;
    }

    result = IOS_Ioctl(StmImDesc, STM_IOCTL_UNREG_STM_EVENT, StmImInBuf,
                       sizeof(StmImInBuf), StmImOutBuf, sizeof(StmImOutBuf));
    if (result == IPC_RESULT_OK) {
        StmEhRegistered = FALSE;
    }

    return result;
}

static s32 AccessVIDimRegs(void) {
    IPCResult result = IOS_IoctlAsync(
        StmImDesc, STM_IOCTL_SET_VI_DIM, StmVdInBuf, sizeof(StmVdInBuf),
        StmVdOutBuf, sizeof(StmVdOutBuf), __OSVIDimReplyHandler, NULL);
    return result != IPC_RESULT_OK ? result : 1;
}

/* Async IPC reply for the screen-dim ioctl: release the in-use flag so another VI-dim request can be issued. */
static s32 __OSVIDimReplyHandler(s32 result, void* arg) {
#pragma unused(result)
#pragma unused(arg)

    StmVdInUse = FALSE;
    return IPC_RESULT_OK;
}

static void __OSRegisterStateEvent(void) {
    BOOL enabled = OSDisableInterrupts();

    if (IOS_IoctlAsync(StmEhDesc, STM_IOCTL_REG_STM_EVENT, StmEhInBuf,
                       sizeof(StmEhInBuf), StmEhOutBuf, sizeof(StmEhOutBuf),
                       __OSStateEventHandler, NULL) == IPC_RESULT_OK) {
        StmEhRegistered = TRUE;
    } else {
        StmEhRegistered = FALSE;
    }

    OSRestoreInterrupts(enabled);
}

/* Default reset-button callback registered by __OSInitSTM: does nothing, so a
 * reset request is ignored unless the game installs its own callback. */
static void __OSDefaultResetCallback(void) {}

/* Default power-button callback registered by __OSInitSTM: does nothing, so a
 * power request is ignored unless the game installs its own callback. */
static void __OSDefaultPowerCallback(void) {}

/* Handles STM state events and dispatches reset/power callbacks. */
static s32 __OSStateEventHandler(s32 result, void* arg) {
#pragma unused(result)
#pragma unused(arg)

#define out_args ((u32*)StmEhOutBuf)

    BOOL enabled;
    OSStateCallback callback;

    // clang-format off
#line 748
    OS_ASSERT(result == IPC_RESULT_OK, "Error on STM state event handler\n");
    // clang-format on

    StmEhRegistered = FALSE;

    if (out_args[0] == STM_EVENT_RESET) {
        if (__OSGetResetButtonStateRaw()) {
            enabled = OSDisableInterrupts();

            callback = ResetCallback;
            ResetDown = TRUE;
            ResetCallback = __OSDefaultResetCallback;
            callback();

            OSRestoreInterrupts(enabled);
        }
        __OSRegisterStateEvent();
    }

    if (out_args[0] == STM_EVENT_POWER) {
        enabled = OSDisableInterrupts();

        callback = PowerCallback;
        PowerCallback = __OSDefaultPowerCallback;
        callback();

        OSRestoreInterrupts(enabled);
    }

    return IPC_RESULT_OK;

#undef out_args
}

static void LockUp(void) {
    OSDisableInterrupts();
    ICFlashInvalidate();

    while (TRUE) {
        ;
    }
}

/* BBA MetroTRK debugging stub referenced from __start/__set_debug_bba: no work to do. */
void InitMetroTRK_BBA(void) {
}
