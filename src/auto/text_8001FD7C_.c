#include <types.h>
extern int s_stageIndex, s_difficultyType;
extern int s_lastTipIndex, s_tipTextId, s_eventNameText, s_eventSubtextId;
extern unsigned char s_eventIsTutorial;
extern signed char s_isNonExciteEvent;
extern struct lbl_8035BAD8_t { float f0; int f4; int f8; } s_overlayStats;
extern char s_tipTextBuffer[];
extern int getEveRecord(int);
extern void getEventEnvironName(int);
extern int getEventDisplayName(void);
extern int getCurrentEventName(int);
typedef struct KObj KObj;
struct KVt {
    char pad0[0xC];
    unsigned char (*f0C)(KObj *, void *);
    char pad1[8];
    int (*f18)(KObj *, void *, int);
    char pad2[0x40];
    int (*f5C)(KObj *, int);
};
struct KObj { struct KVt *vt; };
typedef struct KArg {
    int f0;
    int f4;
    int f8;
    int fC;
    char pad[0x10];
    KObj *obj;
} KArg;
extern KArg *getContestSlotEntry(int);
extern int getLocalizedText(void *);
extern int lookupMessageId(void *);
extern int getDifficultyProperty(void *, int, int);
extern void readGradeInfo(void *, int);
extern int getRankOverride(void);
extern int getArrayElement(void *, int);
extern float getDifficultyValue(int, int);
extern int randomInt(int, int);
extern char *gStatFallbackText;
extern int getCurrentIdentSlot(void);
extern int getStatValueIndex(int, int, int, int, int);
extern void formatStatOptionValue(int, int, unsigned char *, int);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char lbl_8055D644;
extern unsigned char lbl_8055D645;
extern int lbl_8055D638;
extern int gTipsOverlayStartTimeMs;
extern int lbl_8055D640;
/* Tips/results overlay state, started by startTipsOverlay and advanced by fn_800207B0. */
#define TIPS_START_MS  gTipsOverlayStartTimeMs /* overlay start time, drives the fade-in */
#define TIPS_CAMERA_MS lbl_8055D638 /* time the current tips camera entry began */
#define TIPS_WAIT_MS   lbl_8055D640 /* last tick while the overlay is paused */
#define OVERLAY_ON     lbl_8055D644 /* the overlay is being shown */
#define OVERLAY_PAUSED lbl_8055D645 /* overlay waits for a pause/jump condition to clear */
#define TIPS_ZOOM_ACTIVE gTipsZoomActive /* timed tips camera zoom is in progress */
#define GetTimeMs      KERNEL_GetTimeMs
#define RestartPhysics restartPhysicsFade /* reset the physics fader / pending command to restart the race */
extern unsigned char gLoadingTextMade;
extern int sTipsFontMain;
extern unsigned int cacheGeneration;
extern float lbl_805604A8;
extern float lbl_805604AC;
extern float lbl_805604B0;
extern float lbl_805604B4;
extern float lbl_805604B8;
extern char s_tipsConfig[];
extern int sTipsTex0;
extern int sTipsTex1;
extern int sTipsTex2;
extern int sTipsTex3;
extern int s_pendingDspRequest;
extern int sTipsFontAlt;
extern int sTipsArtSetMain;
extern int sTipsArtSetAlt;
extern void WaitForNamedResource(void*);
extern int loadFontTexture(void*);
extern int ArtSetGet(void*);
extern int RegisterTextureByName(void*, int);
extern void releaseTextureRef(int);
extern void releaseFontBlock(int);
extern void releaseArtSet(int);
extern void boundedSprintf(void*, ...);
  extern void setAudioHooksEnabled(s32);
  extern unsigned char gTipsZoomActive;
  extern void beginUIFrame(void*);
  extern void finalizeRenderShutdown(void*);
  extern void initDefaultViewMatrix(void*);
  extern void fn_800209A0(int, float);
void loadTipsOverlayResources(void);
void drawTipsLoadingText(int);
struct cfg_t {
    char f0[0xc];
    char f1[0xc];
    char f2[0x10];
    char f3[0x10];
    char f4[0x10];
    char f5[0x10];
    char f6[0x10];
    char f7[0x10];
};
extern struct TipsTextObj gTipsLoadingText;
struct lbl_8035BAF0_t { float f0; int f4; int f8; };
extern struct lbl_8035BAF0_t lbl_8035BAF0;
extern char gLoadingTextPath[0x100];
int KERNEL_GetTimeMs(void);
extern int lbl_8055D630;
extern int lbl_8055D634;
extern char sTipsCameras[];
extern float lbl_805604BC;
extern float lbl_805604C0;
extern float lbl_805604C4;
extern float lbl_805604C8;
extern float lbl_805604CC;
extern float lbl_805604D0;
extern float lbl_805604D4;
extern float lbl_805604D8;
extern float lbl_805604DC;
extern float lbl_805604E0;
extern void findDecalTrackCrossing(float*, float*, float);
extern double cos(double);
extern float queryGroundHeight(float, float, float, float, float, float, float);
extern void fn_8026E22C(float*, void*, void*, float);
extern void orthonormalizeBasis(float*);
extern double lbl_805604E8;
void restartPhysicsFade(void);
int initLocalizedMessage(void*, void*);
void resolveLocalizedMessage();
int drawTextLine(int, int, int, int, float, float, float, float, float);
extern void *getQuietValueFile(void *);
extern void releaseValueFile(void *);
extern int getCameraEntryTransform(void *, void *, void *);
extern void Abend_Log(const char *, ...);
extern void Abend_Panic(const char *, ...);
extern int isCarImageOptionSet(void);
extern int isCarIconOptionSet(void);
extern int isDirectToTrackOptionSet(void);
extern int strcmp(const char *, const char *);
extern char lbl_80558D90;
extern char lbl_80558D98;
typedef void *(*VF_pp)(void *, void *);
typedef void *(*VF_pi)(void *, int);
typedef void *(*VF_p)(void *);
typedef int (*VF_ip)(void *, void *);
typedef float (*VF_fp)(void *, void *);
typedef char (*VF_cpi)(void *, void *, int);
#define VSLOT(o, off, T) ((T)(*(void ***)(o))[(off) / 4])
#pragma cplusplus on
struct VList_800201F0 {
    virtual void *f8(const char *);
    virtual void *fC();
    virtual int f10(const char *);
};
struct VObj_800201F0 {
    virtual const char *f8();
    virtual void *fC();
    virtual int f10(const char *);
    virtual void *f14(const char *);
    virtual void *f18();
    virtual void *f1C();
    virtual void *f20();
    virtual float f24(const char *);
    virtual void *f28();
    virtual void *f2C();
    virtual char f30(const char *, int);
    virtual void *f34();
    virtual void *f38();
    virtual void *f3C();
    virtual void *f40();
    virtual void *f44();
    virtual void *f48();
    virtual void *f4C();
    virtual void *f50();
    virtual void *f54();
    virtual void *f58();
    virtual void *f5C();
    virtual VObj_800201F0 *f60(int);
};
#pragma cplusplus reset
extern void startTipsOverlay(void);

