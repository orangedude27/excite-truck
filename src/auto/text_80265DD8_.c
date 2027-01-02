#include "game/physcam.h"

extern char lbl_80499080[];
typedef struct { int w[0x8A]; } Rec_80269BB0;
typedef struct {
    int w0, w4; float f8, fc;
    int w10, w14, w18, w1c, w20, w24, w28, w2c, w30, w34, w38, w3c, w40, w44, w48, w4c;
    int w50, w54, w58, w5c, w60, w64, w68, w6c, w70, w74, w78;
    int w7c, w80, w84, w88, w8c, w90, w94, w98, w9c, wa0, wa4, wa8, wac, wb0, wb4, wb8;
    float fbc;
    int wc0, wc4, wc8, wcc, wd0, wd4, wd8, wdc, we0;
    int we4, we8, wec, wf0, wf4, wf8, wfc, w100, w104, w108, w10c, w110, w114, w118, w11c;
    int w120, w124, w128, w12c, w130, w134;
    unsigned char b138, b139;
    float f13c;
    int w140, w144, w148, w14c, w150;
    float f154, f158, f15c;
    int w160, w164, w168;
    float f16c, f170, f174;
    int w178, w17c;
    float f180, f184, pad188, f18c, f190, f194, f198, f19c, f1a0;
    int w1a4, w1a8, w1ac, w1b0, w1b4, w1b8, w1bc, w1c0, w1c4, w1c8, w1cc, w1d0;
    float f1d4;
    int w1d8, w1dc, w1e0, w1e4, w1e8;
    short h1ec;
    float f1f0, f1f4;
    int w1f8, w1fc, w200, w204, w208, w20c, w210, w214, w218, w21c, w220, w224;
} Rec2_80269BB0;
#define COPYF(f) r.f = p->f
extern void placeCameraMode2Thunk(void *);
extern void placeCameraMode0(void *);
extern void setupCameraForMode(int, void *);
extern void placeCameraMode2(void *);
extern void Abend_Log(const char *, ...);
extern char lbl_803468F8[];
typedef struct { float x, y, z; } V3_80267EF8;
typedef struct { V3_80267EF8 r[4]; } M34_80267EF8;
typedef struct { float m[9]; } R9_80267EF8;
typedef struct { float m[9]; V3_80267EF8 pos; } MP_80267EF8;

/* One point of the random path NoisePoints_Randomize refills with random values: where it
 * goes and how long the move on to the next point takes.  NOISE_POINT_COUNT of
 * them form the ring every camera's walk below steps through. */
typedef struct NoisePoint {
    /* 0x0 */ float x;
    /* 0x4 */ float y;
    /* 0x8 */ int duration;
} NoisePoint;

/* Cursor on that ring, one per Camera at +0x160: the point in reach, the time
 * spent past it, the clock the last update saw, the easing weight of the step
 * and the point interpolated along it. */
typedef struct NoiseWalk {
    /* 0x00 */ int index;
    /* 0x04 */ int elapsed;
    /* 0x08 */ int lastTime;
    /* 0x0C */ float weight;
    /* 0x10 */ float x;
    /* 0x14 */ float y;
} NoiseWalk;

#define NOISE_POINT_COUNT 100                  /* points in the ring */
#define sNoisePoints      ((NoisePoint *)lbl_804999A0) /* the ring itself */

/* One camera of the game's four-camera array.  The module keeps the
 * transform it used last frame next to the one it just built so
 * fn_802678E8 can blend between the two, and hands the result to the
 * renderer as rotation + position + field of view.  Fields no matched
 * function has named yet keep their raw w/f names. */
typedef struct Camera {
    int index;                    /* 0x000: which record this is (0..3) */
    int command;                  /* 0x004: request for the mode handler (0x15 from computeCameraTransformForMode) */
    float f008, f00C;             /* 0x008 */
    int mode;                     /* 0x010: camera mode in use, 0..0x21 (10 = nothing yet) */
    int wantedMode;               /* 0x014: mode asked for; out-of-range falls back to 4 */
    int w018;                     /* 0x018 */
    int w01C;                     /* 0x01C: passed through to the renderer's frame */
    int subject;                  /* 0x020: index of the object the camera follows */
    int wantedSubject;            /* 0x024 */
    V3_80267EF8 up;               /* 0x028: up vector, (0,1,0) */
    V3_80267EF8 v034;             /* 0x034 */
    V3_80267EF8 v040;             /* 0x040 */
    int w04C[3];                  /* 0x04C */
    MP_80267EF8 transform;        /* 0x058: rotation + position in use */
    MP_80267EF8 prevTransform;    /* 0x088: the same, as of the last scene change */
    int scene;                    /* 0x0B8: scene stamp prevTransform belongs to */
    float fov;                    /* 0x0BC: field of view */
    MP_80267EF8 xform0C0;         /* 0x0C0: second transform (placeCameraMode18 builds it from the track) */
    MP_80267EF8 xform0F0;         /* 0x0F0: third transform */
    float v120[6];                /* 0x120: two points handed to setSoundManagerSlotData */
    unsigned char reset;          /* 0x138: 1 = just (re)set; the next frame takes it whole */
    unsigned char b139;           /* 0x139: second one-shot flag, cleared with reset */
    float f13C;                   /* 0x13C: shake amount, 0.03 * followed truck speed clamped to 1 */
    void *subjectObject;          /* 0x140: the followed object, looked up from subject */
    int w144;                     /* 0x144 */
    int w148;                     /* 0x148 */
    int w14C;                     /* 0x14C */
    int w150;                     /* 0x150 */
    float volume;                 /* 0x154: sound level this camera may ask for */
    float startTime;              /* 0x158: time that level was last raised */
    float f15C;                   /* 0x15C */
    NoiseWalk pathWalk;           /* 0x160: random-path cursor (NoiseWalk_Reset/NoiseWalk_Advance) */
    int w178[2];                  /* 0x178: spline cursor (SplineCursor_Reset) */
    float f180[2];                /* 0x180 */
    int pad188;                   /* 0x188 */
    float f18C[6];                /* 0x18C */
    float viewMatrix[12];         /* 0x1A4: 4x3 view matrix handed in by Camera_SetViewMatrix */
    float angle;                  /* 0x1D4: view angle that goes with it */
    int w1D8[5];                  /* 0x1D8 */
    short h1EC;                   /* 0x1EC */
    short pad1EE;                 /* 0x1EE */
    float f1F0[2];                /* 0x1F0: crash-sound ramp bottom (+0) and limit (+4) */
    int w1F8[12];                 /* 0x1F8: transform snapshot taken on subject reset */
} Camera;                        /* 0x228 bytes */

#define CAMERA_COUNT      4
#define CAMERA_SIZE       0x228
#define CAMERA_MODE_NONE  10      /* nothing chosen yet */
#define sCameras          lbl_80499080 /* Camera[CAMERA_COUNT] */
/* Eight countdown timers, one per camera slot: ticked down to zero every frame
 * by fn_802678E8, restarted to HALF_SECOND by Camera_SetTimerToHalf and read back through
 * the bounds-checked Camera_GetTimer.  Camera_ResetSlots clears them all to 0.0f. */
#define sCameraTimers     lbl_80499980
#define FLOAT_ZERO        lbl_80563C20 /* 0.0f */
#define FLOAT_ONE         lbl_80563C2C /* 1.0f */
#define CAMERA_VIEW_ANGLE lbl_80563C54 /* 1.1781f = 3*pi/8, the default view angle */
#define STR_CRASH_VOL     lbl_803467D0 /* "crash_vol" */
#define STR_CHEER3_SFX    lbl_803467DC /* "cheer3.sfx" */
#define sCrashVolume      lbl_8055F494 /* volume slot of STR_CRASH_VOL */
#define sCheerSound       lbl_8055F490 /* sound object of STR_CHEER3_SFX */
#define sound_volume_open allocMixerVolumeHandle  /* name -> {float volume; int name} slot */
#define sound_volume_set  setSoundGroupVolume  /* slot, level (clamped to 0..1) */
#define sound_object_create createSoundObject /* name, arg -> 0x70-byte sound object */
#define callback_install  Event_RegisterHandler  /* fn, category -> first free of 4 slots */

/* The replay spin Camera_updateReplaySpin runs on the chase/replay cameras: one full turn
 * about the camera's up axis over SPIN_DURATION seconds, with the crash level
 * dipping into a crowd cheer over the same clock. */
#define MS_TO_SEC         lbl_80563C80 /* 0.001f: KERNEL_GetTimeMs's ms -> seconds */
#define FLOAT_MINUS_ONE   lbl_80563C28 /* -1.0f */
#define FLOAT_MINUS_TWO   lbl_80563C30 /* -2.0f */
#define FLOAT_THREE       lbl_80563C34 /* 3.0f */
#define DEG_TO_RAD        lbl_80563C24 /* pi/180 */
#define DEG_FULL_TURN     lbl_80563C88 /* 360.0f */
#define HALF_SECOND       lbl_80563C6C /* 0.5f: the sound ramp in/out */
#define SPIN_DURATION     lbl_80563C34 /* 3.0f: how long the turn takes */
#define SPIN_RAMP_BACK    lbl_80563C84 /* 2.5f: when the levels ramp back */
#define SPIN_IDLE         lbl_80563C64 /* -1000.0f: no spin started */
#define sSpinActive       lbl_8055F488 /* 1 while Camera_updateReplaySpin is turning a camera */
#define sSpinStartTime    lbl_8055F48C /* seconds (MS_TO_SEC clock) it started at */

/* The "Sound" object sound_object_create builds (0x70 bytes).  The mixer only
 * re-reads the volume at +8 once the dirty flag at +0x4d has been set. */
typedef struct SoundObj {
    void *vtable;                /* 0x00 */
    int w004;                    /* 0x04 */
    float volume;                /* 0x08 */
    char gap00C[0x41];
    unsigned char volumeChanged; /* 0x4d */
} SoundObj;
extern float lbl_80563C80, lbl_80563C84, lbl_80563C88, lbl_80563C64;
extern float lbl_8055F48C;
extern int KERNEL_GetTimeMs(void);
extern void setSoundGroupVolume(int, float);
extern int Sound_isActive(void);
extern void Sound_start(void);
extern void setRotationFromEuler(void *, void *);
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern int pendingTrackDeltas[];
extern double lbl_80563C38;
extern int lbl_8055C4B4;
extern int lbl_8055C4B8;
extern float lbl_8055C4BC;
extern float lbl_80563C30;
extern void initLineSampler(void *, int, int);
extern float aiCountToDistance(float);
extern void samplePathAtDistance(int *, void *, float);
extern float lbl_80563C28;
extern float lbl_80563C9C;
extern char sMode20Transform[];
extern void freeNewArrayBlock(void);
extern void destroySubobject(void *, int);
extern void buildPathFrameTransform(void *, int, float, float);

extern char lbl_8055F488;
extern float cameraScaleMultiplier;
extern float lbl_80499980[8];
extern float lbl_80563C6C;
extern float lbl_80563C20;
typedef struct { int w[12]; } W12_802693F4;
void updateCameraPerFrame();
extern void NoiseWalk_Reset(void*);
extern float lbl_80563C24;
extern float lbl_80563C44;
extern float lbl_80563C48;
extern float lbl_80563C2C;
extern float lbl_80563C34;
extern float FLOAT_MINUS_TWO_POINT_FIVE;
extern float FLOAT_EIGHT_TENTHS;
extern float lbl_80563C98;
extern char sMode19Transform[];
extern float lbl_8055C4E0;
extern float lbl_8055C4E4;
extern int lbl_8055C4E8;
extern int lbl_8055C4EC;
extern int lbl_804999A0[];
extern float randFloatInRange(int, float, float);
extern int randomIntInRange(int, int, int);
extern float PSVECMag(void*);
extern float dotProduct3(float,float,float,float,float,float);
extern float lbl_8055C4CC, lbl_8055C4D0, lbl_8055C4D4, lbl_8055C4D8, lbl_8055C4DC, lbl_8055F49C;
extern unsigned char lbl_8055C4C8, lbl_8055F498;
extern float lbl_80563C40;
extern double cos(float);
extern double sin(float);
extern float PSVECSquareDistance(void *, void *);
typedef struct { float *p; float f; } Res_80266388;
extern void samplePathAtPoint(Res_80266388 *, void *, void *);
extern void *getDeitySlot(int);
typedef double (*DblFn_80266388)(int, float, float);
void getRealCarRecordCountAlias(void);
extern void fn_80274F74(void);
extern int isPhysicsReady(void);
struct VObj_80266388;
typedef struct VTab_80266388 {
    void *pad[6];
    void *(*m18)(struct VObj_80266388 *);
    void *pad2[1];
    void *(*m20)(struct VObj_80266388 *);
} VTab_80266388;
typedef struct VObj_80266388 { VTab_80266388 *vt; } VObj_80266388;
static inline void fn_80266388_multiply(float *out, const float *a, const float *b) {
 float t0,t1,t2,t3,t4,t5,t6,t7,t8;
 if (out == a || out == b) {
 t0 = dotProduct3(b[0], a[0], b[3], a[1], b[6], a[2]);
 t3 = dotProduct3(b[0], a[3], b[3], a[4], b[6], a[5]);
 t6 = dotProduct3(b[0], a[6], b[3], a[7], b[6], a[8]);
 t1 = dotProduct3(b[1], a[0], b[4], a[1], b[7], a[2]);
 t4 = dotProduct3(b[1], a[3], b[4], a[4], b[7], a[5]);
 t7 = dotProduct3(b[1], a[6], b[4], a[7], b[7], a[8]);
 t2 = dotProduct3(b[2], a[0], b[5], a[1], b[8], a[2]);
 t5 = dotProduct3(b[2], a[3], b[5], a[4], b[8], a[5]);
 t8 = dotProduct3(b[2], a[6], b[5], a[7], b[8], a[8]);
 out[0] = t0; out[3] = t3; out[6] = t6;
 out[1] = t1; out[4] = t4; out[7] = t7;
 out[2] = t2; out[5] = t5; out[8] = t8;
 } else {
 out[0] = dotProduct3(b[0], a[0], b[3], a[1], b[6], a[2]);
 out[3] = dotProduct3(b[0], a[3], b[3], a[4], b[6], a[5]);
 out[6] = dotProduct3(b[0], a[6], b[3], a[7], b[6], a[8]);
 out[1] = dotProduct3(b[1], a[0], b[4], a[1], b[7], a[2]);
 out[4] = dotProduct3(b[1], a[3], b[4], a[4], b[7], a[5]);
 out[7] = dotProduct3(b[1], a[6], b[4], a[7], b[7], a[8]);
 out[2] = dotProduct3(b[2], a[0], b[5], a[1], b[8], a[2]);
 out[5] = dotProduct3(b[2], a[3], b[5], a[4], b[8], a[5]);
  out[8] = dotProduct3(b[2], a[6], b[5], a[7], b[8], a[8]);
 }
 }
  /* Zero a state block via NoiseWalk_Reset and return its pointer (camera block initializer). */
void* Camera_InitBlock(void* block) {
    NoiseWalk_Reset(block);
    return block;
}

#pragma dont_inline on
/* Reset a camera NoiseWalk path cursor: index/elapsed/time = 0, weight/x/y = 0.0f. */
void NoiseWalk_Reset(void* path) {
    float zero = lbl_80563C20;
    *(int*)((char*)path + 0) = 0;
    *(float*)((char*)path + 0x14) = zero;
    *(float*)((char*)path + 0x10) = zero;
    *(float*)((char*)path + 0xC) = zero;
    *(int*)((char*)path + 4) = 0;
    *(int*)((char*)path + 8) = 0;
}
#pragma dont_inline reset

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void NoisePoints_Randomize(void) {
    // Refill the camera noise-point ring with random positions (converted from degrees) and move durations.
    float degreesToRadians = 0.017453292519943295f;
    NoisePoint *point = sNoisePoints;
    int count = 0;
    do {
        point->x = degreesToRadians * randFloatInRange(6, -lbl_8055C4E0, lbl_8055C4E0);
        point->y = degreesToRadians * randFloatInRange(6, -lbl_8055C4E4, lbl_8055C4E4);
        {
            int duration = randomIntInRange(6, lbl_8055C4E8, lbl_8055C4EC);
            count++;
            point->duration = duration;
        }
        point++;
    } while (count < NOISE_POINT_COUNT);
}
#pragma pop

