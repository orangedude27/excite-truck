#include "revolution/OS/OSStateTM.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void AIRegisterDMACallback_800591F0(s32);
void updateDvdDriveState(void);
void onPowerButtonPressed(void);
extern s32 gDvdDriveState;
extern u8 sDvdResetPending;
extern s32 sLastReportedDvdState;
extern char sDvdErrorFormat[];
extern void *jumptable_8034C848[];
extern s32 DVDGetDriveStatus(void);
extern BOOL OSGetResetButtonState(void);
extern void OSReport(const char *, ...);
extern void *GXGetCurrentGXThread(void);
extern void reinitGXVertexState(void);
extern int __cntlzw(unsigned int);
extern char powerButtonMessage[];
extern char powerButtonPressedFlag;
#pragma scheduling invalid_target
/* Power-button callback: logs POWER BUTTON! and sets powerButtonPressedFlag, which drives the shutdown sequence. */ void onPowerButtonPressed(void) {
    /* Power-button callback: log the press and set the flag that drives the shutdown sequence. */
    OSReport(powerButtonMessage);
    powerButtonPressedFlag = 1;
}
#pragma scheduling on

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Advance the DVD drive state machine from DVDGetDriveStatus (fatal/paused/ready map to gDvdDriveState 0/2/3-6), latch the reset button in unexpected states, report state changes with "DVDError: %d", and re-init GX vertex state when the GX thread is current. */ void updateDvdDriveState(void)
{
  s32 count = ((u32) __cntlzw((u32) (gDvdDriveState - 1))) >> 5;
  s32 driveStatus = DVDGetDriveStatus();
  switch (driveStatus)
  {
    case -1:
 do { gDvdDriveState = 0; break; do { case 0: gDvdDriveState = 2; break; case 1: gDvdDriveState = 4; break; case 2: gDvdDriveState = 5; break; case 3: gDvdDriveState = 3; break; case 4: gDvdDriveState = 6; } while (0); } while (0);

    case 5:

    case 6:

    case 7:

    case 8:

    case 9:

    case 10:

    case 11:

    default:
      if (OSGetResetButtonState())
    {
      sDvdResetPending = 1;
    }
    else
      if (sDvdResetPending)
    {
      sDvdResetPending = 0;
      gDvdDriveState = 1;
    }
      break;

  }

  if ((count != 0) && (gDvdDriveState != 2))
  {
    gDvdDriveState = 1;
  }
  if (gDvdDriveState != sLastReportedDvdState)
  {
    sLastReportedDvdState = gDvdDriveState;
    OSReport(sDvdErrorFormat, sLastReportedDvdState);
  }
  if (GXGetCurrentGXThread())
  {
    reinitGXVertexState();
  }
}

extern void KERNEL_Reset(int);
extern void Abend_Log(const char *, ...);
extern void initPadStates(void);
extern void voiceMixerUpdate(void);
extern void rjoyPollControllers(void);
extern int OSDisableInterrupts(void);
extern int OSEnableInterrupts(void);
extern int GX_IsXFBSet(void);
extern void InitMenuVideoMode(int);
extern void gxResetFrameCopyState(int);
extern void showDriveStatusMessage(void *);
extern void shutdownDrawAndTextureState(void);
#pragma opt_propagation off
/* Monitors DVD drive and power-button state: handles reset requests, shows drive warnings, tears down graphics on framebuffer loss, and performs final cleanup once the drive is idle. */ void monitorDvdDriveAndPower(void) {
    extern unsigned char sSpuRefillBusy;
    extern unsigned char sDvdDeferredReset;
    extern unsigned char sGxFrameActive;
    extern unsigned char sFramebufferLossFlag;
    extern s32 sReadyPassCount;
    extern char sNoErrorMsg[];

    register char *msgBase;
    register void **stateMessages;
    register u8 flagOn;
    register s32 noFramebuffer;
    register s32 driveState;

    /* DVD-drive / power-button monitor: while the drive state is nonzero, react
       to the power button and reset requests by logging status messages and
       calling the kernel reset (KERNEL_Reset) or the state's message screen, then
       finalize once the drive returns to idle. */
    msgBase = sNoErrorMsg;
    if (sSpuRefillBusy != 0)
        return;

    if (sDvdDeferredReset != 0) {
        KERNEL_Reset(0);
        sDvdDeferredReset = 0;
    }
    if ((u8)powerButtonPressedFlag != 0)
        KERNEL_Reset(2);
    if (*(volatile s32 *)&gDvdDriveState != 1)
        sReadyPassCount = 0;

    stateMessages = (void **)(msgBase + 0x18C);
    flagOn = 1;
    for (;;) {
        driveState = *(volatile s32 *)&gDvdDriveState;
        if (driveState == 0)
            break;
        if ((u8)powerButtonPressedFlag != 0)
            KERNEL_Reset(2);
        if (driveState == 1) {
            register subsystemClear = (u32)__cntlzw((u32)sGxFrameActive) >> 5;
            sReadyPassCount++;
            if ((unsigned)subsystemClear != 0) {
                Abend_Log(msgBase + 0x1FC);
                KERNEL_Reset(0);
            } else {
                Abend_Log(msgBase + 0x210);
                sDvdDeferredReset = 1;
            }
            break;
        }

        initPadStates();
        voiceMixerUpdate();
        rjoyPollControllers();
        OSDisableInterrupts();
        noFramebuffer = GX_IsXFBSet() == 0;
        OSEnableInterrupts();
        if (noFramebuffer != 0 && sFramebufferLossFlag == 0) {
            sFramebufferLossFlag = flagOn;
            Abend_Log(msgBase + 0x224);
            InitMenuVideoMode(2);
        }
        gxResetFrameCopyState(0);
        showDriveStatusMessage(stateMessages[driveState]);
        OSEnableInterrupts();
    }

    OSDisableInterrupts();
    if (sFramebufferLossFlag != 0 && gDvdDriveState == 0) {
        Abend_Log(msgBase + 0x240);
        sFramebufferLossFlag = 0;
        shutdownDrawAndTextureState();
    }
    OSEnableInterrupts();
}
#pragma opt_propagation reset

#pragma scheduling on
#pragma pop
/* TRUE when the DVD drive state (gDvdDriveState) is non-zero, i.e. the drive is not idle. */ BOOL isDvdDriveActive(void) {
    /* Return TRUE when the DVD drive state is non-zero (a disc is present / the drive is not idle). */
    return gDvdDriveState != 0;
}

/* Return TRUE when the DVD-drive state variable (gDvdDriveState) is 1 (ready). */
/* Return TRUE when the DVD-drive state is 1 (ready, not idle or in error). */ BOOL isDvdDriveReady(void) {
    return (gDvdDriveState - 1) == 0;
}

/* Registers the AI DMA callback (the DVD state poller) and the power/reset callback. */
/* Registers the AI DMA callback (the DVD state poller) and the power/reset callback. */ void registerAIDmaAndPowerCallbacks(void) {
    AIRegisterDMACallback_800591F0((s32)updateDvdDriveState);
    OSSetPowerCallback((OSStateCallback)onPowerButtonPressed);
}

/* Unregister the AI DMA callback by clearing the global AI DMA callback slot to NULL. */ void unregisterAIDmaCallback(void) {
    /* Unregister the AI DMA callback (the DVD state poller updateDvdDriveState) by clearing it to NULL. */
    AIRegisterDMACallback_800591F0(0);
}
