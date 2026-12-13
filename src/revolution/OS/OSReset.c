#include <revolution/DVD.h>
#include <revolution/OS.h>
#include <revolution/PAD.h>
#include <revolution/SC.h>
#include <revolution/VI.h>

#include <string.h>

static OSShutdownFunctionQueue ShutdownFunctionQueue;
static void KillThreads(void);

/* Insert a shutdown callback into the priority-ordered shutdown function queue. */
void OSRegisterShutdownFunction(OSShutdownFunctionInfo* info) {
    OSShutdownFunctionInfo* it;
    OSShutdownFunctionInfo* prev;
    OSShutdownFunctionInfo* tail;

    for (it = ShutdownFunctionQueue.head; it != NULL && it->prio <= info->prio;
         it = it->next) {
        ;
    }

    if (it == NULL) {

        tail = ShutdownFunctionQueue.tail;
        if (tail == NULL) {
            ShutdownFunctionQueue.head = info;
        } else {
            ShutdownFunctionQueue.tail->next = info;
        }

        info->prev = tail;
        info->next = NULL;

        it = ShutdownFunctionQueue.head;
        ShutdownFunctionQueue.tail = info;
    } else {
        info->next = it;

        prev = it->prev;
        it->prev = info;
        info->prev = prev;

        if (prev == NULL) {
            ShutdownFunctionQueue.head = info;
        } else {
            prev->next = info;
        }
    }
}

/* Run the registered shutdown callbacks in priority order, passing them the final
   flag and shutdown event, then sync SRAM; returns TRUE if none failed. */
BOOL __OSCallShutdownFunctions(u32 final, u32 event) {
    OSShutdownFunctionInfo* iter;
    BOOL failure;
    u32 prio;

    prio = 0;
    failure = FALSE;

    for (iter = ShutdownFunctionQueue.head; iter != NULL; iter = iter->next) {
        if (failure && prio != iter->prio) {
            break;
        }

        failure |= !iter->func(final, event);
        prio = iter->prio;
    }

    failure |= !__OSSyncSram();

    return !failure;
}

void __OSShutdownDevices(u32 event) {
    BOOL padIntr;
    BOOL osIntr;
    BOOL keepEnable;

    /* Shut down OS devices/subsystems for a reset or power event, optionally preserving PAD recalibration state. */
    switch (event) {
    case 0:
    case 4:
    case 5:
    case 6:
        keepEnable = FALSE;
        break;
    case 1:
    case 2:
    case 3:
    default:
        keepEnable = TRUE;
        break;
    }

    __OSStopAudioSystem();

    if (!keepEnable) {
        padIntr = __PADDisableRecalibration(TRUE);
    }

    while (!__OSCallShutdownFunctions(0, event)) {
        ;
    }

    while (!__OSSyncSram()) {
        ;
    }

    osIntr = OSDisableInterrupts();
    __OSCallShutdownFunctions(1, event);
    LCDisable();

    if (!keepEnable) {
        __PADDisableRecalibration(padIntr);
    }

    KillThreads();
}

static void KillThreads(void) {
    OSThread* iter;
    OSThread* next;

    for (iter = OS_THREAD_QUEUE.head; iter != NULL; iter = next) {
        next = iter->nextActive;

        switch (iter->state) {
        case OS_THREAD_STATE_SLEEPING:
        case OS_THREAD_STATE_READY:
            OSCancelThread(iter);
            break;
        }
    }
}

