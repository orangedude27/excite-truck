// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char gTimerPaused;
extern char gTimerActive;
extern int gTimerBaseMs;
extern int gTimerSampleMs;
extern float lbl_805636D0;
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
#define msPerSecond lbl_805636D0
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
void fn_80236600(void) {
#define timerPausedFlag gTimerPaused
    timerPausedFlag = 1;
#undef timerPausedFlag
}

/* Unpause/update the timer accumulator: when the paused flag is set, fold elapsed time since pause into the base and clamp it above 1, then refresh timing state. */
void fn_8023660C(void) {
#define timerActiveFlag gTimerActive
#define timerPausedFlag gTimerPaused
#define timeBase gTimerBaseMs
#define pauseTime gTimerSampleMs
#define GetCurrentTimeMs KERNEL_GetTimeMs
#define UpdateTimerState updateTimerState
    int adjustedTime;

    timerActiveFlag = 0;
    if (timerPausedFlag != 0) {
        adjustedTime = 1;
        adjustedTime = GetCurrentTimeMs() - pauseTime;
        adjustedTime += timeBase;
        adjustedTime -= 0x10;
        if (adjustedTime > 1) timeBase = adjustedTime; else timeBase = 1;
        timerPausedFlag = 0;
    }
    UpdateTimerState();
#undef timerActiveFlag
#undef timerPausedFlag
#undef timeBase
#undef pauseTime
#undef GetCurrentTimeMs
#undef UpdateTimerState
}

int HomeMenu_isActive(void);
void CheckGTimeFloatPrecision(void);
extern int gTimerBaseMs, gTimerLastUpdateMs, gTimerSampleMs;
/* Updates timer state while unpaused: clamps overflow, samples current time,
 * advances the base by elapsed time when timing is active, and stores the sample. */
void updateTimerState(void) {
    int currentTime;

    if (gTimerPaused == 0) {
        CheckGTimeFloatPrecision();
        currentTime = KERNEL_GetTimeMs();
        if (HomeMenu_isActive() != 0) {
            gTimerBaseMs += currentTime - gTimerSampleMs;
        }
        gTimerLastUpdateMs = currentTime;
        gTimerSampleMs = currentTime;
    }
}

