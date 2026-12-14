extern int lbl_8055F5B0;
extern int lbl_8055F5C4;
void *fn_802678E4(int);
extern float lbl_805640A0, lbl_805640A4, lbl_805640A8, lbl_805640AC;
extern void fn_8026E22C(float *, void *, void *, float);
extern void boundedSprintf(char *, int, const char *, ...);
extern void gxSetTileGrid(int, int, int);
extern void requestScreenshot(char *, int);
extern void freeNewArrayBlock(int);
extern const char lbl_80347580[];
extern int operatorNewArray(int, const char *);
extern void *constructNewArray(void *, void *, int, int, int);
extern void fn_80278284(void);
extern char moviePlayingBack;
extern char lbl_8055F5BB;
extern char moviePlayPending;
extern char moviePlayFlag;
extern int gFrameCount;
extern int gCapturedKeyCount;
extern int playEndTick;
extern int playStartTick;
extern char cscriptRecording;
extern int Abend_Log(const char *, ...);
extern const char cscriptMsgBeginRecord[];
extern const char lbl_803475B4[];
extern const char strCantMakeMovieWhileRecording[];
extern char sPendingMovieName[];

// Script-movie keyframe capture: the captured key list (0x38-byte records) and its length.
#define gKeyframeList  lbl_8055F5B0
#define gKeyframeCount gCapturedKeyCount
#define Mem_Free       freeNewArrayBlock

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char cscriptRecording;
/* No-op element constructor: fn_8002F53C calls it once per element while
 * fn_80278168 builds the 0x48-byte record array at cameraBlendRecords+0x188; the
 * elements need no per-element initialization. */
void fn_8027820C(void) {}

/* No-op element constructor for the four 0x50-byte camera-blend records at
 * cameraBlendRecords+0: fn_8002F53C calls it once per element while fn_80278168
 * builds the camera-blend array; the records need no per-element setup. */
void fn_80278210(void) {}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Initialize the cscript movie-capture subsystem: allocate the 2-slot keyframe list and reset the recording/playback/tick-range globals. */ void initCscriptMovieCapture(void) {
    /* Initialize the cscript movie-capture subsystem: allocate the empty 2-slot
     * keyframe list and reset the recording, playback and tick-range globals. */
#define sPlayFlag     moviePlayFlag
#define sDemoActive   lbl_8055F5BB
#define sPlayingBack  moviePlayingBack
#define sPlayPending  moviePlayPending
#define sPlayEndTick  playEndTick
#define sLastPlayTick lbl_8055F5C4
#define sRecording    cscriptRecording
#define cscriptNodeTag lbl_80347580
    int zero = 0;
    int minus = -1;
    gKeyframeCount = zero;
    sPlayFlag = zero;
    sDemoActive = zero;
    sPlayingBack = zero;
    sPlayPending = zero;
    sPlayEndTick = minus;
    sLastPlayTick = minus;
    sRecording = zero;
    gKeyframeList = (int)constructNewArray(
        (void *)(((int (*)(int, const char *))operatorNewArray)(0x80, cscriptNodeTag)),
        fn_80278284, zero, 0x38, 2);
#undef sPlayFlag
#undef sDemoActive
#undef sPlayingBack
#undef sPlayPending
#undef sPlayEndTick
#undef sLastPlayTick
#undef sRecording
#undef cscriptNodeTag
}
#pragma scheduling on
#pragma pop
/* No-op element constructor: the cscript-movie keyframe array builder
 * constructNewArray calls it once per 0x38-byte record when initCscriptMovieCapture allocates
 * the captured keyframe list. */
void fn_80278284(void) {}

// Free the captured script-movie keyframe list and reset its count.
void fn_80278288(void) {
    if (gKeyframeList != 0) Mem_Free(gKeyframeList - 0x10);
    gKeyframeList = 0; gKeyframeCount = 0;
}

/* Starts capturing the cscript movie: turns recording on, clears the captured
   keyframe list, the playback flags and the playback tick range, then logs the
   tick recording began on (the script's "begin recording" command). */