#pragma scheduling invalid_target
/* Load the tips-overlay resources: wait for race.res, load the two font textures and art sets, and register the four bar textures into the sTips* globals. */ void loadTipsOverlayResources(void) {
    static char sRaceRes[] = "race.res";
    static char sUifnt[] = "uifnt_o.gtx";
    static char sDigiface[] = "digiface.gtx";
    static char sLoadback[] = "loadback.img";
    static char sTipsBox[] = "tips_box.art";
    static char sBar1Top[] = "bar1_top.tex";
    static char sBar1Bot[] = "bar1_bot.tex";
    static char sBar1BkTop[] = "bar1bktop.tex";
    static char sBar1BkBot[] = "bar1bkbot.tex";

    WaitForNamedResource(sRaceRes);
    sTipsFontMain = loadFontTexture(sUifnt);
    sTipsFontAlt = loadFontTexture(sDigiface);
    sTipsArtSetMain = ArtSetGet(sLoadback);
    sTipsArtSetAlt = ArtSetGet(sTipsBox);
    sTipsTex0 = RegisterTextureByName(sBar1Top, 0);
    sTipsTex1 = RegisterTextureByName(sBar1Bot, 0);
    sTipsTex2 = RegisterTextureByName(sBar1BkTop, 0);
    sTipsTex3 = RegisterTextureByName(sBar1BkBot, 0);
}
#pragma scheduling on

/* Tear down the tips overlay's UI resources: clear the pending DSP request, release the four
 * texture refs (set to -2) and free the two font blocks and two art sets. */
void releaseTipsOverlayResources(void) {
    s_pendingDspRequest = 0;
    releaseTextureRef(sTipsTex3);
    sTipsTex3 = -2;
    releaseTextureRef(sTipsTex2);
    sTipsTex2 = -2;
    releaseTextureRef(sTipsTex0);
    sTipsTex0 = -2;
    releaseTextureRef(sTipsTex1);
    sTipsTex1 = -2;
    releaseFontBlock(sTipsFontMain);
    sTipsFontMain = 0;
    releaseFontBlock(sTipsFontAlt);
    sTipsFontAlt = 0;
    releaseArtSet(sTipsArtSetMain);
    sTipsArtSetMain = 0;
    releaseArtSet(sTipsArtSetAlt);
    sTipsArtSetAlt = 0;
}

/* Restart action on the tips/results overlay: pause it, stamp the pause time, then request a physics restart. */
/* X press on the tips overlay: pause the overlay, stamp the pause time, then restart the race. */ void restartRaceFromTipsOverlay(void) {
    OVERLAY_PAUSED = 1;
    TIPS_WAIT_MS = GetTimeMs();
    RestartPhysics();
}

#pragma dont_inline on
/* Start/reset the tips overlay: stamp the start and camera timers with the current time, clear the pause timer, mark the overlay active and not paused. */
void startTipsOverlay(void) {
#pragma scheduling off
    int now;
    now = GetTimeMs();
    TIPS_START_MS = now;
    TIPS_CAMERA_MS = now;
    TIPS_WAIT_MS = 0;
    OVERLAY_ON = 1;
    OVERLAY_PAUSED = 0;
#pragma scheduling on
}
#pragma dont_inline off

#pragma dont_inline on
/* Reset the tips/results overlay: turn it off and clear any pending pause. */ void resetTipsOverlayState(void) {
    /* Reset the tips/results overlay: turn it off and clear any pending pause. */
    OVERLAY_ON = 0;
    OVERLAY_PAUSED = 0;
}
#pragma dont_inline off

extern char s_tipsConfig[];
extern int sTipsTex0;
extern int sTipsTex1;
extern int sTipsTex2;
extern int sTipsTex3;
extern int s_pendingDspRequest;
extern int sTipsFontAlt;
extern int sTipsArtSetMain;
extern int sTipsArtSetAlt;
extern void WaitForNamedResource(void*);
extern int loadFontTexture(void*);
extern int ArtSetGet(void*);
extern int RegisterTextureByName(void*, int);
extern void releaseTextureRef(int);
extern void releaseFontBlock(int);
extern void releaseArtSet(int);

/* Formats the tip-message key for `index` into `buffer`, picking the format string from the tips config block by message ID. */ void formatTipMessage(int index, int formatId, void *buffer, int bufferSize) {
    /* Format a 1-based index into the buffer, selecting a format string by ID from s_tipsConfig offsets. */
    char *configBlock = s_tipsConfig;
    switch (formatId) {
        case 0x180303:
            ((void (*)(void *, int, char *, ...))boundedSprintf)(buffer, bufferSize, configBlock + 0x98, index + 1);
            return;
        case 0x180201:
            ((void (*)(void *, int, char *, ...))boundedSprintf)(buffer, bufferSize, configBlock + 0xAC, index + 1);
            return;
        case 0x180304:
            ((void (*)(void *, int, char *, ...))boundedSprintf)(buffer, bufferSize, configBlock + 0xC0, index + 1);
            return;
        default:
            ((void (*)(void *, int, char *, ...))boundedSprintf)(buffer, bufferSize, configBlock + 0xD4, index + 1);
            return;
    }
}

extern void PSVECCrossProduct();
extern void PSVECNormalize(float *, float *);
typedef void (*Cross3)(float *, float *, float *);
typedef void (*Cross4)(float *, float *, float *, float);
typedef void (*Cross5)(float *, float *, float *, float, float);
typedef void (*Cross7)(float *, float *, float *, float, float, float, float);
#pragma scheduling 603
/* Orthonormalizes a 3x3 basis in place: keeps its third vector (forward), rebuilds
 * the first from the world up axis (0,1,0), then makes all three unit and perpendicular. */
void orthonormalizeBasis(float *basis) {
    float worldUp[3];
    float forward[3];
    float up[3];
    float side[3];
    float sideX, sideY, sideZ, forwardX, forwardY, forwardZ;

    worldUp[0] = 0.0f;
    worldUp[1] = 1.0f;
    worldUp[2] = 0.0f;
    ((Cross3)PSVECCrossProduct)(worldUp, basis + 6, basis);
    ((Cross3)PSVECCrossProduct)(basis + 6, basis, basis + 3);

    sideZ = basis[2];
    sideY = basis[1];
    sideX = basis[0];
    side[0] = sideX;
    side[1] = sideY;
    side[2] = sideZ;
    forwardZ = basis[8];
    forwardY = basis[7];
    forwardX = basis[6];
    forward[0] = forwardX;
    forward[1] = forwardY;
    forward[2] = forwardZ;
    ((Cross3)PSVECCrossProduct)(forward, side, up);
    PSVECNormalize(side, side);
    PSVECNormalize(up, up);
    ((Cross3)PSVECCrossProduct)(side, up, forward);

    basis[0] = side[0];
    basis[1] = side[1];
    basis[2] = side[2];
    basis[3] = up[0];
    basis[4] = up[1];
    basis[5] = up[2];
    basis[6] = forward[0];
    basis[7] = forward[1];
    basis[8] = forward[2];
}
/* Key-input handler: turn the AXFX audio hooks off (enabled = 0). */
void disableAudioHooks(void) {
    setAudioHooksEnabled(0);
}

