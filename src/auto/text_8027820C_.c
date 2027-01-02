extern int lbl_8055F5B0;
extern int lbl_8055F5C4;
void *getCameraByIndex(int);
extern float lbl_805640A0, lbl_805640A4, lbl_805640A8, lbl_805640AC;
extern void blendCameraTransforms(float *, void *, void *, float);
extern void boundedSprintf(char *, int, const char *, ...);
extern void gxSetTileGrid(int, int, int);
extern void requestScreenshot(char *, int);
extern void freeNewArrayBlock(int);
extern const char lbl_80347580[];
extern int operatorNewArray(int, const char *);
extern void *constructNewArray(void *, void *, int, int, int);
extern void noopCscriptKeyframeCtor(void);
extern char moviePlayingBack;
extern char cscriptDemoActive;
extern char moviePlayPending;
extern char moviePlayFlag;
extern int gFrameCount;
extern int gCapturedKeyCount;
extern int playEndTick;
extern int playStartTick;
extern char cscriptRecording;
extern int Abend_Log(const char *, ...);
extern const char cscriptMsgBeginRecord[];
extern const char cscriptMsgEndRecord[];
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
 * constructCameraBlendGlobalArrays builds the 0x48-byte record array at cameraBlendRecords+0x188; the
 * elements need no per-element initialization. */
/* No-op per-element constructor used while building the camera blend record array. */ void noopBlendRecordCtor(void) {}

/* No-op element constructor for the four 0x50-byte camera-blend records at
 * cameraBlendRecords+0: fn_8002F53C calls it once per element while constructCameraBlendGlobalArrays
 * builds the camera-blend array; the records need no per-element setup. */
/* No-op per-element constructor for the four camera-blend records at cameraBlendRecords+0. */ void noopBlendRec0Ctor(void) {}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Initialize the cscript movie-capture subsystem: allocate the 2-slot keyframe list and reset the recording/playback/tick-range globals. */ void initCscriptMovieCapture(void) {
    /* Initialize the cscript movie-capture subsystem: allocate the empty 2-slot
     * keyframe list and reset the recording, playback and tick-range globals. */
#define sPlayFlag     moviePlayFlag
#define sDemoActive   cscriptDemoActive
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
        noopCscriptKeyframeCtor, zero, 0x38, 2);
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
/* No-op element constructor: the cscript-movie keyframe array builder calls it once per 0x38-byte record; empty in this build. */ void noopCscriptKeyframeCtor(void) {}

// Free the captured script-movie keyframe list and reset its count.
/* Free the captured script-movie keyframe list and reset its count. */ void freeCapturedKeyframes(void) {
    if (gKeyframeList != 0) Mem_Free(gKeyframeList - 0x10);
    gKeyframeList = 0; gKeyframeCount = 0;
}

/* Starts capturing the cscript movie: turns recording on, clears the captured
   keyframe list, the playback flags and the playback tick range, then logs the
   tick recording began on (the script's "begin recording" command). */
#pragma scheduling invalid_target
/* Script movie "begin recording" command: turns capture on, clears the keyframe
 * count and both playback flags, logs the tick recording began on, and resets
 * the playback tick range to unset (-1). */
void beginCscriptMovieRecording(void) {
    cscriptRecording = 1;
    gCapturedKeyCount = 0;
    moviePlayingBack = 0;
    moviePlayPending = 0;
    Abend_Log(cscriptMsgBeginRecord, gFrameCount);
    playEndTick = -1;
    playStartTick = -1;
}
#pragma scheduling on

#pragma scheduling invalid_target
/* Script movie "end recording" command: logs the final tick recording ended on,
 * then clears the recording flag and both playback flags. */
void endCscriptMovieRecording(void) {
    Abend_Log(cscriptMsgEndRecord, gFrameCount);
    cscriptRecording = 0;
    moviePlayingBack = 0;
    moviePlayPending = 0;
}
#pragma scheduling on
/* Returns cscriptRecording (sRecording): nonzero while replay keyframes are being
 * captured. */
