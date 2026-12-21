// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef unsigned int size_t;

// The one progress/loading message the game shows (its own name string is
// "ProgressUpdate", sProgressUpdateText). ResetProgressMessageBlock/resetProgressStateBlock clear it,
// PostProgressMessage starts one, updateProgressMessage advances it and dropProgressMessage drops it.
typedef struct {
    unsigned char active;     // +0x00: a message is set
    char message[0x80];       // +0x01: text, strncpy'd 0x7f chars with the last byte forced to NUL
    float progress;           // +0x84: accumulated progress (updateProgressMessage adds to it)
    float target;             // +0x88: value the message was started with
    unsigned int startTime;   // +0x8C: ms (KERNEL_GetTimeMs) when the message was started
    unsigned int elapsed;     // +0x90: ms between the last update and startTime
} ProgressMessage;
extern char sProgressMessage[];   // the ProgressMessage record
extern char sProgressUpdateText[];
extern float sProgressHundred;
extern float sProgressZero;
extern char sProgressMessageDirty;
extern char *strncpy(char *, const char *, size_t);
extern void *memset(void *, int, size_t);
extern int KERNEL_GetTimeMs(void);
      void updateProgressMessage(const char *, float);
extern float lbl_80560348;
extern int screenWidthPx;
extern int screenHeightPx;
extern void DrawList_beginOrthoDefault(void);
extern void DrawList_endOrtho(void);
extern void drawSolidScreenQuad(int, int, int, int, int);
extern void releaseArtSet(void *);
extern void fn_80128668(void *);
#pragma scheduling invalid_target
/* Destructor-like cleanup: release the owned resource at offset 0x50, clear it, and optionally free the object when arg1 > 0. */
/* Destroying-destructor for an art set holder: release and clear its art set ref at +0x50, and optionally delete the object */ void *deleteArtSetHolder(void *self, int deleteFlag) {
    if (self != 0) {
        void *resource = *(void **)((char *)self + 0x50);
        if (resource != 0) {
            releaseArtSet(resource);
        }
        *(void **)((char *)self + 0x50) = 0;
        if (deleteFlag > 0) fn_80128668(self);
    }
    return self;
}
#pragma push
#pragma processor 750
/* Draw a screen-filling fade quad: set the fade blend, clamp 255*opacity into an alpha byte and cover the screen with it, then restore the normal draw mode. */ void drawScreenFade(float opacity) {
    int color;
    DrawList_beginOrthoDefault();
    color = ((int)(lbl_80560348 * opacity) > 0) ? (int)(lbl_80560348 * opacity) : 0;
    color = (color >= 0xff ? 0xff : color);
    drawSolidScreenQuad(-0x14, -0x14, screenWidthPx + 0x14, screenHeightPx + 0x14, color << 24);
    DrawList_endOrtho();
}
#pragma pop

#pragma push
#pragma scheduling on
/* Reset the progress/update state block (sProgressMessage) to defaults and mark it active. */
/* Reset the progress/update message block (sProgressMessage) to defaults: clear its bytes, zero the two progress floats, and mark it dirty. */ void ResetProgressMessageBlock(void) {
    register char *progressState = sProgressMessage;
    register int zero = 0;
    progressState[0] = zero;
    memset(progressState + 1, zero, 0x80);
    *(int *)(progressState + 0x8c) = zero;
    *(float *)(progressState + 0x88) = sProgressZero;
    *(float *)(progressState + 0x84) = sProgressZero;
    sProgressMessageDirty = 1;
}

extern char sProgressMessagePending;
#pragma push
#pragma processor 750
/* Start a progress message: copy its text into the ProgressMessage record, reset its
 * accumulated progress, stamp the start time and mark it pending (sProgressMessagePending = 1). */
/* Start a progress message: copy the text into the global ProgressMessage record, reset its accumulated progress, stamp the start time and mark it active and pending. */ void PostProgressMessage(const char *text, float target) {
    register char *message = sProgressMessage;
    register int active = 1;
    register int zeroByte = 0;
    sProgressMessagePending = active;
    strncpy(message + 1, text, 0x7f);
    message[0x80] = zeroByte;
    ((ProgressMessage *)message)->target = target;
    ((ProgressMessage *)message)->progress = sProgressZero;
    ((ProgressMessage *)message)->startTime = KERNEL_GetTimeMs();
    message[0] = active;
}
#pragma pop

#pragma push
#pragma processor 750
/* Update the progress message text, accumulate its progress, and record time since it started. */
void updateProgressMessage(const char *text, float delta) {
    register char *p = sProgressMessage;
    float accumulated = *(float *)(p + 0x84) + delta;
    strncpy(p + 1, text, 0x7f);
    *(float *)(p + 0x84) = accumulated;
    p[0x80] = 0;
    *(int *)(p + 0x90) = KERNEL_GetTimeMs() - *(int *)(p + 0x8c);
}
#pragma pop

/* Advance the progress message: set its text to "ProgressUpdate" (sProgressUpdateText)
   and add 100.0f (sProgressHundred) to its accumulated progress. */
/* Advance the progress message: set its text to "ProgressUpdate" and add 100.0 to its accumulated progress. */ void advanceProgressMessage(void) {
    ((void(*)(const char *, float))updateProgressMessage)(sProgressUpdateText, sProgressHundred);
}

/* Clear the active progress message and replace its text. */
/* Copy a new message into the ProgressMessage text buffer at offset 1, NUL-terminate it, and clear the flag byte at offset 0. */ void dropProgressMessage(const char *message) {
    register char *dst = sProgressMessage + 1;
    strncpy(dst, message, 0x7f);
    sProgressMessage[0x80] = 0;
    sProgressMessage[0] = 0;
}

extern void drawScreenFade(float);
/* Tail-call thunk: forwards the per-frame fade fraction (arriving in f1) straight to
 * the fade renderer (drawScreenFade), which clamps 255*opacity into an alpha and draws a
 * screen-filling quad. The void-function cast avoids argument setup so the call emits
 * a bare tail branch instead of a call/return pair. */
/* Tail-call thunk: forwards the per-frame fade fraction (in f1) straight to drawScreenFade, which clamps 255*opacity into an alpha and draws a screen-filling fade quad. */ void callDrawScreenFade(void) {
    ((void(*)(void))drawScreenFade)();
}

#pragma push
#pragma scheduling on
void resetProgressStateBlock(void) {
    /* Reset the progress message block (sProgressMessage) to defaults and mark it inactive (not dirty). */
    register char *progressState = sProgressMessage;
    register int zero = 0;
    progressState[0] = zero;
    memset(progressState + 1, zero, 0x80);
    *(int *)(progressState + 0x8c) = zero;
    *(float *)(progressState + 0x88) = sProgressZero;
    *(float *)(progressState + 0x84) = sProgressZero;
    sProgressMessageDirty = zero;
}
#pragma pop