/* Returns the results-overlay alpha: 0xFF after a 0x12C-tick delay, fading to 0x00 over ~1000 ticks. */ int computeOverlayFade(void) {
    /* Return a fade alpha (0xFF down to 0x00) based on time since gTipsOverlayStartTimeMs,
       starting 0x12C ticks after it and ramping over ~1000 ticks. */
    s32 clamped;
    u32 scaled;

    scaled = (((KERNEL_GetTimeMs() - gTipsOverlayStartTimeMs) - 0x12C) << 8) / 1000;
    clamped = scaled & ((s32) (-(s32) scaled & ~scaled) >> 0x1F);
    clamped = (clamped < 0xFF) ? clamped : 0xFF;
    return 0xFF - clamped;
}

/* Names and messages the tips loader uses; they sit in .data right after this
   module's config block (s_tipsConfig), so they are reached as offsets from it. */
#define TIPS_VAL_FILE     (base + 0xE4)  /* "camera3.val" */
#define TIPS_SEQ_NAME     (base + 0xF0)  /* "tips_sequence" */
#define TIPS_MSG_GOT_SEQ  (base + 0x100) /* "tips: got tips sequence" */
#define TIPS_PROP_START   (base + 0x118) /* "start_camera" */
#define TIPS_PROP_END     (base + 0x128) /* "end_camera" */
#define TIPS_MSG_NO_CAM1  (base + 0x134) /* "tips: can't find camera1 %s" */
#define TIPS_MSG_NO_CAM2  (base + 0x150) /* "tips: can't find camera2 %s" */
#define TIPS_PROP_TIME    (base + 0x16C) /* "duration" */
#define TIPS_MSG_NO_SEQ   (base + 0x178) /* "tips: camera3 does not contain tips sequence" */
#define TIPS_ITEM_CAMERA  (&lbl_80558D90) /* item type read here: "camera" */
#define TIPS_PROP_HERMITE (&lbl_80558D98) /* "hermite" */

/* One "camera" entry of the tips sequence (0x70 bytes; up to 8 of them live in
   the array at sTipsCameras, their count is lbl_8055D630 and the one being
   shown lbl_8055D634).  getCameraEntryTransform fills the two camera records by name, each
   with the extra float its lookup returns. */
struct TipsCamera_8035B758 {
    unsigned char startCamera[0x30]; /* the "start_camera" record */
    unsigned char endCamera[0x30];   /* the "end_camera" record */
    float startCameraParam;          /* float that came with the first record */
    float endCameraParam;            /* ... and with the second */
    float duration;                  /* the item's "duration" */
    char hermite;                    /* the item's "hermite" flag */
};
#pragma cplusplus on
#pragma use_lmw_stmw off
/* Loads the tip camera sequence at start-up: opens the "camera3.val" parameter
   archive, walks the items of its "tips_sequence" list and turns every "camera"
   item into one TipsCamera_8035B758 entry - the two cameras it names looked up
   by name, plus its duration and hermite flag.  Afterwards it (re)arms the tips
   flag lbl_8055D644 from the game-option bits, unless s_eventIsTutorial forces tips
   off. */
/* Load the tips camera sequence from camera3.val into the tips-camera array and arm the tips overlay from the game options */ extern "C" void Tips_LoadCameraSequence(void) {
    int tipsEnabled;
    char *base = s_tipsConfig;
    VList_800201F0 *valFile;
    VObj_800201F0 *sequence;
    VObj_800201F0 *item;
    int itemIndex;
    startTipsOverlay();
    lbl_8055D630 = 0; /* number of entries in the sequence */
    lbl_8055D634 = 0; /* entry being shown */
    valFile = (VList_800201F0 *)getQuietValueFile(TIPS_VAL_FILE);
    if (valFile != 0) {
        if (valFile->f10(TIPS_SEQ_NAME) != 0) {
            sequence = (VObj_800201F0 *)valFile->f8(TIPS_SEQ_NAME);
            Abend_Log(TIPS_MSG_GOT_SEQ);
            for (itemIndex = 0; (item = sequence->f60(itemIndex)) != 0; itemIndex++) {
                if (strcmp(item->f8(), TIPS_ITEM_CAMERA) == 0) {
                    void *startName = item->f14(TIPS_PROP_START);
                    void *endName = item->f14(TIPS_PROP_END);
                    struct TipsCamera_8035B758 *entry =
                        (struct TipsCamera_8035B758 *)(sTipsCameras + lbl_8055D630 * 0x70);
                    lbl_8055D630 += 1;
                    if (getCameraEntryTransform(startName, entry->startCamera, &entry->startCameraParam) == 0) {
                        Abend_Panic(TIPS_MSG_NO_CAM1, startName);
                    }
                    /* the game reports the start camera's name here, too */
                    if (getCameraEntryTransform(endName, entry->endCamera, &entry->endCameraParam) == 0) {
                        Abend_Panic(TIPS_MSG_NO_CAM2, startName);
                    }
                    entry->duration = item->f24(TIPS_PROP_TIME);
                    entry->hermite = item->f30(TIPS_PROP_HERMITE, 0);
                }
            }
        } else {
            Abend_Log(TIPS_MSG_NO_SEQ);
        }
        releaseValueFile(valFile);
    }
    tipsEnabled = 0;
    gTipsZoomActive = 0;
    if (isCarImageOptionSet() != 0 || isCarIconOptionSet() != 0 || isDirectToTrackOptionSet() != 0) {
        tipsEnabled = 1;
    }
    /* __cntlzw(x) >> 5 is just "x != 0", written as a 0/1 byte */
    *(signed char *)&lbl_8055D644 = (unsigned int)__cntlzw(tipsEnabled) >> 5;
    if (s_eventIsTutorial != 0) {
        lbl_8055D644 = 0;
        gTipsZoomActive = 1;
    }
}
#pragma cplusplus reset
/* RealName: Tips_HideOverlay
 * Thunk for the race teardown: take the tips/results overlay off screen and
 * clear the pause it may be waiting on (resetTipsOverlayState). */
void tipsHideOverlay(void) {
    /* Race teardown: hide the tips/results overlay (original name Tips_HideOverlay). */
    resetTipsOverlayState();
}