#pragma scheduling invalid_target
/* Advances a camera's random-path cursor by the time since the last call and
 * leaves the point it lands on in path->x and path->y.  Time spent past the
 * current point's duration steps the walk on to the next point of the ring, and
 * the step from it to the next is eased by the smoothstep 3*t*t - 2*t*t*t of
 * their fraction (odd about zero, so a negative fraction - time having run
 * backwards - leans back towards the previous point).  A non-zero paused only
 * re-syncs the clock, so time spent paused never moves the walk. */
void NoiseWalk_Advance(NoiseWalk *path, int time, int paused) {
    volatile NoiseWalk *walk = (volatile NoiseWalk *)path; /* re-read each pass */
    int index;
    int elapsed;
    int duration;
    int nextIndex;
    int updatedElapsed;
    float ratio;
    float weight;
    NoisePoint *current;
    NoisePoint *next;
    float cube;   /* -2 * ratio, then -2 * ratio * ratio */
    float square; /* 3 * ratio, then 3 * ratio * ratio */
    float cubic;  /* ratio * cube */
    if (paused != 0) {
        path->lastTime = time;
        return;
    }
    path->elapsed = path->elapsed + (time - path->lastTime);
    path->lastTime = time;
    goto check;
advance:
    index = walk->index;
    elapsed = walk->elapsed;
    nextIndex = (index + 1) % NOISE_POINT_COUNT;
    updatedElapsed = elapsed - duration;
    walk->elapsed = updatedElapsed;
    walk->index = nextIndex;
check:
    index = walk->index;
    elapsed = walk->elapsed;
    duration = sNoisePoints[index].duration;
    if (elapsed > duration) {
        goto advance;
    }
    ratio = (float)elapsed / (float)duration;
    if (ratio < FLOAT_MINUS_ONE) {
        weight = FLOAT_MINUS_ONE;
        goto weight_done;
    }
    if (ratio > FLOAT_ONE) {
        weight = FLOAT_ONE;
    } else if (ratio > FLOAT_ZERO) {
        cube = FLOAT_MINUS_TWO * ratio;
        square = FLOAT_THREE * ratio;
        cube *= ratio;
        square *= ratio;
        cubic = ratio * cube;
        weight = cubic + square;
    } else {
        cube = FLOAT_MINUS_TWO * ratio;
        square = FLOAT_THREE * ratio;
        cube *= ratio;
        square *= ratio;
        cubic = ratio * cube;
        weight = cubic - square;
    }
weight_done:
    path->weight = weight;
    index = walk->index;
    nextIndex = (index + 1) % NOISE_POINT_COUNT;
    current = &sNoisePoints[index];
    next = &sNoisePoints[nextIndex];
    path->x = current->x + (float)(double)weight * (next->x - current->x);
    path->y = current->y + (float)(double)weight * (next->y - current->y);
}
#pragma scheduling 603
void fn_80266070(void *arg0, void *arg1, void *arg2, void *arg3) {
    float scaled[3];
    float mag;
    float f;
    float y;
    float xOut;
    float yOut;
    float zOut;
    float *out = (float *)arg1;
    float *base = (float *)arg2;
    float scale = *(float *)((char *)arg0 + 0x10);
    scaled[0] = *(float *)((char *)arg3 + 0) * scale;
    scaled[1] = *(float *)((char *)arg3 + 4) * scale;
    scaled[2] = *(float *)((char *)arg3 + 8) * scale;
    mag = PSVECMag(arg3);
    f = *(float *)((char *)arg0 + 0x14) * mag;
    y = scaled[1] + f;
    xOut = base[0] + scaled[0];
    yOut = base[1] + y;
    zOut = base[2] + scaled[2];
    out[0] = xOut;
    out[1] = yOut;
    out[2] = zOut;
    scaled[1] = y;
}
extern float lbl_8055C4C0;
extern float lbl_80563C2C;
extern float lbl_8055C4C4;
extern int sScreenWidth;
extern int sScreenHeight;
void SplineCursor_Reset(void *arg0);
int getActiveRacerCount(void);
float PSQUATMultiply(float *arg0, int arg1);
/* Initialize the camera spline cursor at cursor and return the same pointer. */
void *Camera_InitSplineCursor(void *cursor) {
    SplineCursor_Reset(cursor);
    return cursor;
}

#pragma scheduling invalid_target
void SplineCursor_Reset(void *cursor) {
    /* Initialize a camera spline cursor: clear both indices, set the value at +8 from lbl_8055C4C0 (130.0), and set the scale at +0xC to 1.0. */
    float scale;
    float limit;
    *(int *)((char *)cursor + 4) = 0;
    scale = 1.0f;
    *(int *)((char *)cursor + 0) = 0;
    limit = lbl_8055C4C0;
    *(float *)((char *)cursor + 8) = limit;
    *(float *)((char *)cursor + 0xC) = scale;
}
/* Advance a camera spline cursor: optionally reset its value and scale from the
 * new time value, accumulate the time delta into its accumulator, then evaluate
 * a clamped cubic curve into the eased output at +0xC. */
void SplineCursor_Advance(void *cursor, int timeValue, int hardReset, int resetScaleFlag, float scaleFactor)
{
  float norm;
  float output;
  char *cursorPtr;
  float curveX;
  float scaled;
  long oldAccum;
  int newAccum;
  float rangeMax;
  float accumFloat;
  float rangeMin;
  float phase;
  if (resetScaleFlag != 0)
  {
    register float reset_scale;
    register float reset_limit;
    *((int *) (((char *) cursor) + 0)) = timeValue;
    *((int *) (((char *) cursor) + 4)) = 0;
    reset_scale = lbl_8055C4BC;
    reset_limit = lbl_8055C4C0;
    scaled = reset_scale * scaleFactor;
    scaled = (scaled < reset_limit) ? (scaled) : (reset_limit);
    *((float *) (((char *) cursor) + 8)) = scaled;
  }
  if (hardReset != 0)
  {
    *((int *) (((char *) cursor) + 0)) = timeValue;
    return;
  }
  newAccum = *((int *) (((char *) cursor) + 0));
  oldAccum = *((int *) (((char *) cursor) + 4));
  newAccum = timeValue - newAccum;
  cursorPtr = ((char *) cursor) + 0;
  *((int *) cursorPtr) = timeValue;
  newAccum = oldAccum + newAccum;
  *((int *) (((char *) cursor) + 4)) = newAccum;
  accumFloat = (float) newAccum;
  rangeMax = (float) lbl_8055C4B8;
  rangeMin = (float) lbl_8055C4B4;
  norm = (accumFloat - rangeMin) / (rangeMax - rangeMin);
  phase = 1.0f;
  phase = (phase < norm) ? (phase) : (norm);
  phase = (phase > lbl_80563C20) ? (phase) : (lbl_80563C20);
  output = lbl_80563C28;
  curveX = lbl_80563C20 + (phase * lbl_80563C2C);
  if (curveX < output)
  {
    phase = lbl_80563C2C;
  }
  else
    if (curveX > lbl_80563C2C)
  {
    output = lbl_80563C2C;
  }
  else
    if (curveX > lbl_80563C20)
    {
      float p = lbl_80563C30 * curveX;
      p *= curveX;
      output = curveX * p + ((3.0f * curveX) * curveX);
    }
  else
  {
    float p = lbl_80563C30 * curveX;
    p *= curveX;
    output = curveX * p - ((3.0f * curveX) * curveX);
  }
  *((float *) (((char *) cursor) + 0xC)) = output;
}