/* Returns the cscript recording flag: nonzero while replay keyframes are being captured. */ char isCscriptRecordingActive(void) {
    return cscriptRecording;
}

extern char cscriptOutOfNodesWarned;
extern const char cscriptMsgOutOfNodes[];
extern double lbl_805640B0;
#pragma push
#pragma scheduling invalid_target
extern char strPercentS;
/* Captures one cscript-movie keyframe: copies the object's camera matrix at 0x58
 * (twelve ints) and its value at 0xBC into the next free slot of the 2-slot
 * keyframe list, keeping keys at least 2 frames apart. When the keyframe cannot
 * be stored (not recording, list full, or just started), logs
 * "script: out of nodes!" once via the "%s" passthrough. */
void captureCscriptKeyframe(const void *obj) {
    struct CscriptKeyframe {
        int mat[12];
        float value;
        int frame;
    };
    const int *src = (const int *)obj;
    struct CscriptKeyframe *key;
    unsigned char rec = *(unsigned char *)&cscriptRecording;

    if (rec && gKeyframeCount == 0 && gFrameCount > 10) {
        return;
    }
    if (!rec || gKeyframeCount >= 2) {
        goto reportOnce;
    }
    if (gKeyframeCount != 0) {
        if (gFrameCount - ((struct CscriptKeyframe *)gKeyframeList)[gKeyframeCount - 1].frame < 2) {
            return;
        }
    }
    key = &((struct CscriptKeyframe *)gKeyframeList)[gKeyframeCount++];
    key->frame = gFrameCount;
    key->mat[0] = src[0x16];
    key->mat[1] = src[0x17];
    key->mat[2] = src[0x18];
    key->mat[3] = src[0x19];
    key->mat[4] = src[0x1A];
    key->mat[5] = src[0x1B];
    key->mat[6] = src[0x1C];
    key->mat[7] = src[0x1D];
    key->mat[8] = src[0x1E];
    key->mat[9] = src[0x1F];
    key->mat[10] = src[0x20];
    key->mat[11] = src[0x21];
    key->value = *(const float *)((const char *)obj + 0xBC);
    return;
reportOnce:
    if (!*(unsigned char *)&cscriptOutOfNodesWarned) {
        *(unsigned char *)&cscriptOutOfNodesWarned = 1;
        Abend_Log(&strPercentS, cscriptMsgOutOfNodes);
    }
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Camera mode 24 (cscript movie playback): finds the two captured keyframes around the current frame,
 * eases the camera transform and FOV between them, then drives the movie recorder — logs the start and
 * end of playback and, while playing, requests one screenshot per two frames if the frame-range,
 * tick and %2 checks all pass. */
void updateCscriptMovieCamera(void *arg0) {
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
        blendCameraTransforms((float *)(obj+0x58),first,next,fraction);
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
        if (*(unsigned char *)&moviePlayingBack) {
            int cur = gFrameCount;
            if (cur != lbl_8055F5C4) {
                lbl_8055F5C4 = cur;
                frame = cur - playStartTick;
                if (frame>=0 && frame<=playEndTick-playStartTick && playStartTick<=playEndTick && frame%2==0) {
                    Abend_Log(base+0xa8,frame);
                    boundedSprintf(buffer,256,base+0xd0,sPendingMovieName,frame/2);
                    gxSetTileGrid(2,2,1);
                    requestScreenshot(buffer,1);
                }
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
/* Clear scripted-movie playback state: drop the playing and pending-play flags. */ void resetMoviePlaybackState(void) {
    #define sPlayingBack moviePlayingBack /* 1 while the captured movie plays */
    #define sPlayPending moviePlayPending /* a movie is queued to play back */
    sPlayingBack = 0;
    sPlayPending = 0;
    #undef sPlayingBack
    #undef sPlayPending
}

extern char moviePlayingBack;
/* Returns moviePlayingBack (sPlayingBack): nonzero while the captured scripted movie plays back. */
/* Returns the movie-playback flag: nonzero while the captured scripted movie is playing back. */ char isCscriptMoviePlayingBack(void) {
    return moviePlayingBack;
}

#define sPlayingBack moviePlayingBack /* 1 while the captured movie plays back */
#define sDemoActive  cscriptDemoActive /* 1 while the scripted replay/demo runs */
/* Return 1 if any scripted-movie playback is active: either the captured
 * movie is playing back, or the scripted replay/demo mode is running. */
/* Return 1 if any scripted-movie playback is active: either the captured movie is playing back, or the scripted replay/demo mode is running. */ int isCscriptMovieActive(void) {
    return ((unsigned char)sPlayingBack != 0) || ((unsigned char)sDemoActive != 0);
}

/* Return 1 when the cinematic camera mode (record type 0x19) has a queued movie (moviePlayPending) and playback hasn't started yet; otherwise return 0 while the movie plays back, else the moviePlayFlag. */ int checkScriptedMovieGate(void) {
    /* If the current scene/object from getCameraByIndex(0) is type 0x19, flag moviePlayPending
       is set, and gFrameCount < playStartTick, return 1. Otherwise return 0 when
       moviePlayingBack is set, else return flag moviePlayFlag. */
    if (((int *)getCameraByIndex(0))[4] == 0x19 && (unsigned char)moviePlayPending != 0 && gFrameCount < playStartTick) {
        return 1;
    }
    return (unsigned char)moviePlayingBack != 0 ? 0 : (unsigned char)moviePlayFlag;
}

extern char cscriptDemoActive;
extern char moviePlayPending;
extern char moviePlayFlag;
extern int gFrameCount;
extern char moviePlayFlag;
extern int playStartTick;
extern int gFrameCount;
extern float lbl_805640A8;
extern float lbl_805640B8;
extern float lbl_805640BC;
void *getCameraByIndex(int);

extern int playEndTick;
extern double lbl_805640B0;
#pragma scheduling reset
void setMoviePlayStartTick(float seconds) {
    /* Set the scripted-movie playback range's start tick: convert a time in seconds
       to the nearest ~60 Hz tick, rounding with +/- half a tick. */
    float ticks;
    float rounded;
    ticks = seconds / 0.016683366149663925f;
    if (ticks < 0.0f) {
        rounded = ticks - 0.5f;
    } else {
        rounded = 0.5f + ticks;
    }
    playStartTick = (int)rounded;
}
extern float lbl_805640B8, lbl_805640BC;
#pragma scheduling reset
/* Store the scripted-movie playback end as a tick count: convert endSeconds to ~60 Hz ticks with +/-0.5 rounding into playEndTick. */ void setCscriptMovieEndTick(float endSeconds) {
    /* Set the scripted-movie playback range's end tick: convert a time in seconds
       to the nearest ~60 Hz tick, rounding with +/- half a tick. */
#define sPlayEndTick playEndTick
    float ticks;
    float rounded;
    ticks = endSeconds / 0.016683366149663925f;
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
/* Set the global moviePlayFlag byte that checkScriptedMovieGate reads (nonzero
 * means scripted movie playback is allowed). */
void setMoviePlayFlag(char playFlag) {
    moviePlayFlag = playFlag;
}

/* Sets the global scripted-replay/demo active flag (cscriptDemoActive): 1 while the scripted replay/demo runs. */ void setCscriptDemoActive(char demoActive) {
    /* Set the global scripted-replay/demo active flag. */
#define sDemoActive cscriptDemoActive
    sDemoActive = demoActive;
#undef sDemoActive
}
extern int gCapturedKeyCount;
extern char cscriptRecording;
extern int Abend_Log(const char *, ...);
extern const char cscriptMsgBeginRecord[];
extern const char cscriptMsgEndRecord[];
extern const char strCantMakeMovieWhileRecording[];
extern char sPendingMovieName[];
extern int lbl_8055F5B0;
extern int lbl_8055F5C4;
extern const char lbl_80347580[];
extern void *constructNewArray(void *, void *, int, int, int);
extern int lbl_8055F5B0;
extern int lbl_8055F5C4;
extern void freeNewArrayBlock(int);