#pragma push
#pragma processor 750
#pragma scheduling on
/* Build the tips/results overlay's camera view: a decal-track-crossing basis pulsed by the 50 s overlay timer, optionally blended toward the timed sTipsCameras entry, written to *viewMatrix (Mat33 at +0, Vec3 translation at +0x24); *outScale gets the overlay's scale factor. */ void buildTipsViewMatrix(void* viewMatrix, float* outScale) {
    float out1[2], out2[2];
    float mat[12];
    float var_f1;
    float var_f3;
    float var_f31;
    float temp_f1;
    float temp_f2;
    float temp_f3;
    float temp_f4;
    float temp_f5;
    float temp_f6;
    float temp_f7;
    s32 temp_r3;
    s32 temp_r0;
    void* temp_r28;
    float temp;

    mat[1] = 0.0f;
    mat[0] = 1.0f;
    mat[2] = 0.0f;
    mat[3] = 0.0f;
    mat[4] = 1.0f;
    mat[5] = 0.0f;
    mat[6] = 0.0f;
    mat[7] = 0.0f;
    mat[8] = 1.0f;
    mat[9] = 0.0f;
    mat[10] = 0.0f;
    mat[11] = 0.0f;
    findDecalTrackCrossing(out1, out2, 1.0f);
    mat[9] = out1[0];
    mat[10] = lbl_805604B4;
    mat[11] = out1[1];
    mat[6] = out2[0];
    mat[7] = lbl_805604B4;
    mat[8] = out2[1];
    ((Cross7)PSVECCrossProduct)(&mat[3], &mat[6], &mat[0], out2[0], out1[1], lbl_805604B4, out1[0]);
    temp_r3 = KERNEL_GetTimeMs();
    temp_r0 = (temp_r3 - gTipsOverlayStartTimeMs) / 50000;
    temp_r0 = (temp_r3 - gTipsOverlayStartTimeMs) - temp_r0 * 50000;
    temp_f2 = (float)temp_r0 / lbl_805604BC * lbl_805604C0;
    temp_f7 = lbl_805604C4 + (lbl_805604C8 * (-(float)cos(temp_f2) + lbl_805604B8));
    temp_f5 = mat[9];
    temp_f3 = mat[10];
    temp_f4 = mat[7] * temp_f7;
    temp_f6 = mat[6] * temp_f7;
    temp_f1 = temp_f5 + temp_f6;
    temp_f2 = mat[11] + (mat[8] * temp_f7);
    mat[9] = temp_f1;
    temp = temp_f3 + temp_f4;
    mat[10] = temp;
    mat[11] = temp_f2;
    mat[10] = lbl_805604CC + queryGroundHeight(temp_f1, temp_f2, temp_f3, temp_f4, temp_f5, temp_f6, temp_f7);
    var_f1 = lbl_805604D0;
    if (lbl_8055D630 > 0) {
        temp_r28 = &sTipsCameras[lbl_8055D634 * 0x70];
        var_f31 = lbl_805604D4 * (float)(KERNEL_GetTimeMs() - lbl_8055D638);
        if (var_f31 > *(float*)&((char*)temp_r28)[0x68]) {
            lbl_8055D634 = (lbl_8055D634 + 1) % lbl_8055D630;
            lbl_8055D638 = KERNEL_GetTimeMs();
        }
        var_f3 = lbl_805604B8 < ((var_f31 - lbl_805604B4) / (*(float*)&((char*)temp_r28)[0x68] - lbl_805604B4)) ? lbl_805604B8 : ((var_f31 - lbl_805604B4) / (*(float*)&((char*)temp_r28)[0x68] - lbl_805604B4));
        var_f3 = var_f3 > lbl_805604B4 ? var_f3 : lbl_805604B4;
        var_f31 = lbl_805604B4 + var_f3 * lbl_805604B8;
        if (*(unsigned char*)&((char*)temp_r28)[0x6C] != 0) {
            var_f1 = lbl_805604D8;
            if (var_f31 < var_f1) {
                var_f1 = lbl_805604D8;
            } else if (var_f31 > lbl_805604B8) {
                var_f1 = lbl_805604B8;
            } else if (var_f31 > lbl_805604B4) {
                var_f1 = var_f31 * (var_f31 * (lbl_805604DC * var_f31)) + var_f31 * (lbl_805604E0 * var_f31);
            } else {
                var_f1 = var_f31 * (var_f31 * (lbl_805604DC * var_f31)) - var_f31 * (lbl_805604E0 * var_f31);
            }
            var_f31 = var_f1;
        }
        fn_8026E22C(mat, temp_r28, (char*)temp_r28 + 0x30, var_f31);
        orthonormalizeBasis(mat);
        var_f1 = *(float*)&((char*)temp_r28)[0x60] + var_f31 * (*(float*)&((char*)temp_r28)[0x64] - *(float*)&((char*)temp_r28)[0x60]);
    }
    {
        typedef struct { float m[9]; } Mat33;
        typedef struct { float v[3]; } Vec3;
        *(Mat33*)viewMatrix = *(Mat33*)mat;
        *(Vec3*)((char*)viewMatrix + 0x24) = *(Vec3*)&mat[9];
    }
    *outScale = var_f1;
}
#pragma pop
extern int Camera_SetViewMatrix(void*, int, float);
extern int queuePlayerGameOverride(int, int);
/* Update timed overlay state: while it is shown but paused, clear the pause once the
 * race fade is nearly gone (getOverlayFadeValue() > 0xF0) or 0x4B0 ms passed TIPS_WAIT_MS;
 * while shown, rebuild the tips view matrix, hand it to the camera and queue override 0x15. */
void updateTimedOverlayState(void) {
    char overlayData[0x30];
    float overlayScale;

    if ((OVERLAY_ON != 0) && (OVERLAY_PAUSED == 0)) {
        KERNEL_GetTimeMs();
    }
    if ((OVERLAY_ON != 0) && (OVERLAY_PAUSED != 0) && ((getOverlayFadeValue() > 0xF0) || ((KERNEL_GetTimeMs() - TIPS_WAIT_MS) > 0x4B0))) {
        OVERLAY_PAUSED = 0;
        OVERLAY_ON = 0;
    }
    if (OVERLAY_ON != 0) {
        buildTipsViewMatrix(&overlayData, &overlayScale);
        Camera_SetViewMatrix(&overlayData, 0, overlayScale);
        queuePlayerGameOverride(0x15, -1);
    }
}

extern int sScreenWidth;
extern int sScreenHeight;
extern double lbl_805604E8;
extern float lbl_805604F0;
extern float lbl_805604F4;
extern float lbl_805604F8;
extern float lbl_805604FC;
extern int drawPictureScaled(int, int, s32, f32, f32, f32, f32, f32);
#pragma push
#pragma dont_inline on
/* Draw the loadback picture scaled to a 4:3-corrected screen-sized quad, with alpha in the top byte of the tint (RGB forced white). */ void drawLoadbackPicture(int alpha) {
    f32 width;
    f32 height;

    width = (16.0f / 9.0f) * (f32)sScreenWidth / (4.0f / 3.0f);
    height = (f32)sScreenHeight;
    drawPictureScaled(sTipsArtSetMain, 0, (alpha << 24) | 0xFF0000 | 0xFFFF,
                -0.5f * width,
                0.5f * height,
                0.0f,
                width,
                height);
}

#pragma push
#pragma scheduling invalid_target
/* Format a stat type's display text into buf (at most bufSize bytes): look up the
 * value index for statTypeId in the current profile/stage/difficulty context and,
    * when found, write it with formatStatOptionValue; otherwise copy the
 * "---" fallback string, truncated to bufSize with the last byte NUL-ed. */