#pragma scheduling invalid_target
void beginCscriptMovieRecording(void) {
#define sRecording       cscriptRecording /* 1 while keyframes are being captured */
#define sKeyCount        gCapturedKeyCount /* keyframes captured so far */
#define sPlayPending     moviePlayPending /* a movie is queued to play back */
#define sPlayingBack     moviePlayingBack /* 1 while the captured movie plays */
#define sPlayEndTick     playEndTick /* playback range end, -1 = unset */
#define sPlayStartTick   playStartTick /* playback range start, -1 = unset */
#define sCurrentTick     gFrameCount /* global tick/frame counter */
#define sMsgBeginRecord  cscriptMsgBeginRecord /* "script: begin recording on tick %d" */

    sRecording = 1;
    sKeyCount = 0;
    sPlayingBack = 0;
    sPlayPending = 0;
    Abend_Log(sMsgBeginRecord, sCurrentTick);
    sPlayEndTick = -1;
    sPlayStartTick = -1;

#undef sRecording
#undef sKeyCount
#undef sPlayPending
#undef sPlayingBack
#undef sPlayEndTick
#undef sPlayStartTick
#undef sCurrentTick
#undef sMsgBeginRecord
}
#pragma scheduling on

#pragma scheduling invalid_target
void fn_80278318(void) {
#define sRecording       cscriptRecording /* 1 while keyframes are being captured */
#define sPlayPending     moviePlayPending /* a movie is queued to play back */
#define sPlayingBack     moviePlayingBack /* 1 while the captured movie plays */
#define sCurrentTick     gFrameCount /* global tick/frame counter */
#define sMsgEndRecord    lbl_803475B4 /* "script: end recording on tick %d" */

    /* End the script movie recording: log the final tick and clear the record/playback flags. */
    Abend_Log(sMsgEndRecord, sCurrentTick);
    sRecording = 0;
    sPlayingBack = 0;
    sPlayPending = 0;

#undef sRecording
#undef sPlayPending
#undef sPlayingBack
#undef sCurrentTick
#undef sMsgEndRecord
}
#pragma scheduling on
/* Returns cscriptRecording (sRecording): nonzero while replay keyframes are being
 * captured. */
char fn_80278358(void) {
    return cscriptRecording;
}