void OSShutdownSystem(void) {
    /* Shut down the system: finalize idle/SC state, persist disc and boot flags, then
     * either return to the Wii Menu for WC24 idle mode or power off to standby. */
    SCIdleModeInfo idleMode;
    OSStateFlags stateFlags;
    u32 rtcFlags;
    OSIOSRev iosRev;

    memset(&idleMode, 0, 2);
    SCInit();
    while (SCCheckStatus() == 1) {
        ;
    }
    SCGetIdleMode(&idleMode);

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    __DVDPrepareReset();
    __OSReadStateFlags(&stateFlags);

    if (__DVDGetCoverStatus() != 2) {
        stateFlags.discState = 3;
    } else {
        __OSGetRTCFlags(&rtcFlags);
        if (rtcFlags != 0) {
            stateFlags.discState = 2;
        } else {
            stateFlags.discState = 1;
        }
    }

    if (idleMode.wc24 == 1) {
        stateFlags.bootType = 5;
    } else {
        stateFlags.bootType = 1;
    }

    __OSClearRTCFlags();
    __OSWriteStateFlags(&stateFlags);
    __OSGetIOSRev(&iosRev);

    if (idleMode.wc24 == 1) {
        OSDisableScheduler();
        __OSShutdownDevices(5);
        OSEnableScheduler();
        __OSLaunchMenu();
    } else {
        OSDisableScheduler();
        __OSShutdownDevices(2);
        __OSShutdownToSBY();
    }
}

extern u8 OSGetAppType(void);
extern void __ESRelaunchTitle(void); /* relaunch the current title through ES */
extern void bootDolFromOffset(u32, u32); /* boot a DOL image: (restartCode, dolOffset) */
extern u32 lbl_8055DA78[2]; /* DOL offset booted on the restart path (zero in this build) */

/* Restart the console with resetCode: stop recording, then relaunch the title,
   boot a DOL, or plain-reset depending on the running app's type. */
void OSRestartSystem(u32 resetCode) {
    u8 flag;

    flag = OSGetAppType();
    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();

    if (flag == 0x81) {
        OSDisableScheduler();
        __OSShutdownDevices(4);
        OSEnableScheduler();
        __ESRelaunchTitle();
    } else if (flag == 0x80) {
        OSDisableScheduler();
        __OSShutdownDevices(4);
        OSEnableScheduler();
        bootDolFromOffset(resetCode, lbl_8055DA78[0]);
    }

    OSDisableScheduler();
    __OSShutdownDevices(1);
    __OSHotReset();
}

void OSReturnToMenu(void) {
    /* Stop play/state recording, persist disc/RTC state into OSStateFlags,
       shut down devices for a menu return (event 5), then launch the system
       menu. Panics if __OSLaunchMenu returns. */
    OSStateFlags stateFlags;
    u32 rtcFlags;

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    __DVDPrepareReset();

    __OSReadStateFlags(&stateFlags);
    if (__DVDGetCoverStatus() != 2) {
        stateFlags.discState = 3;
    } else {
        __OSGetRTCFlags(&rtcFlags);
        if (rtcFlags != 0) {
            stateFlags.discState = 2;
        } else {
            stateFlags.discState = 1;
        }
    }
    stateFlags.bootType = 3;
    __OSClearRTCFlags();
    __OSWriteStateFlags(&stateFlags);

    OSDisableScheduler();
    __OSShutdownDevices(5);
    OSEnableScheduler();

    __OSLaunchMenu();
    OSPanic("OSReset.c", 0x30f, "OSReturnToMenu(): Falied to boot system menu.\n");
}
/* Returns why the console last reset.  A reboot with exec params records the
 * device/reset code in __OSRebootParams (flagged with bit 31); otherwise the
 * code is read from the PI reset register, shifted down into place. */
u32 OSGetResetCode(void) {
    if (__OSRebootParams.WORD_0x0 != 0) {
        return __OSRebootParams.WORD_0x4 | 0x80000000;
    }

    return PI_HW_REGS[PI_RESET] >> 3;
}

/* Obsolete SDK entry point: the reset API no longer works, so any call simply
 * panics with a diagnostic instead of resetting the system. The arguments
 * (reset type, reset code and force-to-menu flag) are ignored. */
void OSResetSystem(u32 reset, u32 resetCode, u32 forceMenu) {
    // clang-format off
#line 935
    OSPanic("OSReset.c", 0x3a7, "OSResetSystem() is obsoleted. It doesn't work any longer.\n");
    // clang-format on
}