void getStatValueText(int statTypeId, unsigned char *buf, int bufSize) {
    char ch;
    int remaining;
    unsigned char *dst;
    char *src;
    int index;

    remaining = bufSize;
    dst = buf;
    index = getStatValueIndex(getCurrentIdentSlot(), statTypeId, s_stageIndex, s_difficultyType, -1);
    if ((unsigned int)((s32)index + 0x10000) != 0xFFFF) {
        formatStatOptionValue(statTypeId, index, dst, remaining);
        return;
    }
    src = gStatFallbackText;
    goto loop_body;
count_check:
    remaining -= 1;
    if (remaining > 0) {
        goto loop_body;
    }
    dst[-1] = 0;
    return;
loop_body:
    ch = *src;
    src += 1;
    *dst = ch;
    dst += 1;
    if (ch != 0) {
        goto count_check;
    }
}

extern int isWidescreenMode(void);
extern void drawTexturedQuad(int, int, float, float, float, float, float, float, float, float);
extern int sScreenHeight, s_difficultyType;
extern unsigned char s_eventIsTutorial;
extern float lbl_805604B8, lbl_805604F8, lbl_805604FC, lbl_80560500, lbl_80560504;
extern float lbl_80560508, lbl_8056050C, lbl_80560510, lbl_80560514, lbl_80560518;
extern float lbl_8056051C, lbl_80560520, lbl_80560524, lbl_80560528, lbl_8056052C;
extern float lbl_80560530, lbl_80560534, lbl_80560538, lbl_8056053C, lbl_80560540;
extern float lbl_80560544, lbl_80560548, lbl_8056054C, lbl_80560550;
extern void gameToScreenPosition(float, float, float *, float *, int);
extern void drawUiFrameAt(int, int, float, float, float);
extern void getTextWidth(int, int, float);
extern void Text_drawWordWrapped(int, int, int, int, int, float, float, float, float, float, float);
extern int getRecordEntryCount(void);
extern void writeTextNumber(void *, int, int);
extern void formatTime(void *, int, int, float);
extern void *getContestRecordEntry();
extern char *__AXGetStackHead(void);
extern int getStatTypeName(int);
extern signed char lbl_8055D671;
extern int lbl_802ED850[3];
extern int lbl_80558DA0;
#pragma processor 750
#pragma ppc_psq_save off
void fn_800209A0(int arg0, float arg1)
{
  int color2;
  int textId;
  int color;
  int colorTable[3];
  float f5;
  float t0;
  float t1;
  int n = 0x40;
  float f25;
  float f26;
  float f27;
  float f28;
  float f29;
  float outA;
  float outB;
  float outC;
  float outD;
  float g;
  float u;
  float v;
  int alpha;
  float f25b;
  float f26b;
  float f24;
  int i;
  int svals[3];
  void *res;
  char ch;
  char *base = s_tipsConfig;
  f5 = (isWidescreenMode() != 0) ? (lbl_80560500) : (lbl_805604B4);
  t1 = (f32) sScreenHeight;
  f27 = lbl_805604FC * t1;
  t0 = (f32) sScreenWidth;
  f25 = (lbl_805604F8 * t0) + f5;
  f28 = f27 - lbl_80560504;
  f26 = lbl_80560504 + f25;
  f29 = f28 - lbl_80560504;
  color = (((arg0 << 16) << 8) | 0xFF0000) | 0xFFFF;
  colorTable[0] = 0xff259327;
  colorTable[1] = 0xffb71b00;
  colorTable[2] = 0xff003fa8;
  color2 = colorTable[s_difficultyType];
  if (s_eventIsTutorial == 0)
  {
    color2 = 0;
  }
  drawTexturedQuad(sTipsTex2, color2, f25, f27, f26 - f25, f27 - f28, lbl_805604B4, lbl_805604B4, lbl_805604B8, lbl_805604B8);
  drawTexturedQuad(sTipsTex3, color2, f25, f28, f26 - f25, f28 - f29, lbl_805604B4, lbl_805604B4, (float) lbl_805604B8, lbl_805604B8);
  drawTexturedQuad(sTipsTex0, color, f25, f27, f26 - f25, f27 - f28, lbl_805604B4, lbl_805604B4, lbl_805604B8, lbl_805604B8);
  drawTexturedQuad(sTipsTex1, color, f25, f28, f26 - f25, f28 - f29, lbl_805604B4, lbl_805604B4, lbl_805604B8, lbl_805604B8);
  gameToScreenPosition(lbl_80560508, lbl_8056050C, &outA, &outB, 2);
  gameToScreenPosition(lbl_80560508, lbl_80560510, &outC, &outD, 2);
  drawTextLine(s_eventNameText, sTipsFontMain, color, 9, outA, outB, lbl_80560514, lbl_805604B4, lbl_805604B8);
  drawTextLine(s_eventSubtextId, sTipsFontMain, color, 9, outC, outD, lbl_80560518, lbl_805604B4, lbl_805604B8);
  if ((s_eventIsTutorial == 0) && (s_isNonExciteEvent != 0))
  {
    g = lbl_805604D8;
    if (arg1 < lbl_805604D8)
    {
      goto g1done;
    }
    g = lbl_805604B8;
    if (arg1 <= lbl_805604B8)
    {
      goto g1b;
    }
    goto g1done;
    g1b:
    u = lbl_805604DC * arg1;

    v = lbl_805604E0 * arg1;
    u = u * arg1;
    v = v * arg1;
    u = arg1 * u;
    g = lbl_805604B4;
    if (arg1 > lbl_805604B4)
    {
      g = v + u;
    }
    else
    {
      g = u - ((unsigned char) ((unsigned long) v));
    }
    g1done:
    alpha = ((arg0 * 0xC0) / 255) << 24;

    alpha |= 0xFF0000 | 0xFFFF;
    f25b = (lbl_805604FC * lbl_80560520) - lbl_80560524;
    f26b = (((f32) sScreenWidth) * (g * lbl_8056051C)) - lbl_80560528;
    drawUiFrameAt(alpha, sTipsArtSetAlt, f26b, f25b, lbl_8056052C);
    if (lbl_8055D671 == 0)
    {
      initLocalizedMessage(&lbl_8035BAF0, &base[0x1a8]);
      lbl_8055D671 = 1;
    }
    if (lbl_8035BAF0.f8 != cacheGeneration)
    {
      resolveLocalizedMessage();
    }
    getTextWidth(sTipsFontMain, lbl_8035BAF0.f4, lbl_805604B8);
    Text_drawWordWrapped(s_tipTextId, sTipsFontMain, -1, 0x11, 0, lbl_805604C8 + f26b, f25b - lbl_80560530, lbl_80560534, lbl_80560538, lbl_805604B4, lbl_805604B8);
  }
  if (((s_eventIsTutorial == 0) && ((((((s_isNonExciteEvent & 0xFF) & 0xFF) & 0xFF) & 0xFF) & 0xFF) == 0)) && (getRecordEntryCount() == 1))
  {
    g = lbl_805604D8;
    if (arg1 < lbl_805604D8)
    {
      goto g2done;
    }
    g = lbl_805604B8;
    if (arg1 > lbl_805604B8)
    {
      goto g2done;
    }
    u = lbl_805604DC * arg1;
    v = lbl_805604E0 * arg1;
    u = u * arg1;
    v = v * arg1;
    u = u * arg1;
    g = lbl_805604B4;
    if (arg1 > lbl_805604B4)
    {
      g = v + u;
    }
    else
      if (t0)
    {
      g = u - v;
    }
    else
    {
      g = u - v;
    }
    g2done:
    f24 = (((f32) sScreenHeight) * ((0, lbl_8056051C * g))) - lbl_8056053C;

    alpha = ((arg0 * 0xC0) / 255) << 24;
    alpha |= 0xFF0000 | 0xFFFF;
    drawUiFrameAt(alpha, sTipsArtSetAlt, f24, lbl_8056050C, lbl_80560540);
    svals[0] = lbl_802ED850[0];
    svals[1] = lbl_802ED850[1];
    svals[2] = lbl_802ED850[2];
    for (i = 0; i < 3; i++)
    {
      char buf[0x40] = {0};
      textId = (int) (&lbl_80558DA0);
      switch (svals[i])
      {
        case 0:
          textId = getStatTypeName(0x22205);
          getStatValueText(0x22205, (unsigned char *) buf, 0x40);
          break;

        case 1:
          textId = getStatTypeName(0x40901);
          getStatValueText(0x40901, (unsigned char *) buf, 0x40);
          break;

        case 2:
          textId = getStatTypeName(0x40902);
          getStatValueText(0x40902, (unsigned char *) buf, 0x40);
          break;

        case 3:
          textId = getStatTypeName(0x41206);
          getStatValueText(0x41206, (unsigned char *) buf, 0x40);
          break;

        case 4:
          textId = getStatTypeName(0x20507);
          getStatValueText(0x20507, (unsigned char *) buf, 0x40);
          break;

        case 5:
          buf[0] = 0;
          break;

        case 6:
          textId = getLocalizedText(&base[0x1b4]);
          writeTextNumber(buf, 0x40, s_overlayStats.f8);
          break;

        case 7:
          if (getRecordEntryCount() != 1)
        {
          if (arg1 || buf)
          {
            buf[0] = 0;
          }
          else
          {
            buf[0] = 0;
          }
        }
        else
        {
          textId = getLocalizedText(&base[((((((((0x1c4 & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu) & 0xFFu]);
          writeTextNumber(buf, 0x40, s_overlayStats.f4);
        }
          break;

        case 8:
          if (getRecordEntryCount() == 1)
        {
          textId = getLocalizedText(&base[0x1d4]);
          formatTime(buf, 0x40, 2, s_overlayStats.f0);
        }
        else
        {
          buf[0] = 0;
        }
          break;

        case 9:
          res = getContestRecordEntry(getCurrentIdentSlot(), s_stageIndex, s_difficultyType, 0);
        {
          char *d = buf;
          char *s;
          if ((res != 0) && (((*((int *) (((char *) res) + 8))) + 1) >= (0 + 1)))
          {
            s = __AXGetStackHead();
          }
          else
          {
            int n = 0x40;
            s = gStatFallbackText;
          }
          do
          {
            ch = *(s++);
            *(d++) = ch;
            if (ch == 0)
            {
              break;
            }
            n--;
          }
          while (n > 0);
          if ((n - 1) <= (0 - 1))
          {
            d[-1] = 0;
          }
        }
          textId = getLocalizedText(&base[0x1e8]);
          break;

        case 10:
          res = getContestRecordEntry(getCurrentIdentSlot(), s_stageIndex, s_difficultyType, 0);
          if ((res != 0) && ((*((int *) (((char *) res) + 4))) >= 0))
        {
          writeTextNumber(buf, 0x40, *((int *) (((char *) res) + 4)));
        }
        else
        {
          char *d = buf;
          char *s = gStatFallbackText;
          do
          {
            ch = *(s++);
            *(d++) = ch;
            if (ch == 0)
            {
              break;
            }
            n--;
          }
          while (n > 0);
          if (n <= 0)
          {
            d[-1] = 0;
          }
        }
          textId = getLocalizedText(&base[0x1fc]);
          break;

        default:
          buf[0] = lbl_805604B4 * 0;
          break;

      }

      {
        float f23;
        f23 = f27 - (f26 * (((f32) i) - f25));
        drawTextLine(textId, sTipsFontMain, color, 0x11, f29 + f24, f23, lbl_8056054C, lbl_805604B4, lbl_805604B8);
        if (svals[i] != 8)
        {
          drawTextLine((int) buf, sTipsFontMain, color, 0x12, (f28 + f24) - f29, f23, lbl_8056054C, lbl_805604B4, lbl_805604B8);
        }
        else
        {
          drawTextLine((int) buf, sTipsFontAlt, color, 0x12, lbl_805604C4 + ((f28 + f24) - f29), arg1 + f23, lbl_80560550, lbl_805604B4, arg1);
        }
      }
    }

  }
}
#pragma ppc_psq_save reset

#pragma pop

extern int computeOverlayFade(void);
extern int getOverlayFadeValue(void);
extern int isVolumeMenuOpen(void);
/* One of the module's lazily-created UI text objects.  initLocalizedMessage starts one
   from a "Page:Element" path, resolveLocalizedMessage resolves that path against the font
   set currently loaded (cacheGeneration) and records its id, so the object is
   resolved again whenever the game switches font.  gTipsLoadingText, the
   "Tips:LOADING" text drawn by drawTipsLoadingText, has the same layout. */
struct TipsTextObj {
    void *path;               /* +0 the "Page:Element" string it was built from */
    int text;                 /* +4 resolved text object, drawn by drawTextLine */
    unsigned int resolvedFor; /* +8 id of the font set +4 was resolved for */
};
extern struct TipsTextObj lbl_8035BAFC; /* the "ResultsOverlay:PRESS_TO_CONTINUE" prompt */
extern struct TipsTextObj lbl_8035BB08; /* the "ResultsOverlay:PRESS_FOR_OPTIONS" prompt */
extern char lbl_802FE374[], lbl_802FE398[]; /* those two prompts' "Page:Element" paths */

/* Where the two prompts sit under the tips box, in UI screen coordinates. */
#define PROMPT_LAYOUT      20          /* drawTextLine layout flags the prompts share */
#define PROMPT_LEFT_X      lbl_80560500 /* -107.0f: "PRESS_FOR_OPTIONS" */
#define PROMPT_RIGHT_X     lbl_8056055C /* +107.0f: "PRESS_TO_CONTINUE" */
#define PROMPT_Y           lbl_80560558 /* -190.0f, shared by both */
#define PROMPT_SCALE       lbl_805604B0 /* 0.7333333 */
#define ALPHA_OPAQUE       255          /* full alpha of the box / of the fade */
#define ALPHA_TO_UNIT      lbl_80560554 /* 255.0f: turns an 0..255 alpha into 0..1 */

/* What the globals updateResultsOverlay works on hold.  The game's symbols can't be
   renamed yet, so the rest of the file still uses the lbl_ names. */
#define OVERLAY_ACTIVE  lbl_8055D644 /* the tips/results overlay is being shown */
#define CONTINUE_MADE   lbl_8055D672 /* the "PRESS_TO_CONTINUE" text was built */
#define OPTIONS_MADE    lbl_8055D673 /* the "PRESS_FOR_OPTIONS" text was built */
#define UI_FONT         sTipsFontMain /* the "uifnt_o.gtx" font loadTipsOverlayResources opened */
#define FONT_SET        cacheGeneration /* id of the font set loaded right now */
extern unsigned char lbl_8055D672, lbl_8055D673;
extern float lbl_80560554, lbl_80560500, lbl_80560558, lbl_8056055C;
#pragma dont_inline on
int updateResultsOverlay(void) {
    /* Per-frame update of the results box shown over the tips panel.  Returns
       immediately while the overlay is inactive.  computeOverlayFade() drives
       the box's own fade-out (fully opaque for the first 300 ms, gone a second
       later); while it is up the loadback picture is drawn over the box
       (drawLoadbackPicture) and the box gets no fade of its own, otherwise the
       box follows the race's 0..255 overlay fade (getOverlayFadeValue), scaled to 0..1.
       Finally, when the volume menu is not open (isVolumeMenuOpen), the two
       "press a button" prompts are drawn under the box. */
    int fade;
    float boxAlpha;
    unsigned int fontSetId;
    if (!OVERLAY_ACTIVE) return 0;
    fade = computeOverlayFade();
    if (fade > 0) drawLoadbackPicture(fade);
    if (fade > 0) boxAlpha = lbl_805604B4; /* 0.0f */
    else boxAlpha = (float)getOverlayFadeValue() / ALPHA_TO_UNIT;
    fn_800209A0(ALPHA_OPAQUE, boxAlpha);
    if (isVolumeMenuOpen() == 0) {
        /* the two prompts are built once, the first time they are needed */
        if ((signed char)CONTINUE_MADE == 0) {
            initLocalizedMessage(&lbl_8035BAFC, &lbl_802FE374); /* "ResultsOverlay:PRESS_TO_CONTINUE" */
            CONTINUE_MADE = 1;
        }
        if ((signed char)OPTIONS_MADE == 0) {
            initLocalizedMessage(&lbl_8035BB08, &lbl_802FE398); /* "ResultsOverlay:PRESS_FOR_OPTIONS" */
            OPTIONS_MADE = 1;
        }
        /* re-resolve each text when the font set changed, then draw it */
        fontSetId = lbl_8035BB08.resolvedFor;
        if (fontSetId != FONT_SET) resolveLocalizedMessage(&lbl_8035BB08, fontSetId);
        drawTextLine(lbl_8035BB08.text, UI_FONT, -1 /* opaque white */, PROMPT_LAYOUT,
                    PROMPT_LEFT_X, PROMPT_Y, PROMPT_SCALE,
                    lbl_805604B4 /* 0.0f */, lbl_805604B8 /* 1.0f */);
        fontSetId = lbl_8035BAFC.resolvedFor;
        if (fontSetId != FONT_SET) resolveLocalizedMessage(&lbl_8035BAFC, fontSetId);
        drawTextLine(lbl_8035BAFC.text, UI_FONT, -1 /* opaque white */, PROMPT_LAYOUT,
                    PROMPT_RIGHT_X, PROMPT_Y, PROMPT_SCALE,
                    lbl_805604B4 /* 0.0f */, lbl_805604B8 /* 1.0f */);
    }
    return 1;
}
#pragma push
#pragma scheduling invalid_target
#pragma dont_inline on
/* Handles a global key press when the overlay is active and no blocking state is set. */ int handleGlobalKeyInput(int keyCode) {
    /* Handles specific key presses when enabled and no blocking state is active. */
    int isHandled;
    if (lbl_8055D644) {
        if (!lbl_8055D645 && !getOverlayFadeValue() && !getInputNibble()) {
            switch (keyCode) {
                case 0x58:
                    restartRaceFromTipsOverlay();
                    break;
                case 0x1B:
                    disableAudioHooks();
                    break;
            }
        }
        isHandled = 1;
    } else {
        isHandled = 0;
    }
    return isHandled;
}

#pragma cplusplus on
/* Set up the tips overlay for the current contest: event name and tutorial flag,
 * grade-table values, then a random tip that avoids repeating the previous one. */
extern "C" void setupTipsOverlay(const KArg *contest, int difficultyType) {
    class VObj {
    public:
        virtual void v00(); virtual unsigned char f0C(void *arg); virtual void v08(); virtual void v0C();
        virtual int f18(void *arg, int v);
        virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
        virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30();
        virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40();
        virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50();
        virtual int f5C(int arg);
    };
    char *config = s_tipsConfig;
    KArg *slot;
    int gradeInfo[6];
    int formatId, tipCount, scratch, value;
    /* Queue the overlay redraw and reset its fade timers. */
    s_pendingDspRequest = 1;
    startTipsOverlay();
    /* Event name, and the tutorial title when the event is a tutorial. */
    getEventEnvironName(getEveRecord(contest->f4) + 8);
    s_eventNameText = getEventDisplayName();
    value = getCurrentEventName(contest->f0);
    s_eventSubtextId = ((VObj *)contest->obj)->f18(config + 0x284, value);
    s_eventIsTutorial = ((VObj *)contest->obj)->f0C(config + 0x294);
    if (s_eventIsTutorial != 0) {
        s_eventNameText = getLocalizedText(config + 0x2A0);
    }
    {
        int stageIndex = contest->f0;
        formatId = contest->f8;
        s_difficultyType = difficultyType;
        s_stageIndex = stageIndex;
        s_isNonExciteEvent = (formatId != 0x180302);
        slot = getContestSlotEntry(stageIndex);
    }
    /* Grade-table values for the contest slot and difficulty. */
    getEveRecord(slot->f4);
    s_overlayStats.f8 = slot->fC;
    value = ((VObj *)slot->obj)->f5C(getDifficultyProperty(config + 0x2B4, s_difficultyType, s_stageIndex));
    if (value != 0) {
        readGradeInfo(gradeInfo, value);
        scratch = getRankOverride();
        if (scratch == -1) {
            scratch = gradeInfo[5];
        }
        s_overlayStats.f4 = getArrayElement(gradeInfo, scratch);
    }
    s_overlayStats.f0 = getDifficultyValue(s_stageIndex, difficultyType);
    /* Count the tip messages that exist for this format, then pick one at
     * random, avoiding an immediate repeat of the last tip. */
    tipCount = 0;
    for (;;) {
        formatTipMessage(tipCount, formatId, s_tipTextBuffer, 0x40);
        if (lookupMessageId(s_tipTextBuffer) == 0) break;
        tipCount++;
    }
    if (tipCount == 0) tipCount = 1;
    scratch = 0;
    do {
        value = randomInt(1, tipCount);
        if (value != s_lastTipIndex) break;
        scratch++;
    } while (scratch < 10);
    s_lastTipIndex = value;
    formatTipMessage(value, formatId, s_tipTextBuffer, 0x40);
    s_tipTextId = getLocalizedText(s_tipTextBuffer);
}
#pragma cplusplus off
/* Hide the tips/results overlay: clear the on-screen flag and any pending pause
   (thin wrapper over resetTipsOverlayState). */
void hideTipsResultsOverlay(void) {
    resetTipsOverlayState();
}

/* Audio-DSP pending request case 1: redraw the loading/tips overlay (opaque white art, overlay message pass, then the "Tips:LOADING" text). */ void redrawTipsLoadingOverlay(void) {
    /* Audio-DSP case 1: redraw the loading/tips overlay — opaque white art, the overlay effect/message pass, then the "Tips:LOADING" text. */
    drawLoadbackPicture(0xFF);
    fn_800209A0(0xFF, lbl_805604B4);
    drawTipsLoadingText(-1);
}

/* Audio-DSP init callback: queue request kind 2, serviced by soundRunPendingRequest. */
void __AXDSPInitCallback_800216B8(void) {
    #define audioDspRequest s_pendingDspRequest
    audioDspRequest = 2;
    #undef audioDspRequest
}

/* Empty counterpart of __AXDSPInitCallback_800216B8 (which queues tips-overlay
 * audio-DSP request 2): drawBlackScreenContext calls it once that request has been drawn
 * and finalized, and the request needs no clean-up, so it does nothing. */
void noopTipsOverlayDspCleanup(void) {
    /* Empty counterpart of __AXDSPInitCallback_800216B8 (which queues tips-overlay
     * audio-DSP request 2): drawBlackScreenContext calls it once that request has been
     * drawn and finalized, and the request needs no clean-up, so it does nothing. */
}

#pragma push
#pragma inline_depth 0
void redrawLoadingTextOverlay(void) {
    /* Audio-DSP request case 2: redraw the "Tips:LOADING" overlay with default color (-1). */
    drawTipsLoadingText(-1);
}
extern int s_stageIndex, s_difficultyType;
extern char *gStatFallbackText;
extern int getCurrentIdentSlot(void);
extern int getStatValueIndex(int, int, int, int, int);
extern void formatStatOptionValue(int, int, unsigned char *, int);
#pragma dont_inline on
/* True while the tips/results overlay is being shown and is not paused. */
/* True while the tips overlay is being shown and not paused. */ int isTipsOverlayShown(void) {
    int active = 0;
    if (OVERLAY_ON) {
        if (!OVERLAY_PAUSED) active = 1;
    }
    return active;
}
/* Returns whether the tips/results overlay is currently being shown. */
/* Return whether the tips/results overlay is currently being shown (lbl_8055D644). */ unsigned char isTipsOverlayActive(void) {
    return OVERLAY_ON;
}

/* Nonzero while the tips/results overlay is up and its fade-out (computeOverlayFade) has not finished */ int isTipsOverlayFadePending(void) {
    /* Nonzero while the results/tips overlay is up and its fade-out (computeOverlayFade) has not finished. */
    if (OVERLAY_ACTIVE != 0)
        return computeOverlayFade() > 0;
    return 0;
}

#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
int soundRunPendingRequest(void) {
    /* If an audio DSP request is pending, process it (state 2/1 run their handlers), finalize, and report handled. */
    extern void fn_80230B38_0(void);
    char buffer[0x38];

    if (s_pendingDspRequest != 0) {
        initDefaultViewMatrix(buffer);
        beginUIFrame(buffer);
        switch (s_pendingDspRequest) {
        case 2:
            redrawLoadingTextOverlay();
            break;
        case 1:
            redrawTipsLoadingOverlay();
            break;
        }
        {
            void (*finalize)(void) = (void (*)(void))finalizeRenderShutdown;
            finalize();
        }
        return 1;
    }
    return 0;
}
#pragma pop
/* Return 1 when the tips overlay may advance: no camera zoom running and overlay hidden or paused. */ int isReadyForNextTip(void) {
    int ready;
    /* Ready to advance the tips overlay only when no camera zoom is running and
       the overlay is either hidden or paused. */
    if (TIPS_ZOOM_ACTIVE != 0)
        return 0;
    ready = 0;
    if (OVERLAY_ON == 0 || OVERLAY_PAUSED != 0)
        ready = 1;
    return ready;
}

extern float lbl_80560560, lbl_80560564, lbl_805604B8, lbl_805604B4, lbl_80560568, lbl_80560554, lbl_805604FC;
extern int KERNEL_GetTimeMs(void);
extern void drawLoadbackPicture(int);
void updateTipsOverlayFade(void) {
    /* Fade the tips/results overlay out: for 500 ms after it appeared nothing happens,
       then over the next second the backdrop picture and the overlay text are redrawn
       with an alpha falling from 255 to 0; 1500 ms in, the overlay stops drawing. */
    float alphaValue;
    float roundedAlpha;
    float progress;
    int elapsed;
    int alpha;

    if (gTipsZoomActive != 0) {
        elapsed = KERNEL_GetTimeMs() - gTipsOverlayStartTimeMs;
        if (elapsed < 0x5DC) {
            progress = lbl_805604B8;            /* 1.0f */
            progress = progress < ((float)elapsed - lbl_80560560) / lbl_80560564
                ? progress
                : ((float)elapsed - lbl_80560560) / lbl_80560564;  /* (elapsed - 500) / 1000 */
            progress = progress > lbl_805604B4 ? progress : lbl_805604B4;  /* clamp to 0..1 */
            alphaValue = lbl_80560554 + (progress * lbl_80560568);        /* 255 + progress * -255 */
            if (alphaValue < lbl_805604B4) {
                roundedAlpha = alphaValue - lbl_805604FC;    /* round to nearest: 0.5f */
            } else {
                roundedAlpha = lbl_805604FC + alphaValue;
            }
            alpha = (int)roundedAlpha;
            if (alpha > 0) {
                drawLoadbackPicture(alpha);
                fn_800209A0(alpha, lbl_805604B4);
            }
        } else {
            gTipsZoomActive = 0;
        }
    }
}

void initOverlayConfig(void) {
    /* Initialize the tips/results overlay config (original name InitOverlayConfig). */
    loadTipsOverlayResources();
}

/* Tear down the tips/results overlay: clear its state and free its texture and UI handles. */
void shutdownTipsOverlay(void) {
    releaseTipsOverlayResources();
}
void drawTipsLoadingText(int color) {
    /* Lazily initialize the "Tips:LOADING" text object, re-resolve it if the font set changed, then draw it. */
    if ((char)gLoadingTextMade == 0) {
        initLocalizedMessage(&gTipsLoadingText, &gLoadingTextPath);
        gLoadingTextMade = 1;
    }
    if (gTipsLoadingText.resolvedFor != cacheGeneration) {
        resolveLocalizedMessage(&gTipsLoadingText);
    }
    drawTextLine(gTipsLoadingText.text, sTipsFontMain /* UI_FONT */, color, 0x12, lbl_805604A8 /* 230.0f */, lbl_805604AC /* -194.0f */, lbl_805604B0 /* 0.7333333f */, lbl_805604B4 /* 0.0f */, lbl_805604B8 /* 1.0f */);
}