extern char lbl_8055F5C9;
extern const char lbl_803475D8[];
extern double lbl_805640B0;
#pragma push
#pragma scheduling invalid_target
extern char lbl_8055C660;
void fn_80278360(const void *arg0)
{
  register unsigned char state;
  int count;
  int *base;
  volatile int *dst;
  volatile int *src;
  int now;
  int age;
  int old;
  int first;
  int first_1;
  int first_2;
  int second;
  int offset;
  float f;
  unsigned char temp;
  state = *((volatile unsigned char *) (&cscriptRecording));
  if (state == 0)
  {
    goto record;
  }
  first_1 = *((volatile int *) (&gCapturedKeyCount));
  if (first_1 != 0)
  {
    goto record;
  }
  now = *((volatile int *) (&gFrameCount));
  if (now > 10)
  {
    return;
  }
  if (temp == 0)
  {
    goto report_once;
  }
  count = *((volatile int *) (&gCapturedKeyCount));
  if (count >= 2)
  {
    goto report_once;
  }
  if (count == 0)
  {
    goto report_once;
  }
  base = (int *) lbl_8055F5B0;
  old = *((int *) ((((char *) base) + ((count - 1) * 0x38)) + 0x34));
  age = gFrameCount - old;
  if (age < 2)
  {
    return;
  }
  record:
  src = (volatile int *) arg0;

  count = *((volatile int *) (&gCapturedKeyCount));
  base = (int *) (*((volatile int *) (&lbl_8055F5B0)));
  offset = count * (0x38 & 0xFFFFFFFFFFFFFFFFu);
  now = *((volatile int *) (&gFrameCount));
  second = src[0x17];
  first_1 = src[0x16];
  *((volatile int *) (&gCapturedKeyCount)) = count + 1;
  dst = (volatile int *) (((char *) base) + offset);
  offset = src[0x18];
  dst[13] = now;
  now = src[0x19];
  dst[0] = first_1;
  first_2 = src[0x1A];
  dst[1] = second;
  second = src[0x1B];
  dst[2] = offset;
  offset = src[0x1C];
  dst[3] = now;
  now = src[0x1D];
  dst[4] = first_2;
  first = src[0x1E];
  dst[5] = second;
  second = src[0x1F];
  dst[6] = offset;
  offset = src[0x20];
  dst[7] = now;
  now = src[0x21];
  dst[8] = first;
  f = *((volatile float *) (((char *) src) + 0xBC));
  dst[9] = second;
  dst[10] = offset;
  dst[11] = now;
  *((volatile float *) (((char *) dst) + 0x30)) = f;
  return;
  report_once:
  if (((((lbl_8055F5C9 & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) == 0)
  {
    lbl_8055F5C9 = 1;
    Abend_Log(&lbl_8055C660, lbl_803475D8);
  }

}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_8027847C(void *arg0) {
    struct Key { float mat[12]; float value; int frame; };
    register const char *base = lbl_80347580;
    register char *obj = (char *)arg0;
    register struct Key *first, *next;
    struct Key *p=(struct Key *)lbl_8055F5B0;
    int now=gFrameCount;
    int count=gCapturedKeyCount;
    int i=0;
    float fraction, denominator, v, nextvalue;
    int delta, keybase;
    char buffer[256];
    int frame;
    while (i+2 < count) {
        if (p[1].frame > now) break;
        p++; i++;
    }
    if (i>=0 && i+1<count) {
        keybase=*(volatile int *)&lbl_8055F5B0;
        first=(struct Key *)(keybase + i*0x38);
        next=(struct Key *)(keybase + (i+1)*0x38);
        delta=next->frame-first->frame;
        denominator=lbl_805640A0;
        if ((float)delta > denominator) denominator=(float)delta;
        fraction=(float)(now-first->frame)/denominator;
        fraction = lbl_805640A4 < fraction ? lbl_805640A4 : fraction;
        fraction = fraction > lbl_805640A8 ? fraction : lbl_805640A8;
        fn_8026E22C((float *)(obj+0x58),first,next,fraction);
        nextvalue=next->value;
        v=first->value;
        *(float *)(obj+0xbc)=v+fraction*(nextvalue-v);
        if (*(unsigned char *)&moviePlayPending && !*(unsigned char *)&moviePlayingBack && gFrameCount>=playStartTick && gFrameCount<playStartTick+10) {
            moviePlayPending=0; moviePlayingBack=1; lbl_8055F5C4=-1;
            Abend_Log(base+0x70,playStartTick,playEndTick);
        } else if (*(unsigned char *)&moviePlayingBack && gFrameCount>((struct Key *)lbl_8055F5B0)[gCapturedKeyCount-1].frame) {
            moviePlayingBack=0;
            Abend_Log(base+0x90);
        }
        if (*(unsigned char *)&moviePlayingBack && gFrameCount!=lbl_8055F5C4) {
            lbl_8055F5C4=gFrameCount;
            frame=gFrameCount-playStartTick;
            if (frame>=0 && frame<=playEndTick-playStartTick && playStartTick<=playEndTick && frame%2==0) {
                Abend_Log(base+0xa8,frame);
                boundedSprintf(buffer,256,base+0xd0,sPendingMovieName,frame/2);
                gxSetTileGrid(2,2,1);
                requestScreenshot(buffer,1);
            }
        }
    } else {
        float *m=(float *)(obj+0x58);
        float end, zero, one;
        zero=lbl_805640A8; one=lbl_805640A4; end=lbl_805640AC;
        m[0]=one; m[1]=zero; m[2]=zero;
        m[3]=zero; m[4]=one; m[5]=zero;
        m[6]=zero; m[7]=zero; m[8]=one;
        m[9]=zero; m[10]=zero; m[11]=zero;
        *(float *)(obj+0xbc)=end;
    }
}
#pragma pop

#pragma pop
/* Queue a captured scripted movie for playback: refuse while keyframe recording is
 * still active, otherwise copy the movie name into the pending buffer (0x100 bytes)
 * and raise the play-pending flag. */
void queueMoviePlayback(char *name) {
#define sRecording   cscriptRecording /* 1 while keyframes are being captured */
#define sPlayPending moviePlayPending /* a movie is queued to play back */
#define sPlayingBack moviePlayingBack /* 1 while the captured movie plays */
    int remaining;
    char *dst;
    if ((unsigned char)sRecording != 0) {
        Abend_Log(strCantMakeMovieWhileRecording);
        return;
    }
    dst = sPendingMovieName;
    remaining = 0x100;
    while ((*dst++ = *name++) != '\0') {
        if (--remaining > 0)
            continue;
        dst[-1] = '\0';
        break;
    }
    sPlayPending = 1;
    sPlayingBack = 0;
#undef sRecording
#undef sPlayPending
#undef sPlayingBack
}
#pragma opt_propagation reset
extern char moviePlayPending;
/* Clear scripted-movie playback state: stop any playback and drop the queued movie. */
void fn_802787E4(void) {
    #define sPlayingBack moviePlayingBack /* 1 while the captured movie plays */
    #define sPlayPending moviePlayPending /* a movie is queued to play back */
    sPlayingBack = 0;
    sPlayPending = 0;
    #undef sPlayingBack
    #undef sPlayPending
}

extern char moviePlayingBack;
/* Returns moviePlayingBack (sPlayingBack): nonzero while the captured scripted movie plays back. */
char fn_802787F4(void) {
    return moviePlayingBack;
}

#define sPlayingBack moviePlayingBack /* 1 while the captured movie plays back */
#define sDemoActive  lbl_8055F5BB /* 1 while the scripted replay/demo runs */
/* Return 1 if any scripted-movie playback is active: either the captured
 * movie is playing back, or the scripted replay/demo mode is running. */
int fn_802787FC(void) {
    return ((unsigned char)sPlayingBack != 0) || ((unsigned char)sDemoActive != 0);
}

/* Return 1 when the cinematic camera mode (record type 0x19) has a queued movie (moviePlayPending) and playback hasn't started yet; otherwise return 0 while the movie plays back, else the moviePlayFlag. */ int checkScriptedMovieGate(void) {
    /* If the current scene/object from fn_802678E4(0) is type 0x19, flag moviePlayPending
       is set, and gFrameCount < playStartTick, return 1. Otherwise return 0 when
       moviePlayingBack is set, else return flag moviePlayFlag. */
    if (((int *)fn_802678E4(0))[4] == 0x19 && (unsigned char)moviePlayPending != 0 && gFrameCount < playStartTick) {
        return 1;
    }
    return (unsigned char)moviePlayingBack != 0 ? 0 : (unsigned char)moviePlayFlag;
}

extern char lbl_8055F5BB;
extern char moviePlayPending;
extern char moviePlayFlag;
extern int gFrameCount;
extern char moviePlayFlag;
extern int playStartTick;
extern int gFrameCount;
extern float lbl_805640A8;
extern float lbl_805640B8;
extern float lbl_805640BC;
void *fn_802678E4(int);

extern int playEndTick;
extern double lbl_805640B0;
#pragma scheduling reset
void fn_8027889C(float seconds) {
    /* Set the scripted-movie playback range's start tick: convert a time in seconds
       to the nearest ~60 Hz tick, rounding with +/- half a tick. */
#define sPlayStartTick playStartTick
    float ticks;
    float rounded;
    ticks = seconds / 0.016683366149663925f;
    if (ticks < 0.0f) {
        rounded = ticks - 0.5f;
    } else {
        rounded = 0.5f + ticks;
    }
    sPlayStartTick = (int)rounded;
#undef sPlayStartTick
}
extern float lbl_805640B8, lbl_805640BC;
#pragma scheduling reset
void fn_802788E0(float seconds) {
    /* Set the scripted-movie playback range's end tick: convert a time in seconds
       to the nearest ~60 Hz tick, rounding with +/- half a tick. */
#define sPlayEndTick playEndTick
    float ticks;
    float rounded;
    ticks = seconds / 0.016683366149663925f;
    if (ticks < 0.0f) {
        rounded = ticks - 0.5f;
    } else {
        rounded = 0.5f + ticks;
    }
    sPlayEndTick = (int)rounded;
#undef sPlayEndTick
}
#pragma push
#pragma scheduling invalid_target
/* Convert the playback range ticks (sPlayStartTick at playStartTick and
   sPlayEndTick at playEndTick) to seconds at ~60 ticks per second, and return
   1 only for a valid range (start >= 0 and end >= start). */
/* Convert the playback range ticks (playStartTick and playEndTick) to seconds at ~60 ticks/s; returns 1 only for a valid range (start >= 0 and end >= start). */ int getPlaybackRangeSeconds(float *outStartSeconds, float *outEndSeconds) {
    int valid = 0;
    *outStartSeconds = 0.016683366149663925f * (float)playStartTick;
    *outEndSeconds = 0.016683366149663925f * (float)playEndTick;
    if (playStartTick >= 0 && playEndTick >= playStartTick) valid = 1;
    return valid;
}
#pragma pop
void fn_8027888C(char playFlag) {
    /* Set the global scripted-movie playback flag. */
#define sPlayFlag moviePlayFlag
    sPlayFlag = playFlag;
#undef sPlayFlag
}

void fn_80278894(char demoActive) {
    /* Set the global scripted-replay/demo active flag. */
#define sDemoActive lbl_8055F5BB
    sDemoActive = demoActive;
#undef sDemoActive
}
extern int gCapturedKeyCount;
extern char cscriptRecording;
extern int Abend_Log(const char *, ...);
extern const char cscriptMsgBeginRecord[];
extern const char lbl_803475B4[];
extern const char strCantMakeMovieWhileRecording[];
extern char sPendingMovieName[];
extern int lbl_8055F5B0;
extern int lbl_8055F5C4;
extern const char lbl_80347580[];
extern void *constructNewArray(void *, void *, int, int, int);
extern int lbl_8055F5B0;
extern int lbl_8055F5C4;
extern void freeNewArrayBlock(int);
