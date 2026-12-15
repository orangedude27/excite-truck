// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char gTimerPaused;
extern char gTimerActive;
extern int gTimerBaseMs;
extern int gTimerSampleMs;
extern float kMillisecondsPerSecond;
extern double lbl_805636D8;
extern char lbl_803408D8[];
int KERNEL_GetTimeMs(void);
void updateTimerState(void);
void Abend_Log(const char *, ...);
void initTimer(void);
#pragma dont_inline on
#pragma scheduling invalid_target
/* Warn and auto-reset the game timer once its millisecond clock (current sample minus accumulated base) exceeds 1e7, before gTime's float representation loses precision. */ /* Warn and auto-reset the game timer once its millisecond clock (current sample minus accumulated base) exceeds 1e7, before gTime's float representation loses precision. */ void CheckGTimeFloatPrecision(void) {
    if (gTimerSampleMs - gTimerBaseMs > 0x989680) {
        Abend_Log(lbl_803408D8);
        initTimer();
    }
}
#pragma scheduling on

#pragma dont_inline off
float getActiveTimeSeconds(void) {
#define timeBase gTimerBaseMs
#define pauseTime gTimerSampleMs
#define msPerSecond kMillisecondsPerSecond
    /* Return the accumulated active time in seconds; the timer counts milliseconds. */
    return (float)(pauseTime - timeBase) / msPerSecond;
#undef timeBase
#undef pauseTime
#undef msPerSecond
}

/* Timer auto-reset: rebase the accumulated time base to the current millisecond
 * count and refresh timing state (called when float precision is running out). */
void initTimer(void) {
#define GetCurrentTimeMs KERNEL_GetTimeMs
#define timeBase gTimerBaseMs
#define UpdateTimerState updateTimerState
    timeBase = GetCurrentTimeMs();
    UpdateTimerState();
#undef GetCurrentTimeMs
#undef timeBase
#undef UpdateTimerState
}

/* Pause the timer: set the paused flag so elapsed time stops accumulating. */
void pauseTimer(void) {
#define timerPausedFlag gTimerPaused
    timerPausedFlag = 1;
#undef timerPausedFlag
}

/* Resume the game timer after pauseTimer: clear the active flag and, if the timer
 * was paused, rebase the accumulated time so the paused interval is not counted
 * (the 0x10 ms guard keeps the base positive, clamped to at least 1 ms), then
 * unpause and refresh the timer state. */
void resumeTimer(void) {
    int adjustedTime;

    gTimerActive = 0;
    if (gTimerPaused != 0) {
        adjustedTime = 1;
        adjustedTime = KERNEL_GetTimeMs() - gTimerSampleMs;
        adjustedTime += gTimerBaseMs;
        adjustedTime -= 0x10;
        if (adjustedTime > 1) gTimerBaseMs = adjustedTime; else gTimerBaseMs = 1;
        gTimerPaused = 0;
    }
    updateTimerState();
}

int HomeMenu_isActive(void);
void CheckGTimeFloatPrecision(void);
extern int gTimerBaseMs, gTimerLastUpdateMs, gTimerSampleMs;
/* Updates timer state while unpaused: clamps overflow, samples current time,
 * advances the base by elapsed time when timing is active, and stores the sample. */
/* While unpaused: guard float precision, advance the accumulated time base by the elapsed sample when the Home Menu is active, and refresh the timer's last-update and sample stamps. */ void updateTimerState(void) {
    int nowMs;

    if (gTimerPaused == 0) {
        CheckGTimeFloatPrecision();
        nowMs = KERNEL_GetTimeMs();
        if (HomeMenu_isActive() != 0) {
            gTimerBaseMs += nowMs - gTimerSampleMs;
        }
        gTimerLastUpdateMs = nowMs;
        gTimerSampleMs = nowMs;
    }
}