/* Offset a camera point along a direction by weight * (distance - 30.0): compute the distance from basePoint to the other point via PSQUATMultiply, scale the excess over lbl_8055C4C4 (30.0f) by cfg[3], and add direction*factor to basePoint. */ void adjustCameraPositionAlongDirection(float *cfg, float *out, float *base, float *dir, int otherPoint) {
    float excess;
    float cfgWeight;
    float offset;
    float x;
    float y;
    float z;

    /* Compute outPoint = basePoint + direction * (params[3] * (PSQUATMultiply(basePoint, count) - 30.0)). */
    excess = PSQUATMultiply(base, otherPoint) - lbl_8055C4C4;
    cfgWeight = cfg[3];
    excess = excess - lbl_80563C20;
    offset = lbl_80563C20 + cfgWeight * excess;
    x = base[0] + dir[0] * offset;
    y = base[1] + dir[1] * offset;
    z = base[2] + dir[2] * offset;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_80266388(int unused, int mode, float *matrix, void *pos, void *owner) {
    typedef struct { float *p; float f; int pad; } Res12_80266388;
    typedef float (*FltFn_80266388)(int, float, float);
    float *opos;
    void *cam;
    char *sel;
    int i, count;
    char *o;
    float zero, base, s1, s2, ka, kb, d, t, u, a, b, best, ac, bc;
    float rot[9];
    Res12_80266388 r;
    Res12_80266388 r2;
    volatile float w[3];
    float v[3];
    float p2[2];
    float q[2];
    float t9, t11, tq0, tq2;
    if (mode == 0) {
        VObj_80266388 *camobj = *(VObj_80266388 **)((char *)owner + 0x270);
        float temp;
        cam = camobj->vt->m18(camobj);
        temp = matrix[11];
        t11 = temp; t9 = matrix[9];
        p2[0] = t9; p2[1] = t11;
        samplePathAtPoint((Res_80266388 *)&r, cam, p2);
        base = lbl_8055C4CC + (r.p[7] + r.p[6] * r.f);
        count = ((int (*)(void))getRealCarRecordCountAlias)();
        best = lbl_8055F49C;
        zero = lbl_80563C20;
        sel = 0;
        for (i = 0; i < count; i++) {
            VObj_80266388 *ob = (VObj_80266388 *)getDeitySlot(i);
            o = (char *)ob->vt->m20(ob);
            opos = (float *)(o + 0x60);
            tq2 = opos[2]; tq0 = opos[0];
            q[0] = tq0; q[1] = tq2;
            samplePathAtPoint((Res_80266388 *)&r2, cam, q);
            d = (r2.p[7] + r2.p[6] * r2.f) - base;
            if (d < zero) {
                void *c4 = *(void **)((char *)cam + 4);
                int idx = c4 ? *((unsigned char *)c4 + 0x34) : 3;
                d += *(float *)(*(char **)((char *)cam + 0x2C) + idx * 4 + 8);
            }
            if (d * d < lbl_8055F49C) {
                float sq = PSVECSquareDistance(pos, opos);
                if (sq < best) {
                    best = sq;
                    sel = o;
                }
            }
        }
        if (sel != 0) {
            t = (*(float *)(sel + 0x25CC) - lbl_8055C4D0) / (lbl_8055C4D4 - lbl_8055C4D0);
            a = lbl_80563C2C;
            ac = (a < t) ? a : t;
            a = (ac > lbl_80563C20) ? ac : lbl_80563C20;
            b = lbl_80563C2C;
            ka = lbl_80563C20 + a * lbl_80563C2C;
            u = (best - lbl_8055F49C) / (lbl_80563C20 - lbl_8055F49C);
            bc = (b < u) ? b : u;
            b = (bc > lbl_80563C20) ? bc : lbl_80563C20;
            kb = lbl_80563C20 + b * lbl_80563C2C;
            s1 = lbl_8055C4D8 * (ka * kb);
            s2 = lbl_8055C4DC * (ka * kb);
            if (lbl_8055F498 != 0) {
                double c1 = ((DblFn_80266388)randFloatInRange)(6, -s1, s1);
                double c2 = ((DblFn_80266388)randFloatInRange)(6, -s1, s1);
                double c3 = ((DblFn_80266388)randFloatInRange)(6, -s1, s1);
                w[0] = c3; w[1] = c2; w[2] = c1;
                matrix[9] = matrix[9] + (float)c3;
                matrix[10] = matrix[10] + (float)c2;
                matrix[11] = matrix[11] + (float)c1;
            }
            if (lbl_8055C4C8 != 0) {
                float z, x, y, mag, sn, cs, one, scale;
                float c1 = ((FltFn_80266388)randFloatInRange)(6, -s2, s2);
                float c2 = ((FltFn_80266388)randFloatInRange)(6, -s2, s2);
                float c3 = ((FltFn_80266388)randFloatInRange)(6, -s2, s2);
                v[0] = c3; v[1] = c2; v[2] = c1;
                mag = PSVECMag(&v[0]);
                if (mag > lbl_80563C40) {
                    float xx, yy, zz, ox, oy;
                    scale = lbl_80563C2C / mag;
                    x = scale * v[0]; y = scale * v[1]; z = scale * v[2];
                    sn = sin(mag); cs = cos(mag);
                    xx = x * x; yy = y * y; one = lbl_80563C2C - cs; zz = z * z;
                    ox = one * x; oy = one * y;
                    rot[0] = cs + (one * xx);
                    rot[1] = (y * ox) + (sn * z);
                    rot[3] = (y * ox) - (sn * z);
                    rot[2] = (z * ox) - (sn * y);
                    rot[4] = cs + (one * yy);
                    rot[5] = (z * oy) + (sn * x);
                    rot[6] = (z * ox) + (sn * y);
                    rot[7] = (z * oy) - (sn * x);
                    rot[8] = cs + (one * zz);
                } else {
                    rot[0] = lbl_80563C2C; rot[1] = lbl_80563C20; rot[2] = lbl_80563C20;
                    rot[3] = lbl_80563C20; rot[4] = lbl_80563C2C; rot[5] = lbl_80563C20;
                    rot[6] = lbl_80563C20; rot[7] = lbl_80563C20; rot[8] = lbl_80563C2C;
                }
                fn_80266388_multiply(matrix, matrix, rot);
            }
        }
    }
}

#pragma cplusplus on
extern "C" void fn_80266A0C(float *fs, int unused, void *pos)
{
  struct VObjCpp_80266A0C {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void *m18();
    virtual void v5();
    virtual void *m20();
  };
  typedef struct { float *p; float f; int pad; } Res12_80266A0C;
  typedef float (*FltFn_80266A0C)(int, float, float);
  float *opos;
  void *cam;
  char *sel;
  int i, count;
  char *o;
  float zero;
  float base;
  float s1;
  float s2;
  float ka;
  float kb;
  float d;
  float t;
  float u;
  float a;
  float b;
  float best;
  float ac;
  float bc;
  float rot[9];
  Res12_80266A0C r;
  Res12_80266A0C r2;
  volatile float w[3];
  float v[3];
  float p2[2];
  float q[2];
  float t9, t11, tq0, tq2;
  fn_80274F74();
  if (isPhysicsReady() == 0)
  {
    char *sel;
    VObjCpp_80266A0C *camobj = *(VObjCpp_80266A0C **)(*(char **)((char *)fs + 0x140) + 0x270);
    cam = camobj->m18();
    t11 = fs[0x84 / 4];
    t9 = fs[0x7C / 4];
    p2[0] = t9;
    p2[1] = t11;
    samplePathAtPoint((Res_80266388 *)&r, cam, p2);
    base = lbl_8055C4CC + (r.p[7] + r.p[6] * r.f);
    count = ((int (*)(void))getRealCarRecordCountAlias)();
    best = lbl_8055F49C;
    zero = lbl_80563C20;
    sel = 0;
    for (i = 0; i < count; i++)
    {
      VObjCpp_80266A0C *ob = (VObjCpp_80266A0C *)getDeitySlot(i);
      o = (char *)ob->m20();
      opos = (float *)(o + 0x60);
      tq2 = opos[2];
      tq0 = opos[0];
      q[0] = tq0;
      q[1] = tq2;
      samplePathAtPoint((Res_80266388 *)&r2, cam, q);
      d = (r2.p[7] + r2.p[6] * r2.f) - base;
      if (d < zero)
      {
        void *c4 = *(void **)((char *)cam + 4);
        int idx = c4 ? *((unsigned char *)c4 + 0x34) : 3;
        d += *(float *)(*(char **)((char *)cam + 0x2C) + idx * 4 + 8);
      }
      if (d * d < lbl_8055F49C)
      {
        float sq = PSVECSquareDistance(pos, opos);
        if (sq < best)
        {
          best = sq;
          sel = o;
        }
      }
    }

    if (sel != 0)
    {
      t = (*(float *)(sel + 0x25CC) - lbl_8055C4D0) / (lbl_8055C4D4 - lbl_8055C4D0);
      a = lbl_80563C2C;
      ac = (a < t) ? a : t;
      a = (ac > lbl_80563C20) ? ac : lbl_80563C20;
      b = lbl_80563C2C;
      ka = lbl_80563C20 + a * lbl_80563C2C;
      u = (best - lbl_8055F49C) / (lbl_80563C20 - lbl_8055F49C);
      bc = (b < u) ? b : u;
      b = (bc > lbl_80563C20) ? bc : lbl_80563C20;
      kb = lbl_80563C20 + b * lbl_80563C2C;
      s1 = lbl_8055C4D8 * (ka * kb);
      s2 = lbl_8055C4DC * (ka * kb);
      if (lbl_8055F498 != 0)
      {
        double c1 = ((DblFn_80266388)randFloatInRange)(6, -s1, s1);
        double c2 = ((DblFn_80266388)randFloatInRange)(6, -s1, s1);
        double c3 = ((DblFn_80266388)randFloatInRange)(6, -s1, s1);
        w[0] = c3;
        w[1] = c2;
        w[2] = c1;
        fs[0x7C / 4] = fs[0x7C / 4] + (float)c3;
        fs[0x80 / 4] = fs[0x80 / 4] + (float)c2;
        fs[0x84 / 4] = fs[0x84 / 4] + (float)c1;
      }
      if (lbl_8055C4C8 != 0)
      {
        float z, x, y, mag, sn, cs, one, scale;
        float *m;
        float c1 = ((FltFn_80266A0C)randFloatInRange)(6, -s2, s2);
        float c2 = ((FltFn_80266A0C)randFloatInRange)(6, -s2, s2);
        float c3 = ((FltFn_80266A0C)randFloatInRange)(6, -s2, s2);
        v[0] = c3;
        v[1] = c2;
        v[2] = c1;
        mag = PSVECMag(&v[0]);
        if (mag > lbl_80563C40)
        {
          float xx, yy, zz, ox, oy;
          scale = lbl_80563C2C / mag;
          x = scale * v[0];
          y = scale * v[1];
          z = scale * v[2];
          sn = sin(mag);
          cs = cos(mag);
          xx = x * x;
          yy = y * y;
          one = lbl_80563C2C - cs;
          zz = z * z;
          ox = one * x;
          oy = one * y;
          rot[0] = cs + (one * xx);
          rot[1] = (y * ox) + (sn * z);
          rot[3] = (y * ox) - (sn * z);
          rot[2] = (z * ox) - (sn * y);
          rot[4] = cs + (one * yy);
          rot[5] = (z * oy) + (sn * x);
          rot[6] = (z * ox) + (sn * y);
          rot[7] = (z * oy) - (sn * x);
          rot[8] = cs + (one * zz);
        }
        else
        {
          rot[0] = lbl_80563C2C;
          rot[1] = lbl_80563C20;
          rot[2] = lbl_80563C20;
          rot[3] = lbl_80563C20;
          rot[4] = lbl_80563C2C;
          rot[5] = lbl_80563C20;
          rot[6] = lbl_80563C20;
          rot[7] = lbl_80563C20;
          rot[8] = lbl_80563C2C;
        }
        {
          float *out = (float *)(((char *)fs) + 0x58);
          float *a = (float *)(((char *)fs) + 0x58);
          float *b = rot;
          float t0, t3, t6, t1, t4, t7, t2, t5, t8;
          if ((out == a) || (out == b))
          {
            t0 = dotProduct3(b[0], a[0], b[3], a[1], b[6], a[2]);
            t3 = dotProduct3(b[0], a[3], b[3], a[4], b[6], a[5]);
            t6 = dotProduct3(b[0], a[6], b[3], a[7], b[6], a[8]);
            t1 = dotProduct3(b[1], a[0], b[4], a[1], b[7], a[2]);
            t4 = dotProduct3(b[1], a[3], b[4], a[4], b[7], a[5]);
            t7 = dotProduct3(b[1], a[6], b[4], a[7], b[7], a[8]);
            t2 = dotProduct3(b[2], a[0], b[5], a[1], b[8], a[2]);
            t5 = dotProduct3(b[2], a[3], b[5], a[4], b[8], a[5]);
            t8 = dotProduct3(b[2], a[6], b[5], a[7], b[8], a[8]);
            out[0] = t0; out[3] = t3; out[6] = t6;
            out[1] = t1; out[4] = t4; out[7] = t7;
            out[2] = t2; out[5] = t5; out[8] = t8;
          }
          else
          {
            out[0] = dotProduct3(b[0], a[0], b[3], a[1], b[6], a[2]);
            out[3] = dotProduct3(b[0], a[3], b[3], a[4], b[6], a[5]);
            out[6] = dotProduct3(b[0], a[6], b[3], a[7], b[6], a[8]);
            out[1] = dotProduct3(b[1], a[0], b[4], a[1], b[7], a[2]);
            out[4] = dotProduct3(b[1], a[3], b[4], a[4], b[7], a[5]);
            out[7] = dotProduct3(b[1], a[6], b[4], a[7], b[7], a[8]);
            out[2] = dotProduct3(b[2], a[0], b[5], a[1], b[8], a[2]);
            out[5] = dotProduct3(b[2], a[3], b[5], a[4], b[8], a[5]);
            out[8] = dotProduct3(b[2], a[6], b[5], a[7], b[8], a[8]);
          }
        }
      }
    }
  }
}
#pragma cplusplus reset

#pragma pop

#pragma dont_inline on
void computeRacerGridCell(int *cellOut, int cellIndex) {
    /* Compute grid cell origin/size for index based on player count and screen dimensions. */
    int racerCount;
    int columnCount;
    int rowCount;
    int cellWidth;
    int cellHeight;

    racerCount = getActiveRacerCount();
    columnCount = (racerCount > 1) ? 2 : 1;
    rowCount = (racerCount + columnCount - 1) / columnCount;
    cellWidth = sScreenWidth / columnCount;
    cellHeight = sScreenHeight / rowCount;
    cellOut[16] = cellWidth;
    cellOut[17] = cellHeight;
    cellOut[14] = cellWidth * (cellIndex / rowCount);
    cellOut[15] = cellHeight * (cellIndex % rowCount);
}

#pragma opt_propagation off
void Camera_updatePitchScales(void *camera) {
    /* Clamp the pitch ramp ((unk30 - 0.3927f) / 0.7854f) to [0,1], then set the
     * camera's nearZ (+0x48) to 3 - 2.5*ramp and its scale field (+0x4C) to
     * cameraScaleMultiplier * (1.0 for one racer, else 0.8). */
    float factor;
    float ramp;

    ramp = FLOAT_ONE;
    factor = (*(float *)((char *)camera + 0x30) - 0.3926991f) / 0.78539812f;
    ramp = ramp < factor ? ramp : factor;
    ramp = ramp > FLOAT_ZERO ? ramp : FLOAT_ZERO;
    *(float *)((char *)camera + 0x48) = FLOAT_THREE + ramp * FLOAT_MINUS_TWO_POINT_FIVE;
    if (getActiveRacerCount() == 1) factor = FLOAT_ONE;
    else factor = FLOAT_EIGHT_TENTHS;
    *(float *)((char *)camera + 0x4C) = cameraScaleMultiplier * factor;
}
#pragma opt_propagation reset
extern float sDisplayAspectScale;
extern double lbl_80563C38;
extern float queryGroundHeight(float, float);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_802671CC(void *arg0, int arg1)
{
  struct Scratch
  {
    float output[3];
    float input[3];
  } scratch;
  float *in;
  float *out;
  float widthValue;
  float *matrix;
  float z;
  float delta;
  float xstep;
  float heightValue;
  float ystep;
  float best;
  int i;
  matrix = (float *) arg0;
  z = *((float *) (((char *) arg0) + 0x48));
  delta = z * (*((float *) (((char *) arg0) + 0x34)));
  xstep = delta / sDisplayAspectScale;
  widthValue = (float) (*((int *) (((char *) arg0) + 0x44)));
  ystep = (widthValue * delta) / (heightValue = (float) (*((int *) (((char *) arg0) + 0x40))));
  out = scratch.output;
  in = scratch.input;
  best = lbl_80563C20;
  i = 0;
  for (; i < 4; i++)
  {
    float x;
    float y;
    float heightDiff;
    if ((i & 1) != 0)
    {
      x = xstep;
    }
    else
    {
      x = -xstep;
    }
    if ((i & 2) != 0)
    {
      y = ystep;
    }
    else
    {
      y = -ystep;
    }
    in[0] = x;
    in[1] = y;
    in[2] = z;
    if (out == in)
    {
      float tx = in[0];
      float ty = in[1];
      float tz = in[2];
      float m00, m01, m02, m10, m20, m11, m21, m12, m22;
      float o0, o1, o2;
      m10 = matrix[3];
      m11 = matrix[4];
      m01 = matrix[1];
      m00 = matrix[0];
      m12 = matrix[5];
      m02 = matrix[2];
      m20 = matrix[6];
      m21 = matrix[7];
      m22 = matrix[8];
      o0 = (tz * m20) + ((ty * m10) + (tx * m00));
      o1 = (tz * m21) + ((tx * m01) + (ty * m11));
      o2 = (tz * m22) + ((tx * m02) + (ty * m12));
      out[0] = o0;
      out[1] = o1;
      out[2] = o2;
    }
    else
    {
      float tx = in[0];
      float ty = in[1];
      float m00, m01, m02, m10, m11, m12, m20, m21, m22;
      m10 = matrix[3];
      m00 = matrix[0];
      m20 = matrix[6];
      out[0] = (in[2] * m20) + ((tx * m00) + (ty * m10));
      m11 = matrix[4];
      m01 = matrix[1];
      m21 = matrix[7];
      out[1] = (in[2] * m21) + ((tx * m01) + (ty * m11));
      m12 = matrix[5];
      m02 = matrix[2];
      m22 = matrix[8];
      out[2] = (in[2] * m22) + ((tx * m02) + (ty * m12));
    }
    out[0] += matrix[9];
    out[1] += matrix[10];
    out[2] += matrix[11];
    heightDiff = queryGroundHeight(out[0], out[2]) - out[1];
    best = (best > heightDiff) ? best : heightDiff;
  }

  if (((*((int *) (((char *) arg0) + 0x58))) != 0x11) && ((*((int *) (((char *) arg0) + 0x58))) != 0x15))
  {
    *((float *) (((char *) arg0) + 0x28)) += best;
  }
  (void) arg1;
}
#pragma pop

extern int Camera_SetTimerToHalf(int *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
/* Camera_Init - camera module init, run once at boot.
 *
 * Clears each of the CAMERA_COUNT camera records in sCameras and gives it
 * its starting state: its index, mode and subject CAMERA_MODE_NONE (nothing
 * to follow yet), an up vector of (0,1,0), identity rotations for the
 * current transform, its saved copy and the two helper transforms, zeroed
 * blend points, the reset flag set so the first frame is taken whole, and
 * the view matrix the game feeds in from outside identity with the default
 * view angle.  Then the camera helpers in the 0x8026E870..0x80278214 units
 * are initialised, the two ambience sounds the cameras drive are opened -
 * a volume slot for "crash_vol" and a sound object for "cheer3.sfx" - the
 * module installs its category-13 callback (Camera_SetTimerToHalf), and Camera_ResetSlots
 * lays the per-frame defaults on top.
 */
/* Initialise the camera module at boot: reset all camera records to identity transforms and no subject/mode, set the default view angle, initialise the camera helpers and ambience sounds, install the camera callback and apply per-frame defaults. */ void Camera_Init(void) {
    extern void *getRaceStateBlock(void);
    extern float FLOAT_ZERO, FLOAT_ONE, CAMERA_VIEW_ANGLE;
    extern int sCrashVolume;
    extern void *sCheerSound;
    extern char STR_CRASH_VOL[], STR_CHEER3_SFX[];
    extern void clearCameraBlendRecords(void), initCscriptMovieCapture(void), initRegionGroupDefaults(void), initCameraShakeProfile(void);
    extern void Camera_ResetSlots(void), CameraInitSplineSampler(void), Camera_InitMode20Transform(void);
    extern int sound_volume_open(void *);
    extern void *sound_object_create(void *, int);
    extern void callback_install(void *, int);
    extern void *memset(void *, int, unsigned long);
    char *p;
    float angle, one, zero;
    int i;

    getRaceStateBlock(); /* game-state object; result unused */
    zero = FLOAT_ZERO;
    one = FLOAT_ONE;
    p = sCameras;
    angle = CAMERA_VIEW_ANGLE;
    for (i = 0; i < CAMERA_COUNT; i++, p += CAMERA_SIZE) {
        Camera *cam = (Camera *)p;

        memset(p, 0, CAMERA_SIZE);
        cam->index = i;
        cam->f008 = zero;
        cam->f00C = zero;
        cam->wantedSubject = 0;
        cam->subject = 0;
        cam->wantedMode = CAMERA_MODE_NONE;
        cam->mode = CAMERA_MODE_NONE;
        cam->up.x = zero;
        cam->up.y = one;
        cam->up.z = zero;
        cam->v034.x = zero;
        cam->v034.y = zero;
        cam->v034.z = zero;
        cam->reset = 1;
        cam->transform.m[0] = one;
        cam->transform.m[1] = zero;
        cam->transform.m[2] = zero;
        cam->transform.m[3] = zero;
        cam->transform.m[4] = one;
        cam->transform.m[5] = zero;
        cam->transform.m[6] = zero;
        cam->transform.m[7] = zero;
        cam->transform.m[8] = one;
        cam->transform.pos.x = zero;
        cam->transform.pos.y = zero;
        cam->transform.pos.z = zero;
        *(R9_80267EF8 *)&cam->prevTransform = *(R9_80267EF8 *)&cam->transform;
        cam->prevTransform.pos = cam->transform.pos;
        cam->v120[0] = zero;
        cam->v120[1] = zero;
        cam->v120[2] = zero;
        cam->v120[3] = zero;
        cam->v120[4] = zero;
        cam->v120[5] = zero;
        cam->xform0F0.m[0] = one;
        cam->xform0F0.m[1] = zero;
        cam->xform0F0.m[2] = zero;
        cam->xform0F0.m[3] = zero;
        cam->xform0F0.m[4] = one;
        cam->xform0F0.m[5] = zero;
        cam->xform0F0.m[6] = zero;
        cam->xform0F0.m[7] = zero;
        cam->xform0F0.m[8] = one;
        cam->xform0F0.pos.x = zero;
        cam->xform0F0.pos.y = zero;
        cam->xform0F0.pos.z = zero;
        cam->xform0C0.m[0] = one;
        cam->xform0C0.m[1] = zero;
        cam->xform0C0.m[2] = zero;
        cam->xform0C0.m[3] = zero;
        cam->xform0C0.m[4] = one;
        cam->xform0C0.m[5] = zero;
        cam->xform0C0.m[6] = zero;
        cam->xform0C0.m[7] = zero;
        cam->xform0C0.m[8] = one;
        cam->xform0C0.pos.x = zero;
        cam->xform0C0.pos.y = zero;
        cam->xform0C0.pos.z = zero;
        cam->subjectObject = 0;
        cam->w144 = 0;
        cam->command = CAMERA_MODE_NONE;
        cam->w01C = CAMERA_MODE_NONE;
        cam->viewMatrix[0] = one;
        cam->viewMatrix[1] = zero;
        cam->viewMatrix[2] = zero;
        cam->viewMatrix[3] = zero;
        cam->viewMatrix[4] = one;
        cam->viewMatrix[5] = zero;
        cam->viewMatrix[6] = zero;
        cam->viewMatrix[7] = zero;
        cam->viewMatrix[8] = one;
        cam->viewMatrix[9] = zero;
        cam->viewMatrix[10] = zero;
        cam->viewMatrix[11] = zero;
        cam->angle = angle;
    }
    clearCameraBlendRecords();
    CameraInitSplineSampler();
    Camera_InitMode20Transform();
    initCscriptMovieCapture();
    initRegionGroupDefaults();
    initCameraShakeProfile();
    sCrashVolume = sound_volume_open(STR_CRASH_VOL);
    sCheerSound = sound_object_create(STR_CHEER3_SFX, 0);
    callback_install((void *)Camera_SetTimerToHalf, 0xD);
    Camera_ResetSlots();
}
#pragma pop

#pragma scheduling 603
#pragma push
#pragma optimize_for_size on
#pragma use_lmw_stmw off
#pragma processor 750
/* Resets all four camera slots to their defaults: identity view matrix, default
 * view angle and start value, cleared noise/spline cursors, and no subject
 * target.  Also resets the shared camera state, sound group volume, noise
 * points and the 8-float output buffer. */
void Camera_ResetSlots(void) {
    extern float lbl_80563C54, lbl_80563C58, lbl_80563C64;
    extern const float lbl_80563C5C, lbl_80563C60;
    extern double lbl_80563C38;
    extern int lbl_8055F494;
    extern float lbl_8055F48C;
    extern void resetCameraSlotState(void);
    extern int getCurrentCameraTransform(int, int);
    extern void invalidateIndex(int *);
    extern void setSoundGroupVolume(int, float);
    extern void Camera_ResetKeyframeIndices(int);
    extern void zeroCameraPitchCurveTable(void);
    PhysCam *cam;
    volatile float matrix[12];
    int slot;
    float start, angle, one, zero;
    resetCameraSlotState();
    zero = lbl_80563C20;
    one = lbl_80563C2C;
    cam = (PhysCam *)lbl_80499080;
    angle = lbl_80563C54;
    start = lbl_80563C58;
    for (slot = 0; slot < 4; slot++) {
        cam->unk008 = zero;
        cam->unk00C = zero;
        cam->mode144 = 0;
        cam->subjectId = -1;
        cam->resetFlag0 = 1;
        cam->resetFlag1 = 1;
        cam->unk13C = zero;
        cam->pos40[0] = zero;
        cam->pos40[1] = zero;
        cam->pos40[2] = zero;
        cam->up[0] = zero;
        cam->up[1] = one;
        cam->up[2] = zero;
        cam->mode148 = 0;
        cam->viewAngle = angle;
        NoiseWalk_Reset(cam->noiseWalk);
        SplineCursor_Reset(cam->splineCursor);
        cam->startVal = start;
        cam->slotIndexF = (float)slot;
        cam->unk198 = zero;
        cam->unk19C = zero;
        cam->target14C = -1;
        cam->target150 = -1;
        if (getGlobalModeFlagPrevFrame() == 0) {
            matrix[0] = one;
            matrix[1] = zero;
            matrix[2] = zero;
            matrix[3] = zero;
            matrix[4] = one;
            matrix[5] = zero;
            matrix[6] = zero;
            matrix[7] = zero;
            matrix[8] = one;
            matrix[9] = zero;
            matrix[10] = zero;
            matrix[11] = zero;
            getCurrentCameraTransform((int)cam->helperMatA, (int)cam->helperMatB);
        }
        invalidateIndex(&cam->unk1EC);
        cam->viewMatrix[0] = one;
        cam->viewMatrix[1] = zero;
        cam->viewMatrix[2] = zero;
        cam->viewMatrix[3] = zero;
        cam->viewMatrix[4] = one;
        cam->viewMatrix[5] = zero;
        cam->viewMatrix[6] = zero;
        cam->viewMatrix[7] = zero;
        cam->viewMatrix[8] = one;
        cam->viewMatrix[9] = zero;
        cam->viewMatrix[10] = zero;
        cam->viewMatrix[11] = zero;
        cam->limit1F4 = lbl_80563C5C;
        cam->bottom1F0 = lbl_80563C60;
        cam++;
    }
    lbl_8055F488 = 0;
    lbl_8055F48C = lbl_80563C64;
    setSoundGroupVolume(lbl_8055F494, lbl_80563C2C);
    NoisePoints_Randomize();
    Camera_ResetKeyframeIndices(0);
    zeroCameraPitchCurveTable();
    zero = lbl_80563C20;
    {
        float *out = lbl_80499980;
        *out++ = zero;
        *out++ = zero;
        *out++ = zero;
        *out++ = zero;
        *out++ = zero;
        *out++ = zero;
        *out++ = zero;
        *out++ = zero;
    }
}
#pragma processor gekko

#pragma push
#pragma cplusplus on
/* Shut down the sound subsystem: unregister the event handler, free the captured keyframe list, destroy and null the sound object, and release the mixer volume handle. */ extern "C" void shutdownSoundSystem(void) {
    /* Shut down sound subsystems, unregister the event handler, and release the sound object. */
    extern void EventUnInstallHandler(void *);
    extern void freeCapturedKeyframes(void);
    extern void soundShutdownEmptyHook(void);
    extern void releaseMixerVolumeHandle(void *);
    extern int Camera_SetTimerToHalf(int *);
    extern void *lbl_8055F490;
    extern int lbl_8055F494;
    EventUnInstallHandler((void *)Camera_SetTimerToHalf);
    freeCapturedKeyframes();
    soundShutdownEmptyHook();
    class SoundObject {
    public:
        virtual void destroy(int);
    };
    SoundObject *soundObject = (SoundObject *)lbl_8055F490;
    if (soundObject) {
        if (soundObject)
            soundObject->destroy(1);
        lbl_8055F490 = 0;
    }
    releaseMixerVolumeHandle((void *)&lbl_8055F494);
}
#pragma cplusplus reset
#pragma pop

#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma pop
extern void *lbl_8055F490;
extern int lbl_8055F494;
extern void *getCameraRecord(int);
extern void setRegionGateIfPrimary(int, int);
extern void EventUnInstallHandler(void *);
extern void freeCapturedKeyframes(void);
extern void soundShutdownEmptyHook(void);
extern void releaseMixerVolumeHandle(void *);
extern float sCurrentGameTime;
/* Thunk: return the camera/state record at the given index from the sCameras
 * table by forwarding to getCameraRecord. */
/* Returns the Camera record at cameraIndex in the 4-entry sCameras array (forwards to getCameraRecord). */ void *getCameraByIndex(int cameraIndex) {
    return getCameraRecord(cameraIndex);
}

extern void getEventRegionFlagsThunk(int eventType);
extern int fn_801C5B68(void *, int);
extern void requestJumpCamCameraMode(int, int), fn_80268E94(void *, int), setSoundManagerSlotData(void *, int);
extern void *getRegisteredObject(int);
extern int isPhysicsReady(void), getJumpCamSlotValue(int, float *);
extern float getArenaSharedFloat(int), PSVECDotProduct(void *, void *);
extern double __ieee754_tan(float), fabs(double);
extern int gFrameCount;
extern char lbl_8055F480;
extern float animLerpFraction, lbl_80563C68, lbl_80563C70, lbl_80563C74, lbl_80563C78, lbl_80563C7C;
 #pragma push
 #pragma inline auto
 extern double __ieee754_tan(float), __fabs(double);
void fn_802678E8(void *arg0, int arg1)
{
  struct Frame
  {
    unsigned char flag;
    char gap0[3];
    float height;
    char gap1[4];
    float y;
    char gap2[12];
    float z;
    int object;
    void *matrix;
    void *extra;
    float x;
    char gap3[8];
    MP_80267EF8 transform;
  } frame;
  char *p;
  char *entity;
  int flags;
  int i;
  float height;
  float t;
  computeRacerGridCell(arg0, arg1);
  if (fn_801C5B68(arg0, arg1))
  {
    Camera_updatePitchScales(arg0);
    return;
  }
  p = getCameraRecord(arg1);
  *((float *) (p + 0x1a0)) = -1.0f;
  requestJumpCamCameraMode(*((int *) (p + 0x20)), arg1);
  if (gFrameCount != (*((int *) (p + 0xb8))))
  {
    *((R9_80267EF8 *) (p + 0x88)) = *((R9_80267EF8 *) (p + 0x58));
    *((V3_80267EF8 *) (p + 0xac)) = *((V3_80267EF8 *) (p + 0x7c));
    *((int *) (p + 0xb8)) = gFrameCount;
  }
  if (((*((int *) (p + 0x14))) < 0) || ((*((int *) (p + 0x14))) >= 0x22))
  {
    *((int *) (p + 0x14)) = 4;
  }
  *((int *) (((char *) arg0) + 0x5c)) = *((int *) (p + 0x1c));
  lbl_8055F480 = 0;
  *((int *) (p + 0x20)) = *((int *) (p + 0x24));
  *((int *) (p + 0x10)) = *((int *) (p + 0x14));
  *((float *) (p + 0xbc)) = 1.7017f;
  *((void **) (p + 0x140)) = getRegisteredObject(*((int *) (p + 0x20)));
  {
    float z, y, x;
    x = *((float *) (p + 0x7c));
    y = *((float *) (p + 0x80));
    z = *((float *) (p + 0x84));
    frame.x = x; frame.flag = 0; entity = *((char **) (p + 0x140)); frame.y = y; frame.z = z;
  }
  if (entity)
  {
    ((void (*)(void *, void *, int)) updateCameraPerFrame)(p, &frame.flag, arg1);
    flags = ((int (*)(int)) getEventRegionFlagsThunk)(*((int *) (p + 0x10)));
    if (*((unsigned char *) ((*((char **) (p + 0x140))) + 0x260c)))
    {
      flags |= 0x20;
    }
  }
  else
  {
    flags = ((int (*)(int)) getEventRegionFlagsThunk)(*((int *) (p + 0x10)));
  }
  fn_80268E94(p, arg1);
  frame.object = *((int *) (p + 0x20)); frame.matrix = p + 0x58; frame.extra = p + 0x120;
  setSoundManagerSlotData(&frame.object, arg1);
  if ((*((int *) (p + 0x10))) != 0x11)
  {
    float scale = animLerpFraction;
    float *cur = (float *) (p + 0x58);
    float *prev = (float *) (p + 0x88);
    float *out = (float *) (&frame.transform);
    for (i = 0; i < 12; i++)
    {
      *out++ = *prev + (scale * (*cur++ - *prev));
      prev++;
    }

    *((R9_80267EF8 *) arg0) = *((R9_80267EF8 *) (&frame.transform));
    *((V3_80267EF8 *) (((char *) arg0) + 0x24)) = frame.transform.pos;
  }
  else
  {
    *((R9_80267EF8 *) arg0) = *((R9_80267EF8 *) (p + 0x58));
    *((V3_80267EF8 *) (((char *) arg0) + 0x24)) = *((V3_80267EF8 *) (p + 0x7c));
  }
  *((float *) (((char *) arg0) + 0x30)) = *((float *) (p + 0xbc));
  *((float *) (((char *) arg0) + 0x34)) = __ieee754_tan(0.5f * (*((float *) (p + 0xbc))));
  if (isPhysicsReady() == 0)
  {
    if (getJumpCamSlotValue(*((int *) (p + 0x20)), &frame.height))
    {
      height = frame.height;
      goto set_height;
    }
    else
    {
      int valid = 0;
      int mode = *((int *) (p + 0x10));
      if (((mode >= 0) && (mode < 10)) || (mode == 14))
      {
        valid = 1;
      }
      if (valid)
      {
        frame.height = getArenaSharedFloat(*((int *) (p + 0x20)));
        t = (((float) __fabs(PSVECDotProduct(p + 0x70, p + 0xd8))) - 0.97f) / lbl_80563C74;
        t = (1.0f < t) ? (1.0f) : (t);
        t = (t > 0.0f) ? (t) : (0.0f);
        height = frame.height * (lbl_80563C2C + (t * lbl_80563C78));
        goto set_height;
      }
    }
  }
  height = 0.0f;
  set_height:
  *((float *) (((char *) arg0) + 0x50)) = height;

  *((float *) (((char *) arg0) + 0x54)) = *((float *) (p + 0x1a0));
  if (*((unsigned char *) (p + 0x138)))
  {
    flags |= 0x10;
  }
  *((char *) (p + 0x138)) = 0;
  *((char *) (p + 0x139)) = 0;
  *((int *) (((char *) arg0) + 0x58)) = *((int *) (p + 0x10));
  *((int *) (((char *) arg0) + 0x60)) = *((int *) (p + 0x20));
  *((int *) (((char *) arg0) + 0x68)) = flags;
  if (frame.flag)
  {
    *((short *) (((char *) arg0) + 0x64)) = *((short *) (p + 0x1ec));
  }
  else
  {
    *((short *) (((char *) arg0) + 0x64)) = *((short *) ((*((char **) (p + 0x140))) + 0x6c));
  }
  if (!isPhysicsReady())
  {
    for (i = 0; i < 8; i++)
    {
      float v = lbl_80499980[i] - lbl_80563C7C;
      lbl_80499980[i] = (0.0f > v) ? 0.0f : v;
    }
  }
  Camera_updatePitchScales(arg0);
  ((void (*)(void *)) fn_802671CC)(arg0);
}
#pragma opt_unroll_loops reset
#pragma push
#pragma processor 750
void updateCameraSoundLevel(void *targetObject, float value) {
    /* For each camera following `targetObject`, raise its sound level to `value`
     * when value beats the level's time-decayed remainder (the old volume decays
     * toward 0 over decayWindow seconds from startTime), and stamp the new level's
     * start time. */
    Camera *camera;
    float decayBase;
    float decayWindow;
    float currentTime;
    int index;

    currentTime = sCurrentGameTime;
    decayWindow = lbl_80563C6C;
    decayBase = lbl_80563C2C;
    for (index = 0; index < CAMERA_COUNT; index++) {
        camera = (Camera *)getCameraRecord(index);
        if (camera->subjectObject == targetObject) {
            if (value > camera->volume * (decayBase - ((currentTime - camera->startTime) / decayWindow))) {
                camera->startTime = currentTime;
                camera->volume = value;
                return;
            }
        }
    }
}
#pragma pop
extern int getEventRegionFlags();
extern char lbl_80499080[];
extern float sCurrentDebugMatrix[];
extern float sCurrentFov;
extern void transformPoint(void *, void *, void *);
extern void mat33Mul(void *, void *, void *);
extern int lbl_8055F4A0;
extern int lbl_8055F4A4;
extern int lbl_8055F4A8;
extern void invalidateIndex(int *);
/* Tail-call thunk: forwards the event type to getEventRegionFlags, which returns that
 * type's region/track flags (callers cast this back to int (*)(int) to use the value). */
void getEventRegionFlagsThunk(int eventType) {
    getEventRegionFlags(eventType);
}

/* Return the camera record at cameraIndex in the 4-entry gCamera array. */
/* Returns a pointer to the Camera record (CAMERA_SIZE bytes) at cameraIndex in the 4-entry sCameras array. */ void *getCameraRecord(int cameraIndex) {
    return sCameras + cameraIndex * CAMERA_SIZE;
}

#pragma push
#pragma processor 750
/* Replay spin, run every frame on a chase/replay camera while sSpinActive is
 * set (updateCameraPerFrame calls it).  Over SPIN_DURATION seconds the camera turns a
 * full DEG_FULL_TURN about its own up axis; to keep the turn from sweeping
 * through what it is looking at, it first steps out along its view axis by the
 * distance to the subject (xform0C0) and steps back by the same amount after
 * the turn.  The same clock drives the sound: the crash level dips to nothing
 * over the first HALF_SECOND and comes back over the last one, and the crowd
 * cheer takes the level the crash loses.  Past SPIN_DURATION the spin is
 * switched off, the crash level is restored and, unless the pause menu has the
 * sound, the sound manager is told to go on. */
void Camera_updateReplaySpin(void *arg0) {
    Camera *cam = (Camera *)arg0;
    float elapsed = MS_TO_SEC * (float)KERNEL_GetTimeMs() - sSpinStartTime;
    if (elapsed > SPIN_DURATION) {
        sSpinActive = 0;
        sSpinStartTime = SPIN_IDLE;
        sound_volume_set(sCrashVolume, FLOAT_ONE);
        if (Sound_isActive() == 0) {
            Sound_start();
        }
    } else {
        float spin = elapsed / SPIN_DURATION; /* of a turn; eased, then radians */
        float level = FLOAT_ZERO;             /* crash level; then the distance */
        float cheer;
        float easeA, easeB;
        MP_80267EF8 camXform, subjectXform, spun;
        V3_80267EF8 turnAxis;
        char turnMatrix[0x24];
        if (elapsed < HALF_SECOND) {
            float ramp = elapsed / HALF_SECOND;
            level = FLOAT_ONE + ramp * FLOAT_MINUS_ONE;
        } else if (elapsed > SPIN_RAMP_BACK) {
            float ramp = (elapsed - SPIN_RAMP_BACK) / HALF_SECOND;
            level += ramp * FLOAT_ONE;
        }
        sound_volume_set(sCrashVolume, level);
        cheer = FLOAT_ONE - level;
        {
            SoundObj *crowd = (SoundObj *)sCheerSound;
            if (cheer != crowd->volume) {
                crowd->volumeChanged = 1;
                crowd->volume = cheer;
            }
        }
        if (spin < FLOAT_MINUS_ONE) {
            spin = FLOAT_MINUS_ONE;
        } else if (spin > FLOAT_ONE) {
            spin = FLOAT_ONE;
        } else if (spin > FLOAT_ZERO) {
            easeA = FLOAT_MINUS_TWO * spin;   /* 3*spin^2 - 2*spin^3, odd about 0 */
            easeA *= spin;
            easeB = FLOAT_THREE * spin;
            spin = spin * easeA + easeB * spin;
        } else {
            easeA = FLOAT_MINUS_TWO * spin;
            easeA *= spin;
            easeB = FLOAT_THREE * spin;
            spin = spin * easeA - easeB * spin;
        }
        *(R9_80267EF8 *)&camXform = *(R9_80267EF8 *)&cam->transform;
        camXform.pos = cam->transform.pos;
        spin = DEG_TO_RAD * (FLOAT_ZERO + spin * DEG_FULL_TURN);
        *(R9_80267EF8 *)&subjectXform = *(R9_80267EF8 *)&cam->xform0C0;
        subjectXform.pos = cam->xform0C0.pos;
        level = PSQUATMultiply((float *)&subjectXform.pos, (int)&camXform.pos); /* |subject - camera| */
        /* spun = camXform, copied as four doubles and two words */
        ((double *)&spun)[0] = ((double *)&camXform)[0];
        ((double *)&spun)[1] = ((double *)&camXform)[1];
        ((double *)&spun)[2] = ((double *)&camXform)[2];
        ((double *)&spun.m[6])[0] = ((double *)&camXform.m[6])[0];
        *(int *)&spun.m[8] = *(int *)&camXform.m[8];
        ((double *)&spun.pos)[0] = ((double *)&camXform.pos)[0];
        *(int *)&spun.pos.z = *(int *)&camXform.pos.z;
        spun.pos.x = spun.pos.x + spun.m[6] * level;
        spun.pos.y = spun.pos.y + spun.m[7] * level;
        spun.pos.z = spun.pos.z + spun.m[8] * level;
        turnAxis.x = FLOAT_ZERO;
        turnAxis.y = spin;                     /* radians about the up (Y) axis */
        turnAxis.z = FLOAT_ZERO;
        /* setRotationFromEuler builds a rotation matrix from these axis angles */
        setRotationFromEuler(turnMatrix, &turnAxis);
        /* mat33Mul applies that rotation to the offset copy in place */
        mat33Mul(&spun, &spun, turnMatrix);
        level = -level;
        spun.pos.x = spun.pos.x + spun.m[6] * level;
        spun.pos.y = spun.pos.y + spun.m[7] * level;
        spun.pos.z = spun.pos.z + spun.m[8] * level;
        *(R9_80267EF8 *)&cam->transform = *(R9_80267EF8 *)&spun;
        cam->transform.pos = spun.pos;
    }
}
#pragma pop
extern char lbl_803467E8[];
extern float sCurrentGameTime;
extern float lbl_8055C4F0;
extern float lbl_8055C4F4;
extern void queryGroundFromPoint(void *, void *, void *, void *);
extern void buildLookAtMatrix(void *, void *, void *, void *);
extern void PSVECNormalize(void *, void *);
extern void PSVECCrossProduct(void *, void *, void *);
#define VECMAT_80268358(out, v, m)                                          \
    do {                                                                    \
        if ((out) == (v)) {                                                 \
            float t0 = (m)[3] * (v)[1] + (m)[0] * (v)[0] + (m)[6] * (v)[2]; \
            float t1 = (m)[4] * (v)[1] + (m)[1] * (v)[0] + (m)[7] * (v)[2]; \
            float t2 = (m)[5] * (v)[1] + (m)[2] * (v)[0] + (m)[8] * (v)[2]; \
            (out)[0] = t0;                                                  \
            (out)[1] = t1;                                                  \
            (out)[2] = t2;                                                  \
        } else {                                                            \
            (out)[0] = (m)[3] * (v)[1] + (m)[0] * (v)[0] + (m)[6] * (v)[2]; \
            (out)[1] = (m)[4] * (v)[1] + (m)[1] * (v)[0] + (m)[7] * (v)[2]; \
            (out)[2] = (m)[5] * (v)[1] + (m)[2] * (v)[0] + (m)[8] * (v)[2]; \
        }                                                                   \
    } while (0)
/* Camera mode 18 (updateCameraPerFrame case 18): rebuild the camera's transform from the
 * global track matrix.  When the camera was just (re)set (reset flag), the track
 * matrix starts over as identity.  The camera position becomes the track
 * translation carried through the local xform0C0, its basis the product of the
 * track basis and xform0C0's basis, and its FOV the shared current value. */
void placeCameraMode18(void *arg0) {
    Camera *cam = (Camera *)arg0;
    float *track;
    if (cam->reset != 0) {
        float zero;
        float one;
        float *cursor;
        one = FLOAT_ONE;
        cursor = sCurrentDebugMatrix - 1;
        zero = FLOAT_ZERO;
        *++cursor = one;
        cursor[1] = zero; cursor[2] = zero; cursor[3] = zero;
        cursor[4] = one;
        cursor[5] = zero; cursor[6] = zero; cursor[7] = zero;
        cursor[8] = one;
        cursor[9] = zero; cursor[10] = zero; cursor[11] = zero;
    }
    track = sCurrentDebugMatrix;
    transformPoint(&cam->transform.pos, track + 9, &cam->xform0C0);
    mat33Mul(&cam->transform, track, &cam->xform0C0);
    cam->fov = sCurrentFov;
}

#pragma push
#pragma processor 750
#pragma ppc_psq_save off
#pragma use_lmw_stmw off
/* Camera mode 26 (rails path camera): samples two camera-path keyframes, builds a ground-aligned frame
 * for each, averages their points and bases with an eased blend weight, interpolates the FOV between the
 * two keyframes and builds the look-at matrix into the camera. */
void placeCameraMode26(void *arg0) {
    struct Obj {
        int w0;
        void *ptr;
        float frac;
        int wC;
        float f10;
        float f14;
        char pad[0x38];
        int resource;
        char pad2[0x14];
    };
    struct Sp8 {
        int zero;
        int pad;
        float x;
        float y;
    };
    struct Frame {
        struct Sp8 sp8;
        float v18[3];
        float v24[3];
        float v30[3];
        float v3C[3];
        float v48[3];
        float v54[3];
        float v60[3];
        float v6C[3];
        float pos[3];
        char gap[4];
        float entries[12];
        struct Obj obj;
        float mats[24];
        float acc[18];
    } frame;
    struct CamEntry {
        float f[6];
        float fov;
        unsigned char flag;
        char pad[3];
    };
    struct CamEntry *table;
    int idx0;
    int idx1;
    float *matPtr;
    void *p;
    void *b;
    float x;
    float y;
    float t;
    float ratio;
    unsigned char flag;
    float a;
    float b2;
    int outer;
    int inner;
    int i;
    int k;
    float w;
    float w2;
    float halfF;
    float *accPtr;
    float *entryPtr;
    table = (struct CamEntry *)lbl_803467E8;
    idx0 = lbl_8055F4A0;
    idx1 = lbl_8055F4A4;
    {
        float x0 = table[idx0].f[0];
        float z0 = table[idx0].f[2];
        float y0 = table[idx0].f[1];
        float z1 = table[idx0].f[5];
        float y1 = table[idx0].f[4];
        float x1 = table[idx0].f[3];
        float z2 = table[idx1].f[2];
        float y2 = table[idx1].f[1];
        float x2 = table[idx1].f[0];
        float z3 = table[idx1].f[5];
        float y3 = table[idx1].f[4];
        float x3 = table[idx1].f[3];
        frame.entries[0] = x0;
        frame.entries[1] = y0;
        frame.entries[2] = z0;
        frame.entries[3] = x1;
        frame.entries[4] = y1;
        frame.entries[5] = z1;
        frame.entries[6] = x2;
        frame.entries[7] = y2;
        frame.entries[8] = z2;
        frame.entries[9] = x3;
        frame.entries[10] = y3;
        frame.entries[11] = z3;
    }
    halfF = 0.5f;
    accPtr = frame.acc;
    entryPtr = frame.entries;
    outer = 0;
    do {
        matPtr = frame.mats;
        for (k = 0; k < 9; k++) {
            accPtr[k] = 0.0f;
        }
        inner = 0;
        do {
            initLineSampler(&frame.obj, 0, 0);
            p = frame.obj.ptr;
            b = *(void **)((char *)p + 0x14);
            x = *(float *)p + frame.obj.frac * (*(float *)b - *(float *)p);
            y = *(float *)((char *)p + 4) + frame.obj.frac * (*(float *)((char *)b + 4) - *(float *)((char *)p + 4));
            frame.pos[1] = 0.0f;
            frame.sp8.zero = 0;
            frame.sp8.x = x;
            frame.sp8.y = y;
            frame.pos[0] = x;
            frame.pos[2] = y;
            queryGroundFromPoint(&lbl_8055F4A8, frame.pos, frame.v6C, &frame.sp8);
            {
                float dz = frame.obj.f14;
                float dx = frame.obj.f10;
                matPtr[6] = dx;
                matPtr[7] = 0.0f;
                matPtr[8] = dz;
            }
            PSVECNormalize(matPtr + 6, matPtr + 6);
            PSVECCrossProduct(frame.v6C, matPtr + 6, matPtr);
            PSVECNormalize(matPtr, matPtr);
            PSVECCrossProduct(matPtr + 6, matPtr, matPtr + 3);
            PSVECNormalize(matPtr + 3, matPtr + 3);
            matPtr[9] = frame.pos[0];
            matPtr[10] = frame.pos[1];
            matPtr[11] = frame.pos[2];
            if (frame.obj.resource != 0) {
                ((void (*)(int))freeNewArrayBlock)(frame.obj.resource);
            }
            frame.obj.resource = 0;
            destroySubobject(&frame.obj, 0);
            inner++;
            matPtr += 12;
        } while (inner < 2);
        matPtr = frame.mats;
        ((int *)frame.v60)[0] = ((int *)entryPtr)[0];
        ((int *)frame.v60)[1] = ((int *)entryPtr)[1];
        ((int *)frame.v60)[2] = ((int *)entryPtr)[2];
        for (i = 0; i < 2; i++) {
            if (frame.v54 == frame.v60) {
                float t0 = frame.v60[1] * matPtr[3] + frame.v60[0] * matPtr[0] + frame.v60[2] * matPtr[6];
                float t1 = frame.v60[1] * matPtr[4] + frame.v60[0] * matPtr[1] + frame.v60[2] * matPtr[7];
                float t2 = frame.v60[1] * matPtr[5] + frame.v60[0] * matPtr[2] + frame.v60[2] * matPtr[8];
                frame.v54[0] = t0;
                frame.v54[1] = t1;
                frame.v54[2] = t2;
            } else {
                frame.v54[0] = frame.v60[1] * matPtr[3] + frame.v60[0] * matPtr[0] + frame.v60[2] * matPtr[6];
                frame.v54[1] = frame.v60[1] * matPtr[4] + frame.v60[0] * matPtr[1] + frame.v60[2] * matPtr[7];
                frame.v54[2] = frame.v60[1] * matPtr[5] + frame.v60[0] * matPtr[2] + frame.v60[2] * matPtr[8];
            }
            frame.v54[0] += matPtr[9];
            frame.v54[1] += matPtr[10];
            frame.v54[2] += matPtr[11];
            accPtr[0] += frame.v54[0] * halfF;
            accPtr[1] += frame.v54[1] * halfF;
            accPtr[2] += frame.v54[2] * halfF;
            matPtr += 12;
        }
        matPtr = frame.mats;
        ((int *)frame.v48)[0] = ((int *)entryPtr)[3];
        ((int *)frame.v48)[1] = ((int *)entryPtr)[4];
        ((int *)frame.v48)[2] = ((int *)entryPtr)[5];
        for (i = 0; i < 2; i++) {
            if (frame.v3C == frame.v48) {
                float t0 = frame.v48[1] * matPtr[3] + frame.v48[0] * matPtr[0] + frame.v48[2] * matPtr[6];
                float t1 = frame.v48[1] * matPtr[4] + frame.v48[0] * matPtr[1] + frame.v48[2] * matPtr[7];
                float t2 = frame.v48[1] * matPtr[5] + frame.v48[0] * matPtr[2] + frame.v48[2] * matPtr[8];
                frame.v3C[0] = t0;
                frame.v3C[1] = t1;
                frame.v3C[2] = t2;
            } else {
                frame.v3C[0] = frame.v48[1] * matPtr[3] + frame.v48[0] * matPtr[0] + frame.v48[2] * matPtr[6];
                frame.v3C[1] = frame.v48[1] * matPtr[4] + frame.v48[0] * matPtr[1] + frame.v48[2] * matPtr[7];
                frame.v3C[2] = frame.v48[1] * matPtr[5] + frame.v48[0] * matPtr[2] + frame.v48[2] * matPtr[8];
            }
            frame.v3C[0] += matPtr[9];
            frame.v3C[1] += matPtr[10];
            frame.v3C[2] += matPtr[11];
            accPtr[3] += frame.v3C[0] * halfF;
            accPtr[4] += frame.v3C[1] * halfF;
            accPtr[5] += frame.v3C[2] * halfF;
            matPtr += 12;
        }
        matPtr = frame.mats;
        for (i = 0; i < 2; i++) {
            accPtr[6] += matPtr[3] * halfF;
            accPtr[7] += matPtr[4] * halfF;
            accPtr[8] += matPtr[5] * halfF;
            matPtr += 12;
        }
        outer++;
        entryPtr += 6;
        accPtr += 9;
    } while (outer < 2);
    t = sCurrentGameTime - *(float *)((char *)arg0 + 0x1E8);
    flag = *(unsigned char *)(lbl_803467E8 + (lbl_8055F4A0 << 5) + 0x1C);
    if (flag != 0) {
        ratio = t / lbl_8055C4F0;
        if (ratio < -1.0f) {
            w = -1.0f;
        } else if (ratio > 1.0f) {
            w = 1.0f;
        } else if (ratio > 0.0f) {
            float p = -2.0f * ratio;
            p *= ratio;
            w = ratio * p + ((3.0f * ratio) * ratio);
        } else {
            float p = -2.0f * ratio;
            p *= ratio;
            w = ratio * p - ((3.0f * ratio) * ratio);
        }
    } else {
        w = t / lbl_8055C4F0;
    }
    if (flag != 0) {
        ratio = t / lbl_8055C4F4;
        if (ratio < -1.0f) {
            w2 = -1.0f;
        } else if (ratio > 1.0f) {
            w2 = 1.0f;
        } else if (ratio > 0.0f) {
            float p = -2.0f * ratio;
            p *= ratio;
            w2 = ratio * p + ((3.0f * ratio) * ratio);
        } else {
            float p = -2.0f * ratio;
            p *= ratio;
            w2 = ratio * p - ((3.0f * ratio) * ratio);
        }
    } else {
        w2 = t / lbl_8055C4F4;
    }
    frame.v30[2] = frame.acc[5] + w * (frame.acc[14] - frame.acc[5]);
    frame.v30[1] = frame.acc[4] + w * (frame.acc[13] - frame.acc[4]);
    frame.v30[0] = frame.acc[3] + w * (frame.acc[12] - frame.acc[3]);
    frame.v24[2] = frame.acc[2] + w2 * (frame.acc[11] - frame.acc[2]);
    frame.v24[1] = frame.acc[1] + w2 * (frame.acc[10] - frame.acc[1]);
    frame.v24[0] = frame.acc[0] + w2 * (frame.acc[9] - frame.acc[0]);
    frame.v18[2] = frame.acc[8] + w * (frame.acc[17] - frame.acc[8]);
    frame.v18[1] = frame.acc[7] + w * (frame.acc[16] - frame.acc[7]);
    frame.v18[0] = frame.acc[6] + w * (frame.acc[15] - frame.acc[6]);
    PSVECNormalize(frame.v18, frame.v18);
    b2 = *(float *)(lbl_803467E8 + (lbl_8055F4A4 << 5) + 0x18);
    a = *(float *)(lbl_803467E8 + (lbl_8055F4A0 << 5) + 0x18);
    *(float *)((char *)arg0 + 0xBC) = a + w * (b2 - a);
    buildLookAtMatrix(frame.v30, frame.v24, arg0, frame.v18);
}
#pragma pop

/* Snap both camera-path keyframe indices to frameIndex and clear the search hint. */ void Camera_ResetKeyframeIndices(int frameIndex) {
    /* Snap both camera-path keyframe indices to frameIndex and clear the search hint. */
#define sFromKey lbl_8055F4A0
#define sToKey lbl_8055F4A4
#define sSearchHint lbl_8055F4A8
    sFromKey = frameIndex;
    sToKey = frameIndex;
    invalidateIndex(&sSearchHint);
#undef sFromKey
#undef sToKey
#undef sSearchHint
}

extern char sMode19Transform[];
extern float lbl_80563C44, lbl_80563C48, lbl_80563C2C, lbl_80563C34, FLOAT_MINUS_TWO_POINT_FIVE, FLOAT_EIGHT_TENTHS;
extern float lbl_80563C98;
extern int getActiveRacerCount(void);
#pragma dont_inline on
/* Returns 1 when the camera mode is one of the chase/replay modes that get the
 * crash-volume crowd cheer (modes 4, 5, 6, 8, 9 and 23); 0 otherwise. */
/* True when the camera mode (+0x10 of the camera state) is one of the chase/replay modes 4, 5, 6, 8, 9 or 23, where the crash sound gives its level to the cheer3.sfx crowd cheer. */ int isCrowdCheerCameraMode(int cameraMode) {
    unsigned int modeBit = cameraMode - 4;
    int isCheerMode = 0;
    if (modeBit > 0x13)
        goto done;
    if (!((1U << modeBit) & 0x80037))
        goto done;
    isCheerMode = 1;
done:
    return isCheerMode;
}
#pragma dont_inline reset

extern float lbl_80563C20, lbl_80563C2C, lbl_80563C8C, lbl_80563C90, lbl_80563C94;
extern float mslSqrt(void*, float, float, float, float, float, float, float, float);
extern void snapPointToGround(void*, float, float, float, float, float, float, float);
extern void PSVECCrossProduct(void*, void*, void*);
extern double cos(float);
extern double sin(float);
struct InputVec {
    float a[4];
    float pad;
    void *b;
    float rest[10];
};
#pragma push
#pragma processor 750
void buildPathFrameTransform(void *out, int arg1, float t, float angle)
{
  const float *inp = (const float *) arg1;
  const float *b = *((const float *const *) (((const char *) inp) + 0x14));
  float vec[4];
  float rot[2];
  float scale;
  float xScaled;
  float yScaled;
  float rotation;
  float vx;
  float cosine;
  float sine;
  float temp;
  float temp2;
  temp = t * (b[2] - inp[2]);
  vec[0] = inp[2] + temp;
  vec[2] = inp[0] + (t * (b[0] - inp[0]));
  { __typeof__(inp[1]) t0 = inp[1], t1 = b[1]; vec[3] = t0 + (t * (t1 - t0)); }
  temp2 = b[3];
  vec[1] = inp[3] + (t * (temp2 - inp[3]));
  scale = 1.0f / (float) ((double (*)(double)) mslSqrt)((vec[0] * vec[0]) + (vec[1] * vec[1]));
  xScaled = vec[0] * scale;
  yScaled = vec[1] * scale;
  vec[0] = yScaled;
  vec[1] = -xScaled;
  rotation = (lbl_80563C8C * inp[10]) - lbl_80563C90;
  *((float *) (((char *) out) + 0x28)) = 0.0f;
  rot[0] = vec[2] + (vec[0] * rotation);
  rot[1] = vec[3] + (vec[1] * rotation);
  *((float *) (((char *) out) + 0x24)) = rot[0];
  *((float *) (((char *) out) + 0x2C)) = rot[1];
  ((void (*)(void *)) snapPointToGround)(((char *) out) + 0x24);
  *((float *) (((char *) out) + 0x28)) += lbl_80563C94;
  vx = vec[0];
  cosine = (float) cos(angle);
  sine = (float) sin(angle);
  *((float *) (((char *) out) + 0x10)) = 1.0f;
  *((float *) (((char *) out) + 0xC)) = 0.0f;
  *((float *) (((char *) out) + 0x14)) = 0.0f;
  vec[0] = (vx * cosine) - (vec[1] * sine);
  *((float *) (((char *) out) + 0x18)) = vec[0];
  vec[1] = (vx * sine) + (vec[1] * cosine);
  *((float *) (((char *) out) + 0x1C)) = 0.0f;
  *((float *) (((char *) out) + 0x20)) = vec[1];
  PSVECCrossProduct(((char *) out) + 0xC, ((char *) out) + 0x18, out);
}
#pragma pop
/* Initialize a temporary object, apply buildPathFrameTransform using sMode19Transform and the context value at +0x1C
   with constant parameters lbl_80563C20/lbl_80563C98, then release its resource and destroy the object. */
/* Camera boot helper: init a temporary line sampler, build a spline frame basis with buildPathFrameTransform from the path data and the sampler's +0x1C parameter, then release its resource and destroy it. */ void CameraInitSplineSampler(void) {
    struct Object {
        char pad2c[0x2C];
        void *context;
        char pad30[0x20];
        int resource;
        int field54;
        int field58;
    } object;
    initLineSampler(&object, 0, 0);
    buildPathFrameTransform(sMode19Transform, *(int *)((char *)object.context + 0x1C), lbl_80563C20, lbl_80563C98);
    if (object.resource != 0) {
        ((void (*)(int))freeNewArrayBlock)(object.resource);
    }
    object.resource = 0;
    destroySubobject(&object, 0);
}

void Camera_InitMode20Transform(void) {
    /* Build the mode-20 camera transform: sample the camera path at the current
     * distance, fall back to the path's first node when the sample has none, hand
     * node/fraction/view angle to the transform builder buildPathFrameTransform, then release
     * the sampler's sample buffer and destroy it. */
    #pragma push
    #pragma scheduling 603
    struct Sample {
        int node;
        float fraction;
        int tag;
        int padding;
    } sample;
    struct LineSampler {
        char pad2c[0x2C];
        void *path;
        char pad30[0x20];
        int sampleBuffer;
        int field54;
        int field58;
    } sampler;

    initLineSampler(&sampler, 0, 0);
    samplePathAtDistance((int *)&sample, &sampler, aiCountToDistance(lbl_80563C28));
    if (sample.node == 0) {
        sample.node = *(int *)((char *)sampler.path + 0x1C);
    }
    buildPathFrameTransform(sMode20Transform, sample.node, sample.fraction, lbl_80563C9C);
    if (sampler.sampleBuffer != 0) {
        ((void (*)(int))freeNewArrayBlock)(sampler.sampleBuffer);
    }
    sampler.sampleBuffer = 0;
    destroySubobject(&sampler, 0);
    #pragma pop
}

#pragma push
#pragma processor 750
extern int isArenaEventSlotInUse(int);
extern float lbl_80563C40, SHAKE_EASE, ORBIT_B_RADIUS, lbl_80563CA8, lbl_80563CAC, lbl_80563CB0, lbl_80563CB4, lbl_80563CB8;
 extern float dotProduct3(float,float,float,float,float,float);
   #pragma inline_depth(3)
  #pragma always_inline on
  #pragma inline_max_size 10000
  #pragma inline_max_total_size 10000
  static __inline void fn_80268E94_multiply(float *out, const float *a, const float *b) {
 float t0,t1,t2,t3,t4,t5,t6,t7,t8;
 if (out == a || out == b) {
 t0 = dotProduct3(b[0], a[0], b[3], a[1], b[6], a[2]);
 t3 = dotProduct3(b[0], a[3], b[3], a[4], b[6], a[5]);
 t6 = dotProduct3(b[0], a[6], b[3], a[7], b[6], a[8]);
 t1 = dotProduct3(b[1], a[0], b[4], a[1], b[7], a[2]);
 t4 = dotProduct3(b[1], a[3], b[4], a[4], b[7], a[5]);
 t7 = dotProduct3(b[1], a[6], b[4], a[7], b[7], a[8]);
 t2 = dotProduct3(b[2], a[0], b[5], a[1], b[8], a[2]);
 t5 = dotProduct3(b[2], a[3], b[5], a[4], b[8], a[5]);
 t8 = dotProduct3(b[2], a[6], b[5], a[7], b[8], a[8]);
 out[0] = t0;
 out[3] = t3;
 out[6] = t6;
 out[1] = t1;
 out[4] = t4;
 out[7] = t7;
 out[2] = t2;
 out[5] = t5;
 out[8] = t8;
 } else {
 out[0] = dotProduct3(b[0], a[0], b[3], a[1], b[6], a[2]);
 out[3] = dotProduct3(b[0], a[3], b[3], a[4], b[6], a[5]);
 out[6] = dotProduct3(b[0], a[6], b[3], a[7], b[6], a[8]);
 out[1] = dotProduct3(b[1], a[0], b[4], a[1], b[7], a[2]);
 out[4] = dotProduct3(b[1], a[3], b[4], a[4], b[7], a[5]);
 out[7] = dotProduct3(b[1], a[6], b[4], a[7], b[7], a[8]);
 out[2] = dotProduct3(b[2], a[0], b[5], a[1], b[8], a[2]);
 out[5] = dotProduct3(b[2], a[3], b[5], a[4], b[8], a[5]);
 out[8] = dotProduct3(b[2], a[6], b[5], a[7], b[8], a[8]);
 }
}
#pragma push
#pragma processor 750
void fn_80268E94(void *arg0, int arg1)
{
  float v[3];
  float rot[9];
  float strength;
  float elapsed;
  float freq;
  float t;
  float weight;
  float z;
  float y;
  float mag;
  float sn;
  float x;
  float cs;
  float one;
  int valid;
  int mode;
  if ((isArenaEventSlotInUse(arg1) == 0) && (isPhysicsReady() == 0))
  {
    mode = *((int *) (((char *) arg0) + 0x10));
    valid = 0;
    if (((mode >= 0) && (mode < 10)) || (mode == 14))
    {
      valid = 1;
    }
    if (valid)
    {
      elapsed = sCurrentGameTime - (*((float *) (((char *) arg0) + 0x158)));
      if (elapsed < lbl_80563C6C)
      {
        t = (lbl_80563C6C - elapsed) / lbl_80563C6C;
        if (t < lbl_80563C28)
        {
          weight = lbl_80563C28;
        }
        else if (t > lbl_80563C2C)
        {
          weight = lbl_80563C2C;
        }
        else if (t > lbl_80563C20)
        {
          float p = lbl_80563C30 * t;
          p *= t;
          weight = (t * p) + ((3.0f * t) * t);
        }
        else
        {
          float p = lbl_80563C30 * t;
          p *= t;
          weight = (t * p) - ((3.0f * t) * t);
        }
        strength = (*((float *) (((char *) arg0) + 0x154))) * weight;
        if (strength > SHAKE_EASE)
        {
          float f = ORBIT_B_RADIUS;
          float s, y1, z1, s3, x1, r;
          freq = lbl_80563CA8 * (lbl_80563CAC * elapsed);
          s = sin(freq * f);
          r = randFloatInRange(0, lbl_80563CB0, lbl_80563CB4);
          z1 = strength * (r + (s * lbl_80563CB8));
          freq = FLOAT_EIGHT_TENTHS * (lbl_80563CAC * elapsed);
          s = sin(freq * f);
          r = randFloatInRange(0, lbl_80563CB0, lbl_80563CB4);
          y1 = strength * (r + (s * lbl_80563CB8));
          s3 = sin((lbl_80563CAC * elapsed) * f);
          r = randFloatInRange(0, lbl_80563CB0, lbl_80563CB4);
          x1 = strength * (r + (s3 * lbl_80563CB8));
          v[1] = y1;
          v[2] = z1;
          v[0] = x1;
          mag = PSVECMag(&v[0]);
          if (mag > lbl_80563C40)
          {
            float scale = lbl_80563C2C / mag;
            float xx, yy, zz, ox, oy;
            x = scale * v[0];
            y = scale * v[1];
            z = scale * v[2];
            sn = sin(mag);
            cs = cos(mag);
            xx = x * x;
            yy = y * y;
            one = lbl_80563C2C - cs;
            zz = z * z;
            ox = one * x;
            oy = one * y;
            rot[0] = cs + (one * xx);
            rot[1] = (y * ox) + (sn * z);
            rot[3] = (y * ox) - (sn * z);
            rot[2] = (z * ox) - (sn * y);
            rot[4] = cs + (one * yy);
            rot[5] = (z * oy) + (sn * x);
            rot[6] = (z * ox) + (sn * y);
            rot[7] = (z * oy) - (sn * x);
            rot[8] = cs + (one * zz);
          }
          else
          {
            rot[0] = lbl_80563C2C; rot[1] = lbl_80563C20; rot[2] = lbl_80563C20;
            rot[3] = lbl_80563C20; rot[4] = lbl_80563C2C; rot[5] = lbl_80563C20;
            rot[6] = lbl_80563C20; rot[7] = lbl_80563C20; rot[8] = lbl_80563C2C;
          }
          {
            float *out = (float *) (((char *) arg0) + 0x58);
            float *a = (float *) (((char *) arg0) + 0x58);
            float *b = rot;
            float t0, t3, t6, t1, t4, t7, t2, t5, t8;
            if ((out == a) || (out == b))
            {
              t0 = dotProduct3(b[0], a[0], b[3], a[1], b[6], a[2]);
              t3 = dotProduct3(b[0], a[3], b[3], a[4], b[6], a[5]);
              t6 = dotProduct3(b[0], a[6], b[3], a[7], b[6], a[8]);
              t1 = dotProduct3(b[1], a[0], b[4], a[1], b[7], a[2]);
              t4 = dotProduct3(b[1], a[3], b[4], a[4], b[7], a[5]);
              t7 = dotProduct3(b[1], a[6], b[4], a[7], b[7], a[8]);
              t2 = dotProduct3(b[2], a[0], b[5], a[1], b[8], a[2]);
              t5 = dotProduct3(b[2], a[3], b[5], a[4], b[8], a[5]);
              t8 = dotProduct3(b[2], a[6], b[5], a[7], b[8], a[8]);
              out[0] = t0; out[3] = t3; out[6] = t6; out[1] = t1; out[4] = t4; out[7] = t7; out[2] = t2; out[5] = t5; out[8] = t8;
            }
            else
            {
              out[0] = dotProduct3(b[0], a[0], b[3], a[1], b[6], a[2]);
              out[3] = dotProduct3(b[0], a[3], b[3], a[4], b[6], a[5]);
              out[6] = dotProduct3(b[0], a[6], b[3], a[7], b[6], a[8]);
              out[1] = dotProduct3(b[1], a[0], b[4], a[1], b[7], a[2]);
              out[4] = dotProduct3(b[1], a[3], b[4], a[4], b[7], a[5]);
              out[7] = dotProduct3(b[1], a[6], b[4], a[7], b[7], a[8]);
              out[2] = dotProduct3(b[2], a[0], b[5], a[1], b[8], a[2]);
              out[5] = dotProduct3(b[2], a[3], b[5], a[4], b[8], a[5]);
              out[8] = dotProduct3(b[2], a[6], b[5], a[7], b[8], a[8]);
            }
          }
        }
      }
    }
  }
}

extern float SHAKE_GAIN, SHAKE_EASE, ORBIT_A_RADIUS, ORBIT_A_HEIGHT, ORBIT_SPIN_RATE, ORBIT_C_RATE, ORBIT_C_RATE_SLOPE, ORBIT_C_HEIGHT, ORBIT_C_HEIGHT_SLOPE, ORBIT_C_RADIUS, ORBIT_C_RADIUS_SLOPE, ORBIT_B_HEIGHT, CHEER_MAG_SCALE, CHEER_RAMP, CHEER_VOL_MIN, CROWD_MAG_SCALE;
extern char sUnrecognizedCameraTypePanicMsg[];
extern void advanceRegionGroupCursor(void *);
extern int updateArenaEventCamera(void *, int);
extern void captureCscriptKeyframe(void *);
extern void Camera_updateReplaySpin(void *);
extern void placeCameraMode9(void *);
extern void placeCameraMode10And16(int, void *);
extern void applyFlippedTransform(void *);
extern void updateCscriptMovieCamera(void *);
extern void applyDebugCameraTransform(void *);
extern void placeCameraMode18(void *);
extern void applyCameraViewMatrix(void *);
extern void applyCameraBlendTransform(void *);
extern void setCameraMode22Preset(void *);
extern int getActivePhysicsCommandFlags(void);
extern void placeCameraMode26(void *);
extern void updateCameraFromRegionGroupThunk(int, void *);
extern void placeCameraFromRegionGroup(void *, int);
extern void placeOrbitCamera(void *, float, float, float);
extern void placeCameraMode32(void *, int);
extern void Abend_Panic(char *, ...);
extern int isCrowdCheerCameraMode(int);
extern float SHAKE_GAIN, SHAKE_EASE, ORBIT_A_RADIUS, ORBIT_A_HEIGHT, ORBIT_SPIN_RATE, ORBIT_C_RATE, ORBIT_C_RATE_SLOPE, ORBIT_C_HEIGHT, ORBIT_C_HEIGHT_SLOPE, ORBIT_C_RADIUS, ORBIT_C_RADIUS_SLOPE, ORBIT_B_HEIGHT, CHEER_MAG_SCALE, CHEER_RAMP, CHEER_VOL_MIN, CROWD_MAG_SCALE, ORBIT_B_RADIUS;
#pragma scheduling invalid_target
/** Per-frame update of one camera record: rebuilds the working transform from
 * the followed subject's rotation and offset, flags mode/subject resets, eases
 * the shake amount, dispatches the camera-mode handler, captures a cscript
 * keyframe and runs the crowd-cheer volume ramp.  useViewIndex is set when the
 * camera's own view index should reach the renderer; camIndex is the slot.
 *
 * Mode dispatch on the camera's mode (+0x10): 0 placeCameraMode0, 1
 * placeCameraMode2Thunk, 2 placeCameraMode2, 3 applyFlippedTransform, 4-8 and
 * 23 setupCameraForMode (car chase camera, plus the replay spin), 9
 * placeCameraMode9, 10/16 placeCameraMode10And16, 11
 * updateCameraFromRegionGroupThunk, 12-15 placeCameraFromRegionGroup(1..4), 17
 * applyDebugCameraTransform, 18 placeCameraMode18, 19/20 copy the prebuilt
 * sMode19Transform/sMode20Transform, 21 applyCameraViewMatrix, 22
 * setCameraMode22Preset, 24 updateCscriptMovieCamera, 25
 * applyCameraBlendTransform, 26 placeCameraMode26 (mode 2 when the physics
 * command bit is clear), 27/28/30 placeOrbitCamera, 29/31
 * setupCameraForMode(7), 32 placeCameraMode32; anything else panics.
 * updateArenaEventCamera runs before the dispatch and keeps the frame for
 * itself (slow-motion event camera) when it returns nonzero. */
void updateCameraPerFrame(Camera *cam, unsigned char *useViewIndex, int camIndex)
{
  char *subject = (char *) ((Camera *) cam)->subjectObject;
  float rot[3];
  float *offVec = (float *) (subject + 0x30);
  float target;
  float bounded;
  float request;
  float ramp;
  float now;
  float magScale;
  float zero;
  float gz;
  float gy;
  float gx;
  *((R9_80267EF8 *) ((Camera *) cam)->xform0C0.m) = *((R9_80267EF8 *) (subject + 0x3c));
  ((Camera *) cam)->xform0C0.pos = *((V3_80267EF8 *) (subject + 0x60));
  gx = *((float *) (subject + 0x118));
  ((Camera *) cam)->v120[3] = gx;
  gy = *((float *) (subject + 0x11c));
  ((Camera *) cam)->v120[4] = gy;
  gz = *((float *) (subject + 0x120));
  ((Camera *) cam)->v120[5] = gz;
  ((Camera *) cam)->v120[0] = gx;
  ((Camera *) cam)->v120[1] = gy;
  ((Camera *) cam)->v120[2] = gz;
  {
    /* rot = (matrix at +0xC0) * (followed object's offset vector); the two branches are the
     * aliasing-safe and plain forms of the inlined 3x3-by-vector multiply (same shape as
     * Mtx3MultVec). rot and offVec never alias here, so the else form is the one that runs. */
    float *mtx = ((Camera *) cam)->xform0C0.m;
    if (rot == offVec)
    {
      float x, y, z;
      float m00, m10, m20, m01, m11, m21, m02, m12, m22;
      m10 = mtx[3]; m11 = mtx[4]; m12 = mtx[5]; m00 = mtx[0]; m01 = mtx[1]; m02 = mtx[2]; m20 = mtx[6]; m21 = mtx[7]; m22 = mtx[8];
      x = offVec[0]; y = offVec[1]; z = offVec[2];
      rot[0] = (z * m20) + ((x * m00) + (y * m10));
      rot[1] = (z * m21) + ((x * m01) + (y * m11));
      rot[2] = (z * m22) + ((x * m02) + (y * m12));
    }
    else
    {
      { float y, x, m0, m3, m6, z; m3 = mtx[3]; y = offVec[1]; m0 = mtx[0]; x = offVec[0]; m6 = mtx[6]; z = offVec[2]; rot[0] = (z * m6) + ((x * m0) + (y * m3)); }
      { float y, x, m1, m4, m7, z; m4 = mtx[4]; y = offVec[1]; m1 = mtx[1]; x = offVec[0]; m7 = mtx[7]; z = offVec[2]; rot[1] = (z * m7) + ((x * m1) + (y * m4)); }
      { float y, x, m2, m5, m8, z; m5 = mtx[5]; y = offVec[1]; m2 = mtx[2]; x = offVec[0]; m8 = mtx[8]; z = offVec[2]; rot[2] = (z * m8) + ((x * m2) + (y * m5)); }
    }
  }
  ((Camera *) cam)->xform0C0.pos.x = (((Camera *) cam)->xform0C0.pos.x) + rot[0];
  ((Camera *) cam)->xform0C0.pos.y = (((Camera *) cam)->xform0C0.pos.y) + rot[1];
  ((Camera *) cam)->xform0C0.pos.z = (((Camera *) cam)->xform0C0.pos.z) + rot[2];
  /* A change of mode or of followed subject that is not the specific 4 <-> 0x19 swap asks for a full
   * camera re-init next frame (reset flag +0x138). */
  if (((((Camera *) cam)->mode != ((Camera *) cam)->command) && ((((Camera *) cam)->mode != 4) || (((Camera *) cam)->command != 0x19))) && ((((Camera *) cam)->command != 4) || (((Camera *) cam)->mode != 0x19)))
  {
    ((Camera *) cam)->reset = 1;
  }
  advanceRegionGroupCursor(cam);
  if ((*((unsigned int *) &((Camera *) cam)->w144)) != (*((unsigned int *) &((Camera *) cam)->subjectObject)))
  {
    *((int *) &((Camera *) cam)->w144) = *((int *) &((Camera *) cam)->subjectObject);
    ((Camera *) cam)->b139 = 1;
    ((Camera *) cam)->reset = 1;
  }
  if ((((Camera *) cam)->reset) != 0)
  {
    invalidateIndex((int *) &((Camera *) cam)->h1EC);
  }
  ((Camera *) cam)->v040.x = ((Camera *) cam)->xform0C0.pos.x;
  ((Camera *) cam)->v040.y = ((Camera *) cam)->xform0C0.pos.y;
  ((Camera *) cam)->v040.z = ((Camera *) cam)->xform0C0.pos.z;
  if (isPhysicsReady() == 0)
  {
    /* Shake amount (+0x13C): SHAKE_GAIN times the followed truck's current speed, clamped to 1.
     * While the camera is not being (re)set the value eases toward that target, after a reset it
     * snaps to it. */
    target = (*((float *) ((char *) ((Camera *) cam)->subjectObject + 0x25d4)));
    target = SHAKE_GAIN * target;
    bounded = FLOAT_ONE;
    bounded = (bounded < target) ? (bounded) : (target);
    if ((((Camera *) cam)->reset == 0) && (((Camera *) cam)->b139 == 0))
    {
      ((Camera *) cam)->f13C = (((Camera *) cam)->f13C) + (SHAKE_EASE * (bounded - (((Camera *) cam)->f13C)));
    }
    else
    {
      ((Camera *) cam)->f13C = bounded;
    }
  }
  if (updateArenaEventCamera(cam, camIndex) == 0)
  {
    int mode = ((Camera *) cam)->mode;
    switch (mode)
    {
      case 0:
        placeCameraMode0(cam);
        break;

      case 1:
        placeCameraMode2Thunk(cam);
        break;

      case 2:
        placeCameraMode2(cam);
        break;

      case 3:
        applyFlippedTransform(cam);
        break;

      case 24:
        updateCscriptMovieCamera(cam);
        break;

      case 4:

      case 5:

      case 6:

      case 7:

      case 8:

      case 23:
        setupCameraForMode(mode, cam);
        if ((*((unsigned char *) (&sSpinActive))) != 0)
        {
          Camera_updateReplaySpin(cam);
        }
        break;

      case 9:
        placeCameraMode9(cam);
        break;

      case 10:

      case 16:
        placeCameraMode10And16(mode, cam);
        break;

      case 17:
        applyDebugCameraTransform(cam);
        *useViewIndex = 1;
        break;

      case 18:
        placeCameraMode18(cam);
        *useViewIndex = 1;
        break;

      case 21:
        applyCameraViewMatrix(cam);
        zero = FLOAT_ZERO;
        ((Camera *) cam)->v120[0] = zero;
        ((Camera *) cam)->v120[1] = zero;
        ((Camera *) cam)->v120[2] = zero;
        *useViewIndex = 1;
        break;

      case 25:
        applyCameraBlendTransform(cam);
        *useViewIndex = 1;
        break;

      case 22:
        setCameraMode22Preset(cam);
        break;

      case 26:
        if ((getActivePhysicsCommandFlags() >> 8) & 1)
        {
          placeCameraMode26(cam);
        }
        else
        {
          placeCameraMode2Thunk(cam);
        }
        break;

      case 11:
        updateCameraFromRegionGroupThunk(mode, cam);
        *useViewIndex = 1;
        break;

      case 12:
        placeCameraFromRegionGroup(cam, 1);
        break;

      case 13:
        placeCameraFromRegionGroup(cam, 2);
        break;

      case 14:
        placeCameraFromRegionGroup(cam, 3);
        break;

      case 15:
        placeCameraFromRegionGroup(cam, 4);
        break;

              case 19:
          {
            R9_80267EF8 *preset = (R9_80267EF8 *) sMode19Transform;
            *((R9_80267EF8 *) ((Camera *) cam)->transform.m) = *preset;
            ((Camera *) cam)->transform.pos = *((V3_80267EF8 *) ((char *) preset + 0x24));
          }
        break;

              case 20:
          {
            R9_80267EF8 *preset = (R9_80267EF8 *) sMode20Transform;
            *((R9_80267EF8 *) ((Camera *) cam)->transform.m) = *preset;
            ((Camera *) cam)->transform.pos = *((V3_80267EF8 *) ((char *) preset + 0x24));
          }
        break;

      case 27:
        placeOrbitCamera(cam, ORBIT_A_RADIUS, ORBIT_A_HEIGHT, ORBIT_SPIN_RATE);
        break;

      case 28:
        {
          float a, b, c;
          zero = FLOAT_ZERO;
          c = ORBIT_C_RATE + (zero * ORBIT_C_RATE_SLOPE);
          b = ORBIT_C_HEIGHT + (zero * ORBIT_C_HEIGHT_SLOPE);
          a = ORBIT_C_RADIUS + (zero * ORBIT_C_RADIUS_SLOPE);
          placeOrbitCamera(cam, a, b, c);
        }
        break;

      case 29:
        setupCameraForMode(7, cam);
        break;

      case 30:
        placeOrbitCamera(cam, ORBIT_B_RADIUS, ORBIT_B_HEIGHT, ORBIT_SPIN_RATE);
        break;

      case 31:
        setupCameraForMode(7, cam);
        break;

      case 32:
        placeCameraMode32(cam, camIndex);
        break;

      case 33:

      default:
        Abend_Panic(sUnrecognizedCameraTypePanicMsg, mode, camIndex);
        break;

    }

  }
  captureCscriptKeyframe(cam);
  ((Camera *) cam)->command = ((Camera *) cam)->mode;
  ((Camera *) cam)->f18C[2] = ((Camera *) cam)->fov;
  if (((isCrowdCheerCameraMode(((Camera *) cam)->mode) != 0) && ((((Camera *) cam)->reset) == 0)) && ((((Camera *) cam)->b139) == 0))
  {
    float thresh;
    /* Crowd cheer for the crash sound: ramp down from the crash limit (+0x1F0) over CHEER_RAMP,
     * scale by the followed object's crash magnitude and CROWD_MAG_SCALE, ease the request out over
     * half a second (cubic in/out, clamped to [-1, 1]) and only ever raise the camera's level
     * (+0x154) while it beats the current one; that level's timestamp is +0x158. */
    now = sCurrentGameTime;
    magScale = CHEER_MAG_SCALE * CROWD_MAG_SCALE;
    request = FLOAT_ONE;
    request = (request < (((((Camera *) cam)->f1F0[0]) - now) / ((now - CHEER_RAMP) - now))) ? (request) : ((((((Camera *) cam)->f1F0[0]) - now) / ((now - CHEER_RAMP) - now)));
    request = (request > FLOAT_ZERO) ? (request) : (FLOAT_ZERO);
    ramp = FLOAT_ZERO + (request * FLOAT_ONE);
    target = PSVECMag(((char *) ((Camera *) cam)->subjectObject) + 0x26b4);
    target = target * magScale;
    request = CHEER_RAMP;
    request = (request < target) ? (request) : (target);
    request = ramp * request;
    bounded = ((((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND) < FLOAT_MINUS_ONE)) ? (FLOAT_MINUS_ONE) : ((((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND) > FLOAT_ONE) ? (FLOAT_ONE) : ((((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND) > FLOAT_ZERO) ? ((((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND) * ((FLOAT_MINUS_TWO * ((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND)) * ((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND))) + ((FLOAT_THREE * ((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND)) * ((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND))) : ((((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND) * ((FLOAT_MINUS_TWO * ((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND)) * ((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND))) - ((FLOAT_THREE * ((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND)) * ((HALF_SECOND - (now - (((Camera *) cam)->startTime))) / HALF_SECOND)))));
    thresh = (((Camera *) cam)->volume) * bounded;
    if ((request > CHEER_VOL_MIN) && (request > thresh))
    {
      ((Camera *) cam)->startTime = now;
      ((Camera *) cam)->volume = request;
    }
  }
  else
  {
    ((Camera *) cam)->volume = ((Camera *) cam)->startTime = FLOAT_ZERO;
  }
}
void computeCameraTransformForMode(int idx, unsigned int sel, int *out, float *outf) {
#pragma use_lmw_stmw off
    Rec2_80269BB0 r;
    Rec2_80269BB0 *p = (Rec2_80269BB0 *)lbl_80499080 + idx;
    COPYF(w0); COPYF(w4); COPYF(f8); COPYF(fc);
    COPYF(w0); COPYF(w4); COPYF(f8); COPYF(fc);
    COPYF(w10); COPYF(w14); COPYF(w18); COPYF(w1c);
    COPYF(w20); COPYF(w24); COPYF(w28); COPYF(w2c);
    COPYF(w30); COPYF(w34); COPYF(w38); COPYF(w3c);
    COPYF(w40); COPYF(w44); COPYF(w48); COPYF(w4c);
    COPYF(w50); COPYF(w54); COPYF(w58); COPYF(w5c);
    COPYF(w60); COPYF(w64); COPYF(w68); COPYF(w6c);
    COPYF(w70); COPYF(w74); COPYF(w78);
    COPYF(w7c); COPYF(w80); COPYF(w84); COPYF(w88);
    COPYF(w8c); COPYF(w90); COPYF(w94); COPYF(w98);
    COPYF(w9c); COPYF(wa0); COPYF(wa4); COPYF(wa8);
    COPYF(wac); COPYF(wb0); COPYF(wb4); COPYF(wb8);
    COPYF(fbc);
    COPYF(wc0); COPYF(wc4); COPYF(wc8); COPYF(wcc);
    COPYF(wd0); COPYF(wd4); COPYF(wd8); COPYF(wdc);
    COPYF(we0); COPYF(we4); COPYF(we8); COPYF(wec);
    COPYF(wf0); COPYF(wf4); COPYF(wf8); COPYF(wfc);
    COPYF(w100); COPYF(w104); COPYF(w108); COPYF(w10c);
    COPYF(w110); COPYF(w114); COPYF(w118); COPYF(w11c);
    COPYF(w120); COPYF(w124); COPYF(w128); COPYF(w12c);
    COPYF(w130); COPYF(w134);
    COPYF(b138); COPYF(b139);
    COPYF(f13c);
    COPYF(w140); COPYF(w144); COPYF(w148); COPYF(w14c);
    COPYF(w150);
    COPYF(f154); COPYF(f158); COPYF(f15c);
    COPYF(w160); COPYF(w164); COPYF(w168);
    COPYF(f16c); COPYF(f170); COPYF(f174);
    COPYF(w178); COPYF(w17c);
    COPYF(f180); COPYF(f184); COPYF(pad188);
    COPYF(f18c); COPYF(f190); COPYF(f194);
    COPYF(f198); COPYF(f19c); COPYF(f1a0);
    COPYF(w1a4); COPYF(w1a8); COPYF(w1ac); COPYF(w1b0);
    COPYF(w1b4); COPYF(w1b8); COPYF(w1bc); COPYF(w1c0);
    COPYF(w1c4); COPYF(w1c8); COPYF(w1cc); COPYF(w1d0);
    COPYF(f1d4);
    COPYF(w1d8); COPYF(w1dc); COPYF(w1e0); COPYF(w1e4);
    COPYF(w1e8);
    COPYF(h1ec);
    COPYF(f1f0); COPYF(f1f4);
    COPYF(w1f8); COPYF(w1fc); COPYF(w200); COPYF(w204);
    COPYF(w208); COPYF(w20c); COPYF(w210); COPYF(w214);
    COPYF(w218); COPYF(w21c); COPYF(w220); COPYF(w224);
    r.w4 = 0x15;
    r.w10 = sel;
    r.b138 = 1;
    switch (sel) {
    case 0: placeCameraMode0(&r); break;
    case 1: placeCameraMode2Thunk(&r); break;
    case 2: fn_80274268(&r); break;
    case 4:
    case 5: setupCameraForMode(sel, &r); break;
    case 11:
    case 17: Abend_Log(lbl_803468F8); break;
    default: break;
    }
    out[0] = r.w58; out[1] = r.w5c; out[2] = r.w60;
    out[3] = r.w64; out[4] = r.w68; out[5] = r.w6c;
    out[6] = r.w70; out[7] = r.w74; out[8] = r.w78;
    out[9] = r.w7c; out[10] = r.w80; out[11] = r.w84;
    *outf = r.fbc;
}

/* Request a camera mode: record the wanted mode on the indexed camera,
 * then apply the state through the region-gate helper. */
void requestCameraMode(int value, int objectIndex, int state) {
    ((Camera *)getCameraRecord(objectIndex))->wantedMode = value;
    setRegionGateIfPrimary(objectIndex, state);
}

#pragma pop

#pragma dont_inline on
/* Point the indexed camera at the object with index subjectIndex. */
/* Ask the camera with index cameraIndex to follow the object with index subjectIndex. */ void cameraSetWantedSubject(int subjectIndex, int cameraIndex) {
    ((Camera *)getCameraRecord(cameraIndex))->wantedSubject = subjectIndex;
}
extern void setRegionGateIfPrimary(int, int);
extern void initLineSampler(void *, int, int);
extern float aiCountToDistance(float);
extern void samplePathAtDistance(int *, void *, float);
extern void freeNewArrayBlock(void);
extern void destroySubobject(void *, int);
extern void buildPathFrameTransform(void *, int, float, float);
extern float lbl_80563C28;
extern float lbl_80563C9C;
extern char sMode20Transform[];
#pragma push
#pragma scheduling invalid_target
/* Fetch and clear the pending track-selection delta for the given player slot. */
/* Fetch and clear the pending track-selection delta for the given player slot. */ int takePendingTrackDelta(int slotIndex) {
    int pendingDelta = pendingTrackDeltas[slotIndex];
    pendingTrackDeltas[slotIndex] = 0;
    return pendingDelta;
}
#pragma pop
/* Queue a backward (-1) track-selection delta for the given player slot. */ void queueTrackDeltaBackward(int slotIndex) {
    /* Queue a backward (-1) track-selection delta for the given player slot. */
    pendingTrackDeltas[slotIndex] = -1;
}

extern void getRealCarRecordCount(void);
extern int pendingTrackDeltas[];
/* Queue a forward (+1) track-selection delta for the given player slot. */
/* Queue a forward (+1) track-selection delta for the given player slot. */ void queueTrackDelta(int slotIndex) {
    pendingTrackDeltas[slotIndex] = 1;
}

/* Tail-call alias: forwards to getRealCarRecordCount, passing through the car-info count in r3. */
/* Tail-call alias: forwards to getRealCarRecordCount (count of real car records past CarMgrTail.realCount), passing r3 through unchanged. */ void getRealCarRecordCountAlias(void) {
    getRealCarRecordCount();
}

#pragma scheduling invalid_target
#pragma scheduling on
/* Set a camera's 4x3 view matrix and its matching view angle. */ void Camera_SetViewMatrix(const int *srcMatrix, int cameraIndex, float angle) {
    int *viewMatrix;
    viewMatrix = (int *)((char *)lbl_80499080 + cameraIndex * 0x228 + 0x1a4);
    viewMatrix[0] = srcMatrix[0];
    viewMatrix[1] = srcMatrix[1];
    viewMatrix[2] = srcMatrix[2];
    viewMatrix[3] = srcMatrix[3];
    viewMatrix[4] = srcMatrix[4];
    viewMatrix[5] = srcMatrix[5];
    viewMatrix[6] = srcMatrix[6];
    viewMatrix[7] = srcMatrix[7];
    viewMatrix[8] = srcMatrix[8];
    viewMatrix[9] = srcMatrix[9];
    viewMatrix[10] = srcMatrix[10];
    viewMatrix[11] = srcMatrix[11];
    *(float *)(viewMatrix + 12) = angle;
}
#pragma cplusplus reset
/* Return the index of the object the given camera is following (Camera.subject at +0x20). */
int getCameraSubject(int cameraIndex) {
    return ((Camera *)getCameraRecord(cameraIndex))->subject;
}
void *getCameraRecord();
/* Return the active mode (Camera.mode at +0x10) of the given camera: 0..0x21, 10 = unset. */
int getCameraMode(int cameraIndex) {
    return ((Camera *)getCameraRecord(cameraIndex))->mode;
}
/* Return a pointer to the primary camera's transform matrix (camera 0); callers use
   its +0x24 position as the world-space reference for distance sorting and marker
   fading. */
int getPrimaryCameraTransform(void) {
    return (int)&((Camera *)getCameraRecord())->transform;
}
/* Returns lbl_8055F488: nonzero while a camera spin (Camera_updateReplaySpin) is in
 * progress. */
char isReplaySpinActive(void) {
    return lbl_8055F488;
}

extern float SHAKE_GAIN, lbl_80563C2C, lbl_80563C20, sCurrentGameTime;
#pragma push
#pragma scheduling on
/* After a truck respawns, snap the state of the camera following it: arm the
 * one-shot reset flags, clamp the speed-based shake to the truck's current
 * speed, clear the crash-sound level and snapshot the transform and FOV. */
void resetCameraFollowState(void *subject) {
    int cameraIndex = 0;
    while (cameraIndex < CAMERA_COUNT) {
        Camera *cam = (Camera *)getCameraRecord(cameraIndex);
        if (cam->subjectObject == subject) {
            char *followedObject;
            volatile unsigned int *src;
            volatile unsigned int *dst;
            unsigned int one;
            float shakeLimit;
            float subjectSpeed;
            register float shake;
            float silentLevel;
            float savedValue;
            unsigned int word1;
            unsigned int word0;
            unsigned int word3;
            unsigned int word2;
            unsigned int word5;
            unsigned int word4;
            unsigned int word7;
            unsigned int word6;
            unsigned int word8;
            unsigned int word10;
            unsigned int word9;
            unsigned int word11;
            one = 1;
            shakeLimit = 0.03f;
            *(volatile unsigned char *)&cam->b139 = one;
            shake = 1.0f;
            *(volatile unsigned char *)&cam->reset = one;
            followedObject = *(char * volatile *)&cam->subjectObject;
            subjectSpeed = *(float *)(followedObject + 0x25d4);
            shakeLimit = shakeLimit * subjectSpeed;
            shake = shake < shakeLimit ? shake : shakeLimit;
            cam->f13C = shake;
            silentLevel = lbl_80563C20;
            cam->volume = silentLevel;
            cam->startTime = silentLevel;
            src = (volatile unsigned int *)((char *)cam + 0x58);
            dst = (volatile unsigned int *)((char *)cam + 0x1f8);
            word0 = src[0];
            word1 = src[1];
            dst[0] = word0;
            dst[1] = word1;
            src = (volatile unsigned int *)((char *)cam + 0x60);
            dst = (volatile unsigned int *)((char *)cam + 0x200);
            word2 = src[0];
            word3 = src[1];
            dst[0] = word2;
            dst[1] = word3;
            src = (volatile unsigned int *)((char *)cam + 0x68);
            dst = (volatile unsigned int *)((char *)cam + 0x208);
            word4 = src[0];
            word5 = src[1];
            dst[0] = word4;
            dst[1] = word5;
            src = (volatile unsigned int *)((char *)cam + 0x70);
            dst = (volatile unsigned int *)((char *)cam + 0x210);
            word6 = src[0];
            word7 = src[1];
            dst[0] = word6;
            dst[1] = word7;
            src = (volatile unsigned int *)((char *)cam + 0x78);
            dst = (volatile unsigned int *)((char *)cam + 0x218);
            word8 = src[0];
            dst[0] = word8;
            src = (volatile unsigned int *)((char *)cam + 0x7c);
            dst = (volatile unsigned int *)((char *)cam + 0x21c);
            word9 = src[0];
            word10 = src[1];
            dst[0] = word9;
            dst[1] = word10;
            src = (volatile unsigned int *)((char *)cam + 0x84);
            dst = (volatile unsigned int *)((char *)cam + 0x224);
            word11 = src[0];
            dst[0] = word11;
            savedValue = cam->fov;
            cam->f1F0[1] = savedValue;
            savedValue = sCurrentGameTime;
            cam->f1F0[0] = savedValue;
            return;
        }
        cameraIndex++;
    }
}
#pragma pop
    extern void computeCameraTransformForMode(int, unsigned int, int *, float *);
/* Tail-call thunk that forwards cameraIndex, modeSelector, outTransform and outFov
 * unchanged to computeCameraTransformForMode. */
void computeCameraTransformForModeThunk(int cameraIndex, unsigned int modeSelector, int *outTransform, float *outFov) {
    computeCameraTransformForMode(cameraIndex, modeSelector, outTransform, outFov);
}

#pragma scheduling on
/* Copies camera `cameraIndex`'s current transform (3x3 rotation + position,
 * 12 words) to `outTransform` and its field of view to `outFov`. */
void Camera_GetTransformAndFov(int cameraIndex, int *outTransform, float *outFov) {
    struct WordPair { int a; int b; };
    Camera *cam = (Camera *)sCameras + cameraIndex;
    struct WordPair *src = (struct WordPair *)&cam->transform;
    struct WordPair *dst = (struct WordPair *)outTransform;
    int *srcWords = (int *)src;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    outTransform[8] = srcWords[8];
    *(struct WordPair *)(outTransform + 9) = *(struct WordPair *)(srcWords + 9);
    outTransform[11] = srcWords[11];
    *outFov = cam->fov;
}
extern float cameraScaleMultiplier;
extern float lbl_80563C6C;
extern float lbl_80499980[8];
extern float lbl_80563C20;
void updateCameraPerFrameThunk(void) {
    ((void (*)(void))updateCameraPerFrame)();
}

/* Read back one camera slot's countdown timer, bounds-checked; 0.0f when out of range. */
float Camera_GetTimer(int cameraIndex) {
    if (cameraIndex >= 0 && (unsigned int)cameraIndex < 8U) {
        return sCameraTimers[cameraIndex];
    }
    return FLOAT_ZERO;
}

/* Set the global camera scale multiplier (cameraScaleMultiplier) used in camera
 * value calculations; resetViewToDefaults resets it. */
void setCameraScaleMultiplier(float scale) {
    cameraScaleMultiplier = scale;
}

/* Camera callback: set the 0.5s crash-volume timer of the camera named by
 * *indexPtr, unless the index is out of range. */
int Camera_SetTimerToHalf(int *indexPtr) {
    int cameraIndex = *indexPtr;
    if (cameraIndex >= 0 && (unsigned int)cameraIndex < 8U) {
        sCameraTimers[cameraIndex] = HALF_SECOND;
    }
    return 4;
}
extern float lbl_80563C20;
extern int pendingTrackDeltas[];

