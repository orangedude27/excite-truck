#include <stdarg.h>
#pragma cplusplus on
class T746D0 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual int v9();
};
 struct Dummy_80174794 {
     virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
     virtual void f4(); virtual void f5(); virtual int f6(int);
 };
 /* Readable alias: the car manager's virtual slot table; f6(slot) says the slot is
    an active opponent car. */
 typedef Dummy_80174794 CarManagerSlots;
 struct ParamEntry_8017353C {
     int kind;
     const char *name;
     void *ptr;
     inline ParamEntry_8017353C() {}
     inline ParamEntry_8017353C(int k, const char *n, void *p) : kind(k), name(n), ptr(p) {}
 };
 #pragma cplusplus reset
/* A colour as the CPU keeps it: 0xAARRGGBB.  The FIFO writer (drawFifoTriangles)
   rotates it left 8 to put GX's R,G,B,A byte order on the bus. */
typedef unsigned int RgbaColor;
/* A vertex for the indexed-triangle writer DrawList_SubmitTriangles: position (pos),
   colour (w) and one texture coordinate (a = S, b = T). */
typedef struct { float pos[3]; RgbaColor w; float a, b; } Elem_801720FC;
typedef struct { float m[12]; float v[3]; } Fn8017431CCam;
typedef union { unsigned long long ull; float f[2]; } Fn8017431CPair;
typedef struct { float a[9]; } Mat3f;
typedef struct { float a[3]; } Vec3f;
typedef struct { Mat3f m; Vec3f pos; Vec3f v; } Fn8017431CFrame;
typedef struct { int zero; short mark; } Fn8017431CMark;
typedef struct { float a, b; } Fn8017431CV2;
typedef struct { void *pad[8]; int (*m20)(void *, int); void *pad2[3]; void (*m30)(void *, int); } Fn80176040VT;
 typedef struct { Fn80176040VT *vt; } Fn80176040Obj;
    typedef struct { Mat3f m; Vec3f pos; Vec3f v; int zero; short mark; } Fn8017431CFrame2;
   /* One entry of the effect table built by fn_8017353C: a count, a name in
      sSubtaskMgrStrings and an owner pointer into the object. */
   typedef struct { int n; char *a; char *b; } Ent_8017353C;
extern float PSQUATMultiply(void *, void *);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#define FOURCC_PCAR 0x50434152 /* 'PCAR' player truck, stored at +0x10 of a car resource */
extern void *getRegisteredObject();
extern void resetAnimPlayer();
extern float fltNegOne;
/* A Sound object (created by createSoundObject). Its update (Sound3D_update) acts on
   the request flags below and keeps +0x19 set while the sound is running, so
   callers ask for a sound by testing +0x19 and then setting +0x49. */
typedef struct Sound {
    char pad19[0x19];
    unsigned char active;       /* +0x19: kept set while the sound is running */
    char pad1A[0x49 - 0x1A];
    unsigned char play;         /* +0x49: play request, cleared by the update */
    unsigned char stop;         /* +0x4A: stop request */
    unsigned char loop;         /* +0x4B: play mode: loop rather than play once */
    unsigned char stopOnce;     /* +0x4C: stop when the current play ends */
} Sound;

/* A message key with the text it resolved to, cached until the message table
   changes (cacheGeneration): initLocalizedMessage stores the key, resolveLocalizedMessage resolves it
   and stamps the current table, getLocalizedText looks a key up. */
typedef struct CachedMessage {
    const char *key;            /* +0x00 */
    char *text;                 /* +0x04 */
    unsigned int tag;           /* +0x08: the table stamp, ~it while unresolved */
} CachedMessage;

/* Crush-mode round state, embedded in the "crushmaster" object (createCrushMaster)
   at +0x1AC and built by fn_8017353C.  The ten text cells are the results
   overlay's fields; updateCrushRoundResults refills them every frame and fn_80173ACC
   writes the last three. */
 #define CRUSH_ROUND_ENDED 2 /* round.state: results shown, awaiting finish (isCrushRoundEnded) */
 typedef struct CrushRoundState {

    int state;                  /* +0x00: 0 idle, 1 running, 2 ended, 4 scored */
    float time;                 /* +0x04: game time the round began, -1.0 unused */
    unsigned char active;       /* +0x08 */
    unsigned char flag9;        /* +0x09: resume the results animation */
    char padA[2];
    void **animPlayer;          /* +0x0C: DSA player holding the round's cues */
    unsigned char flag10;       /* +0x10: hide the time-bonus text */
    char pad11[3];
    Sound *sound14; Sound *sound18; Sound *sound1C;
    unsigned char flag20;       /* +0x20 */
    char pad21[3];
    Sound *sound24; Sound *sound28; Sound *sound2C;
    char bonusText[0x14];       /* +0x30: bonus score, comma grouped */
    char countText[0x14];       /* +0x44: time bonus counting up, "%d" */
    char captionText[0x14];     /* +0x58: ResultsOverlay:TIME_BONUS_CAPS */
    char totalText[0x14];       /* +0x6C: total score, comma grouped */
    char rankText[0xA];         /* +0x80: grade letter, "-" when unranked */
    char scoreText[0x14];       /* +0x8A: score without the time bonus */
    char timeText[0x14];        /* +0x9E: time bonus left, as a clock */
    char textB2[0x14];          /* +0xB2 */
    char textC6[0x14];          /* +0xC6 */
    char textDA[0x14];          /* +0xDA: non-empty picks sound2C over sound28 */
    char padEE[6];
    int animIndex;              /* +0xF4: the round's cue in the animation player */
    int counters[4];            /* +0xF8: cue flags: abort, step, pause, finish */
} CrushRoundState;

#pragma cplusplus on
/* Anything the game frees through its vtable: the first slot is destroy(1)
   (destruct and free) / destroy(0) (destruct only). */
class Destroyable {
public:
    virtual void destroy(int deleteFlag);
};
/* The "crushmaster" object: 0x2BC bytes allocated by createCrushMaster under the name
   "crushmaster", vtable lbl_80331018.  It runs crush mode - the results overlay
   (round), its two textures and the prerace sound.  Only the fields the code in
   this file names are given here. */
typedef struct CrushMaster {
    void *vtable;               /* +0x000: lbl_80331018 */
    void *buffer;               /* +0x004: the 16-byte buffer at +0x10 */
    int bufferUsed;             /* +0x008 */
    int bufferSize;             /* +0x00C: 0x10 */
    char taskBuffer[0x10];      /* +0x010 */
    char pad20[0x198 - 0x20];
    int radarTexture;           /* +0x198: the "ovradar.tex" texture */
    char pad19C[0x1AC - 0x19C];
    CrushRoundState round;      /* +0x1AC: the results overlay's state */
    Destroyable *preraceSound;  /* +0x2B4: the "chal_prerace.sfx" sound */
    unsigned char flag2B8;      /* +0x2B8 */
} CrushMaster;
#pragma cplusplus reset
extern double mslSqrt(float), cos(double), sin(double);
extern float randFloatInRange(int,float,float);
extern unsigned long long fn_80171FF0(void *,int,float,float);
extern int fn_80171EF8(const void *,const void *);
extern float s_floatEpsilon[];
#pragma push
#pragma small_data off
extern char lbl_80330F54[];
extern char lbl_804303B8[];
#pragma pop
extern float sCurrentGameTime,lbl_80561A38,lbl_80561A78,lbl_80561A80,lbl_80561AB4,lbl_80561ABC,lbl_80561AC8,lbl_80561AF8,lbl_80561AFC,lbl_80561B00,lbl_80561B04,lbl_80561B08,lbl_80561B0C;

#pragma cplusplus on
class TObj4C {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16();
    virtual void v4C();
};
#pragma cplusplus reset

/* Callback wrapper (like firePendingTriggersCallback below): forward to noopEmptyTriggerHandler with the
 * pointer backed up to its enclosing structure (userData - 4).  noopEmptyTriggerHandler is
 * one of the same family of handlers but the game left it empty: its body is a
 * single blr. */
/* Callback wrapper: forward to the game-left-empty handler noopEmptyTriggerHandler with the pointer backed up to its enclosing structure (userData - 4). */ void callEmptyHandlerCallback(int userData) { noopEmptyTriggerHandler(userData - 4); }

/* Callback wrapper: forward to firePendingTriggers with the pointer backed up to its enclosing structure (userData - 4). */
/* Callback wrapper: forwards to firePendingTriggers with the pointer backed up to its enclosing structure (userDataPtr - 4). */ void firePendingTriggersCallback(int userDataPtr) { firePendingTriggers(userDataPtr - 4); }

/* Callback wrapper: forward to resetTriggerFiredFlags with the pointer backed up to its enclosing structure (userData - 4). */
/* Callback wrapper: forwards to firePendingTriggers' reset helper with the pointer backed up to its enclosing structure (userDataPtr - 4). */ void resetTriggerFiredFlagsCallback(int userData) { resetTriggerFiredFlags(userData - 4); }

/* Callback wrapper: forward to loadTechDemoActZones with the pointer backed up to its enclosing structure (userData - 4). */
/* Callback wrapper: forward to loadTechDemoActZones with the pointer backed up to its enclosing structure (userData - 4). */ void loadTechDemoActZonesCallback(int userData) { loadTechDemoActZones(userData - 4); }

/* Callback wrapper (like callEmptyHandlerCallback above): hand the callback's userData to
 * noopEmptyTriggerHandlerB backed up to its enclosing structure (userData - 4).  Like
 * noopEmptyTriggerHandler, noopEmptyTriggerHandlerB is one of these handlers that the game left empty:
 * its body is a single blr, so this wrapper does nothing at runtime. */
/* Callback wrapper: forward to the game-left-empty handler noopEmptyTriggerHandlerB with userData backed up to its enclosing structure (userData - 4); does nothing at runtime. */ void callEmptyHandlerCallbackB(int userData) { noopEmptyTriggerHandlerB(userData - 4); }

/* Return nonzero if the indexed record has a nonzero flag at offset 0x20 + LFO table index (+0x30). */
/* Report whether the controller mapped to the given pad index currently has pressed the button whose offset is field-offset table entry 12 (0 when the pad is unavailable or the button is up). */ int isPadAction12Pressed(int padIndex) {
    unsigned char padRecord[0x68];
    int fieldOffset;
    int pressed = 0;
    if (copyPadStateRecord(padRecord, padIndex) != 0) {
        fieldOffset = *(int *)(getPadFieldOffsets() + 0x30);
        if (*(padRecord + 0x20 + fieldOffset) != 0)
            pressed = 1;
    }
    return pressed;
}

/* Calls fn_8018F76C for indices 0..3 on the object/context returned by getRegisteredObject. */
void updateTruckEffectSlots(int truckIndex) {
#define GetContext getRegisteredObject
#define ApplySlot fn_8018F76C
    void *context = GetContext();
    int index = 0;
    do {
        ApplySlot((int)context, index);
        index++;
    } while (index < 4);
#undef GetContext
#undef ApplySlot
}

#pragma dont_inline on
/* Returns 1 if the 2D point (x, z) is inside the global bound-set area container. */ int isPointInBoundSet(void *point) {
    extern int pointInContainer(int, float, float);
    extern int gBoundSetContainer;

    /* Returns 1 if a global spatial container exists and the given 2D point hits it. */
    int hit = 0;

    if (gBoundSetContainer != 0 && pointInContainer(gBoundSetContainer, *(float *)point, *(float *)((char *)point + 4)) != 0) {
        hit = 1;
    }

    return hit;
}

int isPositionClear(void *__restrict point) {
    extern int fn_802B04D4(float *);
    extern int pointInContainer(int, float, float);
    extern int gBoundSetContainer;
    float z = *(float *)((char *)point + 4);
    float position[3];

    /* Return 1 when the 2D point (x, z) is clear: rejected if the play-area check fires or the point is inside the global bound-set container. */
    position[0] = *(float *)point;
    position[1] = 10.0f;
    position[2] = z;
    if (fn_802B04D4(position)) return 0;
    if (gBoundSetContainer && pointInContainer(gBoundSetContainer, *(float *)point, *(float *)((char *)point + 4))) return 0;
    return 1;
}

/* Return whether the car in the given slot is the player's truck: its resource
 * (getRegisteredObject, with the slot index forwarded in r3) has the 'PCAR' magic at +0x10. */
/* Return 1 when the car in slot carIndex is the player's truck: look the slot up in the registered-object table (the index reaches getRegisteredObject implicitly in r3, since it is declared without a prototype here) and test the 'PCAR' resource magic at +0x10. */ int isPlayerTruck(int carIndex) {
    return *(int *)((char *)getRegisteredObject() + 0x10) == FOURCC_PCAR;
}

extern float lbl_80561A3C, fltOne;
#pragma processor 750
#pragma use_lmw_stmw off
int fn_80171EF8(const void *arg0, const void *arg1) {
    struct Vec2 {
        float x;
        float y;
    };
    const struct Vec2 *a = (const struct Vec2 *)arg0;
    const struct Vec2 *b = (const struct Vec2 *)arg1;
    double point;
    struct Vec2 diff;
    float distance;
    float limit;
    float step;
    float t;

    diff.y = a->y - b->y;
    diff.x = a->x - b->x;
    distance = (float)mslSqrt(diff.x * diff.x + diff.y * diff.y);
    step = lbl_80561A3C / distance;
    limit = fltOne - step;
    t = step;
    while (t < limit) {
        struct Vec2 sample;
        float dy = b->y - a->y;
        float dx = b->x - a->x;
        float temp;
        temp = a->y + t * dy;
        sample.y = temp;
        sample.x = a->x + t * dx;
        point = *(double *)&sample;
        if (isPositionClear(&point) == 0) {
            return 0;
        }
        t += step;
    }
    return 1;
}

#pragma push
#pragma processor 750
unsigned long long fn_80171FF0(void *arg0, int arg1, float angle, float step)
{
  extern float randFloatInRange(int, float, float);
  extern double cos(double);
  extern double sin(double);
  extern int isPositionClear(void *);
  float pos[2];
  float off[2];
  float rad;
  float c;
  float s;
  float x;

  while (arg1-- > 0)
  {
    float y;
    off[0] = angle;
    off[1] = 0.0f;
    rad = randFloatInRange(3, 0.0f, 6.2831855f);
    x = off[0];
    c = (float)cos(rad);
    s = (float)sin(rad);
    pos[0] = ((float *)arg0)[0];
    y = off[1];
    off[1] = x * s + y * c;
    off[0] = off[0] * c - y * s;
    pos[1] = ((float *)arg0)[1] + off[1];
    pos[0] = pos[0] + off[0];
    if (isPositionClear(pos) != 0)
    {
      break;
    }
    angle += step;
  }

  return *((unsigned long long *)pos);
}
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma scheduling on
#pragma dont_inline off
/* Halve the red, green and blue bytes of a packed 0xAARRGGBB colour (see
   Elem_801720FC's colour field).  Shifting the whole word right would drop each
   channel's low bit into the channel below it, so the 0x7F7F7F mask removes the
   bits that crossed; the alpha byte at the top is passed through untouched. */
/* Halve the RGB bytes of a packed 0xAARRGGBB colour, keeping alpha. */ RgbaColor halveRgbColor(RgbaColor color) {
    return ((color >> 1) & 0x7F7F7F) | (color & 0xFF000000);
}
#pragma pop

#pragma scheduling invalid_target
void fn_801720FC(float *__restrict arg0, int arg1, float arg2) {
    extern float PSVECMag(float *);
    extern float lbl_8055E3A8;
    extern float fltOne, lbl_80561A44, lbl_80561A4C, fltNegOne, lbl_80561A54, lbl_80561A58;
    extern double lbl_80561A60;
    extern unsigned short lbl_802F9520[];
    extern void DrawList_ResetAndBeginMode2(int);
    extern void DrawList_SubmitTriangles(void *, int, void *, int);
    extern void DrawList_RestoreNormalMode(void);
    struct {
        unsigned short s[6];
        float v2[3];
        float v3[3];
        float v1[3];
        Elem_801720FC e[5];
    } L;
    float scale;
    Elem_801720FC *p;
    float mag;
    register unsigned short *src;
    unsigned long t;
    unsigned int r;
    register int i;
    float k;

    scale = lbl_80561A4C * arg2;
    L.v1[0] = lbl_80561A44;
    L.v1[1] = fltNegOne;
    L.v1[2] = lbl_80561A44;
    L.v2[0] = fltOne;
    L.v2[1] = lbl_80561A44;
    L.v2[2] = lbl_80561A44;
    L.v3[0] = lbl_80561A44;
    L.v3[1] = lbl_80561A44;
    L.v3[2] = fltOne;
    mag = PSVECMag(L.v1);
    if (!((float)__fabs(mag) <= s_floatEpsilon[0])) {
        k = -arg2 / mag;
        L.v1[0] *= k;
        L.v1[1] *= k;
        L.v1[2] *= k;
    }
    mag = PSVECMag(L.v2);
    if (!((float)__fabs(mag) <= s_floatEpsilon[0])) {
        k = scale * lbl_80561A54 / mag;
        L.v2[0] *= k;
        L.v2[1] *= k;
        L.v2[2] *= k;
    }
    mag = PSVECMag(L.v3);
    if (!((float)__fabs(mag) <= s_floatEpsilon[0])) {
        k = scale * lbl_80561A54 / mag;
        L.v3[0] *= k;
        L.v3[1] *= k;
        L.v3[2] *= k;
    }
    L.e[0].pos[0] = lbl_80561A44;
    L.e[0].pos[1] = lbl_80561A44;
    L.e[0].pos[2] = lbl_80561A44;
    L.e[1].pos[0] = L.v1[0] + L.v2[0] * fltNegOne;
    L.e[1].pos[1] = L.v1[1] + L.v2[1] * fltNegOne;
    L.e[1].pos[2] = L.v1[2] + L.v2[2] * fltNegOne;
    L.e[2].pos[0] = L.v1[0] + L.v2[0] * fltOne;
    L.e[2].pos[1] = L.v1[1] + L.v2[1] * fltOne;
    L.e[2].pos[2] = L.v1[2] + L.v2[2] * fltOne;
    L.e[3].pos[0] = L.v1[0] + L.v3[0] * fltNegOne;
    L.e[3].pos[1] = L.v1[1] + L.v3[1] * fltNegOne;
    L.e[3].pos[2] = L.v1[2] + L.v3[2] * fltNegOne;
    L.e[4].pos[0] = L.v1[0] + L.v3[0] * fltOne;
    L.e[4].pos[1] = L.v1[1] + L.v3[1] * fltOne;
    L.e[4].pos[2] = L.v1[2] + L.v3[2] * fltOne;
    r = halveRgbColor(arg1);
    p = L.e;
    for (i = 0; i < 5; i++) {
        p[i].w = arg1;
        p[i].a = lbl_80561A58 * (float)i;
        p[i].b = lbl_80561A58 * (float)i;
        p[i].pos[0] += arg0[0];
        p[i].pos[1] += arg0[1];
        p[i].pos[2] += arg0[2];
    }
    L.e[0].w = r;
    src = lbl_802F9520;
    L.s[0] = *src++;
    L.s[1] = *src++;
    L.s[2] = *src++;
    L.s[3] = *src++;
    L.s[4] = *src++;
    L.s[5] = *src++;
    DrawList_ResetAndBeginMode2(*(int *)&lbl_8055E3A8);
    DrawList_SubmitTriangles(L.e, 5, L.s, 6);
    DrawList_RestoreNormalMode();
    t = L.e[0].w; *(volatile unsigned int *)&L.e[0].w = t & 0x3FFFFFFF;
    t = L.e[2].w; *(volatile unsigned int *)&L.e[2].w = t & 0x3FFFFFFF;
    t = L.e[3].w; *(volatile unsigned int *)&L.e[3].w = t & 0x3FFFFFFF;
    t = L.e[1].w; *(volatile unsigned int *)&L.e[1].w = t & 0x3FFFFFFF;
    t = L.e[4].w; *(volatile unsigned int *)&L.e[4].w = t & 0x3FFFFFFF;
    DrawList_ResetAndBeginMode2(-1);
    DrawList_SubmitTriangles(L.e, 5, L.s, 6);
    DrawList_RestoreNormalMode();
}
#pragma scheduling on
extern void *DrawList_getCurrentMatrix(void);
extern double fmodThunk(float, double);
extern float lbl_80561A44, targetMarkerFadeNear, lbl_80561A6C;
extern float lbl_80561A70, lbl_80561A74, lbl_80561A7C;
extern double lbl_80561A88;
extern double lbl_80561A60;
extern float lbl_80561A70, lbl_80561A74;
#pragma optimization_level 4
/* Draws the bobbing target marker above registered car `carIndex`: the 5-triangle
   sparkle (fn_801720FC) sits at the car's position, scaled 14..28 by its camera
   distance (200..700 units via targetMarkerFadeNear/lbl_80561A6C) and lifted by a
   parabolic wave bob (base lbl_80561A74 = 4, amplitude lbl_80561A78 = 40); drawn in
   yellow (colour -0x100 = 0xFFFFFF00) by fn_801720FC. */
/* Draws the bobbing target marker above a registered car: scale fades with camera distance, the marker bobs on a sine wave, and the 5-triangle sparkle is submitted in yellow. */ void drawTargetMarker(int carIndex)
{
  float pos[3];
  void *car;
  void *camPosition;
  float distance;
  float fade;
  float scale;
  float bobBase;
  float bobAmp;
  float wave;
  float bob;
  car = getRegisteredObject(carIndex);
  camPosition = ((char *) DrawList_getCurrentMatrix()) + 0x24;
  distance = (PSQUATMultiply(((char *) car) + 0x60, camPosition) - targetMarkerFadeNear) / lbl_80561A6C;
  fade = fltOne;
  fade = (fade < distance) ? fade : distance;
  fade = (fade > lbl_80561A44) ? fade : lbl_80561A44;
  scale = lbl_80561A70 + (fade * lbl_80561A70);
  pos[0] = *((float *) (((char *) car) + (0x60 & 0xFFFFFFFFu)));
  bobBase = lbl_80561A74;
  pos[1] = *((float *) (((char *) car) + 0x64));
  bobAmp = lbl_80561A78;
  pos[2] = *((float *) (((char *) car) + 0x68));
  {
    float phase = lbl_80561A7C * (lbl_80561A80 * ((float) carIndex));
    float time = sCurrentGameTime;
    wave = ((float) fmodThunk(phase + time, lbl_80561A88)) - fltOne;
  }
  bob = bobBase + (bobAmp * (fltOne - ((wave * wave) / fltOne)));
  pos[1] += bob;
  fn_801720FC(pos, -0x100, scale);
}
/* Remap `timeValue` from the crush config's input range [sCrushConfig[2], sCrushConfig[3]] to its effect range [sCrushConfig[0], sCrushConfig[1]], clamping the normalized fraction to [0,1]; used to turn game time into a crush-effect lifetime/offset. */ float remapCrushEffectTime(float timeValue) {
    /* Remap arg0 from the range [sCrushConfig[2], sCrushConfig[3]] to
       [sCrushConfig[0], sCrushConfig[1]], clamping the normalized value to [0, 1]. */
    extern float sCrushConfig[];
    extern float fltOne;
    extern float lbl_80561A44;
    float rangeStart = sCrushConfig[2];
    float rangeEnd = sCrushConfig[3];
    float outStart = sCrushConfig[0];
    float outEnd = sCrushConfig[1];
    float normalized = (timeValue - rangeStart) / (rangeEnd - rangeStart);
    float t = fltOne;
    t = (t < normalized) ? t : normalized;
    t = (t > lbl_80561A44) ? t : lbl_80561A44;
    return outStart + t * (outEnd - outStart);
}
#pragma dont_inline reset

/* Compare two objects by dot product of their vectors at +0x118, weighted with object A's threshold at +0x25D4 and sCrushConfig coefficients, returning 2/1/0 by threshold bands. */
/* Score how well truck `arg0` faces truck `arg1`: dot of their +0x118 vectors weighted by sCrushConfig[9]/[10] plus arg0's +0x25D4 threshold, banded to 2/1/0 by sCrushConfig[8]/[7]. */ int rateTruckDirectionMatch(void *arg0, int arg1) {
      extern void *getRegisteredObject();
  extern float PSQUATMultiply(void *, void *);
    extern float sCrushConfig[];
    void *objectA = getRegisteredObject((int)arg0);
    void *objectB = getRegisteredObject(arg1);
    float dot = PSQUATMultiply((char *)objectA + 0x118, (char *)objectB + 0x118);
    float objectAThreshold = *(float *)((char *)objectA + 0x25D4);
    float upperWeight = sCrushConfig[9];
    int result;
    float score = upperWeight * dot + sCrushConfig[10] * objectAThreshold;
    result = 0;
    if (score >= sCrushConfig[8])
        return 2;
    if (score >= sCrushConfig[7])
        result = 1;
    return result;
}

/* Allocate and initialize a 0x12C-byte object with vtable, runtime value, and owner pointer. */
/* Allocate a 0x12C-byte car-record subtask from the "subtaskmgr" ring: install the vtable, cache the real car record count at +0x124 and the owner pointer at +0x128; returns NULL on failure. */ void *createCarRecordSubtask(void *owner) {
    extern void *operatorNew(unsigned int, void *);
    extern char sSubtaskMgrStrings[];
    extern char sCarRecordSubtaskVtable[];
    void *object = operatorNew(0x12C, sSubtaskMgrStrings);
    if (object != 0) {
        *(void **)object = sCarRecordSubtaskVtable;
        *(int *)((char *)object + 0x124) = getRealCarRecordCount();
        *(void **)((char *)object + 0x128) = owner;
    }
    return object;
}

unsigned char *__AXGetStackHead();                             /* extern */
void formatGroupedInt(void *, int, int);          /* extern */
void formatTime(void *, int, int, float); /* extern */
void initLocalizedMessage(void *, void *);      /* extern */
int resolveLocalizedMessage();                              /* extern */
void boundedSprintf(void *, int, void *, float); /* extern */
void buildMessageEntry(void **, int, int, char *, double, ...);
void hudSetEntryText(void *, const char *, ...);
int getGradeRank(int);                               /* extern */
/* startArtAnim/pauseArtAnim/resumeArtAnim (ArtAnimManager start/pause/resume) are
   declared where they are used, with their real (manager, cue) signature. */
void advanceAnimPlayer(void *);                           /* extern */
unsigned int strlen(const char *); /* extern */
/* Copy a string into one of the overlay's fixed-size text cells; when the
   source does not fit, the last byte of the cell is left as the terminator. */
#define COPY_STRN(dst, src, size) do { \
    unsigned char *d_ = (unsigned char *)(dst); \
    const unsigned char *s_ = (const unsigned char *)(src); \
    int n_ = (size); int c_; \
    for (;;) { \
        if (--n_ <= 0) { *(signed char *)(d_ - 1) = 0; } \
        c_ = *s_++; \
        *d_++ = c_; \
        if ((signed char)c_ == 0) break; \
    } } while (0)
#define COPY_STR20(dst, src) COPY_STRN(dst, src, 0x14)
extern void *getLocalizedText(const char *);
extern float getGameElapsedSeconds(void *);
extern float getGreenFlagTimeRemaining(void);
extern int isChallengeTaskActive(void);
extern int getVehicleSlotIndex(int);
extern int getRecordPlayerCount(void);
extern int isSceneActive(void);
extern void pushAwardIfEnabled(int, int, int);
extern void pushAwardsRaceTimeIfEnabled(int, int, float);
#pragma scheduling invalid_target
/* Refresh the crush-mode results overlay and step the round's results
   animation.  Every text cell of the overlay is rebuilt here: the bonus score,
   the time bonus counting up over the second after the round began, the
   ResultsOverlay:TIME_BONUS_CAPS caption beside the time still to be added,
   the total score, the score without the time bonus and the grade that total
   earns ("-" when it earns none).  The round then walks its animation cue -
   start, pause, resume, pause again - asking the round's sounds to play as it
   goes, and the animation player is advanced at the end. */
/* Refresh every text cell of the crush-mode results overlay (bonus, counting time bonus, caption, totals and grade), drive the round's results animation cue sequence and sounds, then advance the animation player. */ void updateCrushRoundResults(CrushRoundState *round, int totalScore, int bonusScore, int timeBonus, int scale) {
    extern void startArtAnim(void *, int);  /* ArtAnimManager::StartAnim(manager, cue) */
    extern void pauseArtAnim(void *, int);  /* ArtAnimManager::PauseAnim(manager, cue) */
    extern void resumeArtAnim(void *, int);  /* ArtAnimManager::ResumeAnim(manager, cue) */
    extern int lbl_8055A2A0;               /* "%d" */
    extern unsigned char lbl_8055A2A4;     /* "" */
    extern unsigned char lbl_8055A2A8;     /* "-" */
    extern unsigned int cacheGeneration;      /* message table stamp */
    extern unsigned char lbl_8055E3AC;     /* the time-bonus caption has been cached */
    extern float sCurrentGameTime;             /* current game time */
    extern float fltOne;             /* 1.0f: how long the count-up takes */
    extern float lbl_80561A44;             /* 0.0f */
    extern float lbl_80561A54;             /* 0.5f: rounds the counted value up */

    float startTime;
    float gameTime;
    float sinceStart;
    float elapsed;
    float progress;
    int state;
    int counted;
    int left;
    /* the text copies below, each walking its own cursor */
    unsigned char *emptySrc;
    int timeRoom;
    unsigned char *timeDst;
    unsigned char *emptySrc2;
    int captionRoom;
    unsigned char *captionDst;
    unsigned char *captionMsg;
    int captionRoom2;
    unsigned char *captionDst2;
    unsigned char *rankText;
    int rankRoom;
    unsigned char *rankDst;
    unsigned char *dashSrc;
    int dashRoom;
    unsigned char *dashDst;
    int byte;
    Sound *sound;
    unsigned int stamp;

    if (round->animPlayer != 0) {
        formatGroupedInt(round->bonusText, 0x14, bonusScore);
        /* Count the time bonus up from zero over the second after the round
           began; what is still to be added shows as a clock beside it. */
        left = timeBonus;
        counted = 0;
        if (timeBonus != 0) {
            startTime = round->time;
            if (round->time > lbl_80561A44) {
                gameTime = sCurrentGameTime;
                progress = fltOne;
                sinceStart = gameTime - startTime;
                elapsed = sinceStart - lbl_80561A44;
                elapsed = elapsed / progress;
                progress = (progress < elapsed) ? progress : elapsed;
                progress = (progress > lbl_80561A44) ? progress : lbl_80561A44;
                counted = (int) (lbl_80561A44 + (progress * ((lbl_80561A54 + (float) timeBonus) - lbl_80561A44)));
                left = timeBonus - counted;
            }
        }
        ((void (*)(void *, int, const void *, ...))boundedSprintf)(round->countText, 0x14, &lbl_8055A2A0, counted);
        if (round->flag10 != 0) {
            timeDst = (unsigned char *) round->timeText;
            emptySrc = &lbl_8055A2A4;
            timeRoom = 0x14;
            goto clearTime;
            for (;;) {
                if (--timeRoom <= 0) {
                    timeDst[-1] = 0;
                    break;
                }
            clearTime:
                byte = *emptySrc++;
                *timeDst++ = byte;
                if ((signed char) byte == 0) break;
            }
            captionDst = (unsigned char *) round->captionText;
            emptySrc2 = &lbl_8055A2A4;
            captionRoom = 0x14;
            goto clearCaption;
            for (;;) {
                if (--captionRoom <= 0) {
                    captionDst[-1] = 0;
                    break;
                }
            clearCaption:
                byte = *emptySrc2++;
                *captionDst++ = byte;
                if ((signed char) byte == 0) break;
            }
        } else {
            if ((signed char) lbl_8055E3AC == 0) {
                initLocalizedMessage((CachedMessage *) &lbl_804303B8, &lbl_80330F54);
                lbl_8055E3AC = 1;
            }
            formatTime(round->timeText, 0x14, 2, (float) left);
            stamp = ((CachedMessage *) &lbl_804303B8)->tag;
            if (stamp != cacheGeneration) {
                resolveLocalizedMessage((CachedMessage *) &lbl_804303B8);
            }
            captionMsg = (unsigned char *) ((CachedMessage *) &lbl_804303B8)->text;
            captionDst2 = (unsigned char *) round->captionText;
            captionRoom2 = 0x14;
            goto copyCaption;
            for (;;) {
                if (--captionRoom2 <= 0) {
                    captionDst2[-1] = 0;
                    break;
                }
            copyCaption:
                byte = *captionMsg++;
                *captionDst2++ = byte;
                if ((signed char) byte == 0) break;
            }
        }
        formatGroupedInt(round->totalText, 0x14, totalScore);
        formatGroupedInt(round->scoreText, 0x14, totalScore - timeBonus);
        if (getGradeRank(totalScore) != -1) {
            rankText = __AXGetStackHead();
            rankDst = (unsigned char *) round->rankText;
            rankRoom = 0xA;
            goto copyRank;
            for (;;) {
                if (--rankRoom <= 0) {
                    rankDst[-1] = 0;
                    break;
                }
            copyRank:
                byte = *rankText++;
                *rankDst++ = byte;
                if ((signed char) byte == 0) break;
            }
        } else {
            dashDst = (unsigned char *) round->rankText;
            dashSrc = &lbl_8055A2A8;
            dashRoom = 0xA;
            goto noRank;
            for (;;) {
                if (--dashRoom <= 0) {
                    dashDst[-1] = 0;
                    break;
                }
            noRank:
                byte = *dashSrc++;
                *dashDst++ = byte;
                if ((signed char) byte == 0) break;
            }
        }
        if (round->counters[0] != 0) {
            round->active = 0;
        }
        state = round->state;
        switch (state) {
        case 4:
            break;
        case 0:
            startArtAnim(round->animPlayer, round->animIndex);
            if (strlen(round->textDA) != 0) {
                sound = round->sound2C;
                if ((sound != 0) && (sound->active == 0)) {
                    sound->play = 1;
                    sound->loop = 0;
                    sound->stop = 0;
                }
            } else {
                sound = round->sound28;
                if ((sound != 0) && (sound->active == 0)) {
                    sound->play = 1;
                    sound->loop = 0;
                    sound->stop = 0;
                }
            }
            if (timeBonus > 0) {
                sound = round->sound14;
                if (sound != 0) {
                    sound->play = 1;
                    sound->loop = 0;
                    sound->stop = 0;
                }
            } else {
                sound = round->sound18;
                if (sound != 0) {
                    sound->play = 1;
                    sound->loop = 0;
                    sound->stop = 0;
                }
            }
            round->state = 1;
            break;
        case 1:
            if ((round->counters[1] != 0) && (round->time < lbl_80561A44)) {
                round->time = (float) sCurrentGameTime;
            }
            if ((round->counters[1] == 2) && (round->flag20 == 0)) {
                sound = round->sound1C;
                round->flag20 = 1;
                if (sound != 0) {
                    sound->play = 1;
                    sound->loop = 0;
                    sound->stop = 0;
                }
            }
            if (round->counters[2] != 0) {
                pauseArtAnim(round->animPlayer, round->animIndex);
                round->state = 2;
            }
            break;
        case 2:
            if (round->flag9 != 0) {
                resumeArtAnim(round->animPlayer, round->animIndex);
                sound = round->sound24;
                if (sound != 0) {
                    sound->play = 1;
                    sound->loop = 0;
                    sound->stop = 0;
                }
                round->state = 3;
            }
            break;
        case 3:
            if (round->counters[3] != 0) {
                pauseArtAnim(round->animPlayer, round->animIndex);
                round->state = 4;
            }
            break;
        }
        advanceAnimPlayer(round->animPlayer);
    }
}

#pragma push
#pragma scheduling invalid_target
/* Allocate and initialize the crush-mode "crushmaster" controller: its vtable,
 * buffer and round-result strings, overlay textures and prerace sound. */
void *createCrushMaster(void) {
    extern void *operatorNew(unsigned int, void *);
    extern void setFloatField(void *, float);
    extern int buildBoundSetList(void *);
    extern int createSoundObject(void *, int);
    extern int RegisterTextureByName(void *, int);
    extern void Abend_Log(void *, ...);
    extern void *memset(void *, int, unsigned long);
    extern char sSubtaskMgrStrings[];
    extern char lbl_80331018[];
    extern float lbl_80561A44, lbl_80561A80, lbl_80561A90, lbl_8055E3A8;
    extern int gBoundSetContainer;
    char *strings = sSubtaskMgrStrings;
    unsigned int zero = 0;
    void *master = operatorNew(0x2BC, strings + 0x2C);
    if (master != 0) {
        unsigned char *bytes = (unsigned char *)master;
        void *taskBuffer = bytes + 0x10;
        void *vtable = lbl_80331018;
        float initialValue = lbl_80561A44;
        *(void **)bytes = vtable;
        *(void **)(bytes + 4) = taskBuffer;
        *(int *)(bytes + 0xC) = 0x10;
        *(int *)(bytes + 8) = zero;
        setFloatField(bytes + 0x174, initialValue);
        setFloatField(bytes + 0x17C, lbl_80561A80);
        setFloatField(bytes + 0x184, lbl_80561A90);
        setFloatField(bytes + 0x18C, lbl_80561A90);
        *(int *)(bytes + 0x1B8) = zero;
        *(int *)(bytes + 0x1C0) = zero;
        *(int *)(bytes + 0x1C4) = zero;
        *(int *)(bytes + 0x1C8) = zero;
        *(int *)(bytes + 0x1D0) = zero;
        *(int *)(bytes + 0x1D4) = zero;
        *(int *)(bytes + 0x1D8) = zero;
        memset(bytes + 0x1DC, 0x30, 3);
        bytes[0x1DF] = (unsigned char)zero;
        memset(bytes + 0x1F0, 0x30, 3);
        bytes[0x1F3] = (unsigned char)zero;
        memset(bytes + 0x204, 0x30, 3);
        bytes[0x207] = (unsigned char)zero;
        memset(bytes + 0x218, 0x30, 3);
        bytes[0x21B] = (unsigned char)zero;
        memset(bytes + 0x22C, 0x30, 3);
        bytes[0x22F] = (unsigned char)zero;
        memset(bytes + 0x236, 0x30, 3);
        bytes[0x239] = (unsigned char)zero;
        memset(bytes + 0x24A, 0x30, 3);
        bytes[0x24D] = (unsigned char)zero;
        memset(bytes + 0x25E, 0x30, 3);
        bytes[0x261] = (unsigned char)zero;
        memset(bytes + 0x272, 0x30, 3);
        bytes[0x275] = (unsigned char)zero;
        memset(bytes + 0x286, 0x30, 3);
        {
            void *zoneSetName = strings + 0x38;
            bytes[0x289] = (unsigned char)zero;
            gBoundSetContainer = buildBoundSetList(zoneSetName);
            *(int *)&lbl_8055E3A8 = RegisterTextureByName(strings + 0x48, 0);
            *(int *)(bytes + 0x198) = RegisterTextureByName(strings + 0x58, 0);
            if (gBoundSetContainer != 0)
                Abend_Log(strings + 0x64, zoneSetName);
            *(int *)(bytes + 0x2B4) = createSoundObject(strings + 0x8C, 1);
            bytes[0x2B8] = (unsigned char)zero;
        }
    }
    return master;
}
#pragma scheduling on
#pragma pop
int freeCppObjectIfDeleteFlag(int object, int deleteFlag) {
    /* fn_80128668 is the project-wide C++ deallocator (operator delete: frees a
       "new" object via MemFreeRing, allocation source id 3); project name
       freeCppObject, whose global rename is already taken. */
    extern int fn_80128668(void);
    if (object != 0 && deleteFlag > 0)
        fn_80128668();
    return object;
}

#pragma cplusplus on
extern "C" void *destroyCrushMaster(CrushMaster *self, int deleteFlag) {
    /* Destructor of the "crushmaster" object (createCrushMaster): drops the prerace
       sound, the shared "crush_nogo.val" forbidden-zone set and both overlay
       textures, then releases the round's animation set and its six sounds and
       clears the subtask header.  deleteFlag > 0 also frees the object. */
    extern char lbl_80331018[];
    extern int gBoundSetContainer;
    extern float lbl_8055E3A8;
    extern void destroyResourceContainer(void *noGoZones);
    extern void releaseTextureRef(int texture);
    extern void destroyEntrySetHolder(int entrySet, int freeHolder);
    extern void fn_80128668(void *object);
    Destroyable *preraceSound;
    void *animPlayer;
    Destroyable *sound;
    if (self != 0) {
        preraceSound = self->preraceSound;
        self->vtable = lbl_80331018;
        if (preraceSound != 0) {
            if (preraceSound != 0) preraceSound->destroy(1);
        }
        if (gBoundSetContainer != 0) {
            destroyResourceContainer((void *)gBoundSetContainer);
            gBoundSetContainer = 0;
        }
        releaseTextureRef(*(int *)&lbl_8055E3A8);
        releaseTextureRef(self->radarTexture);
        if (&self->round != 0) {
            animPlayer = self->round.animPlayer;
            if (animPlayer != 0) {
                destroyEntrySetHolder((int)animPlayer, 1);
                self->round.animPlayer = 0;
            }
            sound = (Destroyable *)self->round.sound14;
            if (sound != 0) { if (sound != 0) sound->destroy(1); self->round.sound14 = 0; }
            sound = (Destroyable *)self->round.sound18;
            if (sound != 0) { if (sound != 0) sound->destroy(1); self->round.sound18 = 0; }
            sound = (Destroyable *)self->round.sound1C;
            if (sound != 0) { if (sound != 0) sound->destroy(1); self->round.sound1C = 0; }
            sound = (Destroyable *)self->round.sound24;
            if (sound != 0) { if (sound != 0) sound->destroy(1); self->round.sound24 = 0; }
            sound = (Destroyable *)self->round.sound28;
            if (sound != 0) { if (sound != 0) sound->destroy(1); self->round.sound28 = 0; }
            sound = (Destroyable *)self->round.sound2C;
            if (sound != 0) { if (sound != 0) sound->destroy(1); self->round.sound2C = 0; }
        }
        if (&self->buffer != 0) {
            if (&self->buffer != 0) {
                self->buffer = 0;
                self->bufferUsed = 0;
                self->bufferSize = 0;
            }
        }
        if (deleteFlag > 0) {
            fn_80128668(self);
        }
    }
    return self;
}

/* Puts the crush-mode round state back to idle: clears state, timer and counters, deactivates the round's animation cues, and stops all six of its sounds. */ extern "C" void resetCrushRound(CrushRoundState *round) {
    /* Put the crush-mode round state (CrushMaster + 0x1AC) back to its idle
       values: state 0, timer -1.0, counters cleared, every animation cue of the
       round's DSA player deactivated and all six of its sounds stopped. */
    Sound *sound;

    round->state = 0;
    round->time = -1.0f;
    round->active = 1;
    round->flag9 = 0;
    round->flag10 = 0;
    round->counters[0] = 0;
    round->counters[1] = 0;
    round->counters[2] = 0;
    round->counters[3] = 0;
    if (round->animPlayer != 0)
        ((void (*)(void **))resetAnimPlayer)(round->animPlayer);
    sound = round->sound14;
    if (sound != 0) {
        sound->stop = 1;
        sound->stopOnce = 0;
    }
    sound = round->sound18;
    if (sound != 0) {
        sound->stop = 1;
        sound->stopOnce = 0;
    }
    sound = round->sound1C;
    if (sound != 0) {
        sound->stop = 1;
        sound->stopOnce = 0;
    }
    sound = round->sound24;
    round->flag20 = 0;
    if (sound != 0) {
        sound->stop = 1;
        sound->stopOnce = 0;
    }
    sound = round->sound28;
    if (sound != 0) {
        sound->stop = 1;
        sound->stopOnce = 0;
    }
    sound = round->sound2C;
    if (sound != 0) {
        sound->stop = 1;
        sound->stopOnce = 0;
    }
}

#pragma cplusplus reset

extern void formatTime(void *, int, int, float);    /* extern */
extern int getDifficultySceneType(void);                                  /* extern */
extern int createSoundObject(void *, int);                   /* extern */
extern int addAnimByName(void *, char *, int *);                /* extern */
extern int lbl_802FAA40[3];
extern int lbl_8055A2C8;
extern unsigned char lbl_8055A2D0;
extern unsigned char lbl_8055A2D4;
extern unsigned char lbl_8055A2D8;
extern float lbl_80561AB4;
void fn_8017353C(void *arg0)
{
int __repair_literal;

  struct Obj
  {
    unsigned char pad0[0xC];
    void *f0C;
    unsigned char pad10[4];
    int f14;
    int f18;
    int f1C;
    unsigned char pad20[4];
    int f24;
    int f28;
    int f2C;
    unsigned char f30[0x14];
    char f44[0x14];
    unsigned char f58[0x14];
    char f6C[0x14];
    unsigned char f80[0xA];
    char f8A[0x14];
    char f9E[0x14];
    unsigned char fB2[0x14];
    unsigned char fC6[0x14];
    unsigned char fDA[0x16];
    int fF0;
    int fF4;
    int fF8;
    int fFC;
    int f100;
    int f104;
  };
  struct ParamEntry
  {
    int kind;
    const char *name;
    void *ptr;
  };
  extern char sSubtaskMgrStrings[];
  struct Obj *obj = (struct Obj *)arg0;
  char *const base = sSubtaskMgrStrings;
  union
  {
    struct ParamEntry table[16];
    double _align;
  } u = { 0 };
  struct ParamEntry e0, e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14;
  char *dst;
  const char *src;
  int n;

  e0.kind = 3; e0.name = base + 0x320; e0.ptr = &obj->fF8;
  e1.kind = 3;
  u.table[0] = e0; e1.name = base + 0x32C; e1.ptr = &obj->fFC;
  u.table[1] = e1;
  e2.kind = 3; e2.name = (const char *)&lbl_8055A2C8; e3.name = base + 0x338;
  e2.ptr = &obj->f100;
  u.table[2] = e2; e3.kind = 3; e3.ptr = &obj->f104;
  u.table[3] = e3;
  e4.kind = 1; e4.name = base + 0x344; e5.kind = 1;
  e4.ptr = obj->f30;
  u.table[4] = e4; e5.name = base + 0x32C; e5.ptr = obj->f44;
  u.table[5] = e5;
  e6.name = base + 0x350; e6.kind = 1; e6.ptr = obj->f58;
  e7.kind = 1;
  u.table[6] = e6; e7.name = base + 0x338; e7.ptr = obj->f6C;
  u.table[7] = e7;
  e8.kind = 1; e8.name = (const char *)&lbl_8055A2C8; e8.ptr = obj->f80;
  u.table[8] = e8;
  e9.name = base + 0x368; e9.kind = 1; e9.ptr = obj->f8A;
  u.table[9] = e9;
  e10.kind = 1; e10.name = base + 0x320; e10.ptr = obj->f9E;
  u.table[10] = e10;
  e11.kind = 1; e11.ptr = obj->fB2; e11.name = base + 0x384;
  u.table[11] = e11;
  e12.name = base + 0x39C; e12.kind = 1; e12.ptr = obj->fC6;
  u.table[12] = e12;
  e13.kind = 1; e13.ptr = obj->fDA; e13.name = base + 0x3B4;
  u.table[13] = e13;
  e14.ptr = &obj->fF0; e14.kind = 2; e14.name = base + 0x3C8;
  u.table[14] = e14;
  u.table[15] = *(const struct ParamEntry *)lbl_802FAA40;

  src = (const char *)&lbl_8055A2D0;
  n = 0x14;
  dst = obj->f8A;
  while ((*dst++ = *src++) != 0)
  {
__repair_literal = 0;

    if (--n <= __repair_literal)
    {
      dst[-1] = 0;
      break;
    }
  }

  dst = obj->f44;
  src = (const char *)&lbl_8055A2D4;
  n = 0x14;
  while ((*dst++ = *src++) != 0)
  {
    if (--n <= 0)
    {
      dst[-1] = 0;
      break;
    }
  }

  dst = obj->f6C;
  src = (const char *)&lbl_8055A2D8;
  n = 0x14;
  while ((*dst++ = *src++) != 0)
  {
    if (--n <= 0)
    {
      dst[-1] = 0;
      break;
    }
  }

  formatTime(obj->f9E, 0x14, 2, lbl_80561AB4);
  obj->fF0 = getDifficultySceneType() + 1;
  obj->fF4 = addAnimByName(obj->f0C, base + 0x3DC, (int *)u.table);
  obj->f14 = createSoundObject(base + 0x3F0, 1);
  obj->f18 = createSoundObject(base + 0x404, 1);
  obj->f1C = createSoundObject(base + 0x420, 1);
  obj->f24 = createSoundObject(base + 0x434, 1);
  obj->f28 = createSoundObject(base + 0x448, 1);
  obj->f2C = createSoundObject(base + 0x454, 1);
}

extern void destroyEntrySetHolder(int, int);
extern void deleteThreads__6SystemFv_80173A2C(void *);
#pragma cplusplus on
extern "C" void releaseOwnedResources(void *object) {
    /* Releases everything the object owns: the entry-set holder at +0x1B8
     * (destroyEntrySetHolder), the six destroyable subobjects at +0x1C0..+0x1D8
     * (each destroyed with deleteFlag 1 and its slot nulled), and finally the
     * thread holder at +0x1A8 through System::deleteThreads. */
    class SubObject { public: virtual void destroy(int); };
    SubObject *sub;
    int resource;

    resource = *(int *)((char *)object + 0x1B8);
    if (resource != 0) {
        destroyEntrySetHolder(resource, 1);
        *(int *)((char *)object + 0x1B8) = 0;
    }

    sub = *(SubObject **)((char *)object + 0x1C0);
    if (sub != 0) { if (sub != 0) sub->destroy(1); *(SubObject **)((char *)object + 0x1C0) = 0; }
    sub = *(SubObject **)((char *)object + 0x1C4);
    if (sub != 0) { if (sub != 0) sub->destroy(1); *(SubObject **)((char *)object + 0x1C4) = 0; }
    sub = *(SubObject **)((char *)object + 0x1C8);
    if (sub != 0) { if (sub != 0) sub->destroy(1); *(SubObject **)((char *)object + 0x1C8) = 0; }
    sub = *(SubObject **)((char *)object + 0x1D0);
    if (sub != 0) { if (sub != 0) sub->destroy(1); *(SubObject **)((char *)object + 0x1D0) = 0; }
    sub = *(SubObject **)((char *)object + 0x1D4);
    if (sub != 0) { if (sub != 0) sub->destroy(1); *(SubObject **)((char *)object + 0x1D4) = 0; }
    sub = *(SubObject **)((char *)object + 0x1D8);
    if (sub != 0) { if (sub != 0) sub->destroy(1); *(SubObject **)((char *)object + 0x1D8) = 0; }

    deleteThreads__6SystemFv_80173A2C((char *)object + 0x1A8);
}
#pragma cplusplus reset

#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void deleteThreads__6SystemFv_80173A2C(void *self) {
    /* System::deleteThreads: delete owned thread object (if any) and clear slot. */
    class ThreadObject80173A2C {
    public:
        virtual void destroy(int);
    };
    ThreadObject80173A2C *thread = *(ThreadObject80173A2C **)self;
    if (thread) {
        if (thread)
            thread->destroy(1);
        *(ThreadObject80173A2C **)self = 0;
    }
}
#pragma cplusplus reset
#pragma scheduling on

/* Returns non-zero if any of the `count` 0x1C-byte entries has byte 0x90 set
 * and byte 0x91 clear (count is read from offset 0x170). */
/* True if any of the count (at +0x170) 0x1C-byte entries has byte +0x90 set and byte +0x91 clear. */ int hasEntryFlag90SetFlag91Clear(void *base) {
    int entryCount = *(int *)((char *)base + 0x170);
    int found = 0;
    int i;
    for (i = 0; i < entryCount; i++) {
        if (*(unsigned char *)((char *)base + 0x91) == 0 &&
            *(unsigned char *)((char *)base + 0x90) != 0)
            found++;
        base = (char *)base + 0x1C;
    }
    return found != 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_80173ACC(void *arg0) {
    extern float sCrushConfig[];
    extern char sSubtaskMgrStrings[];
    extern unsigned char lbl_8055A2A4;
    extern float lbl_80561A44, lbl_80561AB8, lbl_80561ABC, sCurrentGameTime;
    extern float s_floatEpsilon[];
    struct Dummy { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual int f7(); };
    int i, n;
    char *base = sSubtaskMgrStrings;
    char *e;
    float one = sCurrentGameTime, big, zero;
    float x;
    char *p = (char *)arg0;
    if (*(unsigned char *)(p + 0x2B8) == 0 && getGreenFlagTimeRemaining() < lbl_80561AB8) {
        *(unsigned char *)(p + 0x2B8) = 1;
        if (*(int *)(p + 0x2B4) != 0 && isChallengeTaskActive() == 0 && getRecordPlayerCount() == 1 && isSceneActive() == 0) {
            char *q = *(char **)(p + 0x2B4);
            *(unsigned char *)(q + 0x49) = 1;
            *(unsigned char *)(q + 0x4B) = 0;
            *(unsigned char *)(q + 0x4A) = 0;
        }
    }
    if (getGreenFlagTimeRemaining() >= lbl_80561A44) {
        *(float *)(p + 0x19C) = one + *(float *)(p + 0x1A4);
    }
    zero = lbl_80561A44;
    big = lbl_80561ABC;
    e = p;
    for (i = 0; i < *(int *)(p + 0x170); e += 0x1C, i++) {
        if (*(unsigned char *)(e + 0x91) != 0 && *(unsigned char *)((char *)sCrushConfig + 0x11) != 0) {
            *(float *)((char *)getRegisteredObject(i) + 0x25A0) = zero;
        }
        if (*(unsigned char *)(e + 0x91) == 0 && *(unsigned char *)(e + 0x90) == 0) {
            *(float *)((char *)getRegisteredObject(i) + 0x25A0) = big;
        }
    }
    if (((Dummy *)p)->f7() == 0) {
        n = 0;
        e = p;
        for (i = 0; i < *(int *)(p + 0x170); i++, e += 0x1C) {
            if (*(unsigned char *)(e + 0x91) == 0 && *(unsigned char *)(e + 0x90) != 0) n++;
        }
        if (n == 0) {
            x = getGameElapsedSeconds(p + 0x174) - *(float *)(p + 0x178);
            int ok = 0;
            if (x >= lbl_80561A44 && x < *(float *)(p + 0x174)) ok = 1;
            if (ok == 0) {
                if (*(unsigned char *)(p + 0x194) != 0) {
                    e = p + 0x90;
                    for (i = 0; i < *(int *)(p + 0x170); e += 0x1C, i++) {
                        if (*(unsigned char *)e != 0) {
                            *(unsigned char *)e = 0;
                            *(float *)(e + 0x18) = one;
                        }
                        if (*(unsigned char *)(e + 1) != 0) {
                            pushAwardIfEnabled(i, *(int *)(e + 4) + *(int *)((char *)sCrushConfig + 0x14) * (*(int *)(e + 0xC) + *(int *)(e + 8)),
                                        getGradeRank(*(int *)(e + 4) + *(int *)((char *)sCrushConfig + 0x14) * (*(int *)(e + 0xC) + *(int *)(e + 8))));
                            pushAwardsRaceTimeIfEnabled(i, 1, (float)*(int *)(e + 4));
                        }
                    }
                    *(float *)(p + 0x1A0) = one;
                } else {
                    *(float *)(p + 0x178) = getGameElapsedSeconds(p + 0x174);
                }
                *(unsigned char *)(p + 0x194) = 1;
                {
                    const unsigned char *s = (const unsigned char *)getLocalizedText(base + 0x460);
                    int c1n = 0x14, c1c;
                    unsigned char *d = (unsigned char *)(p + 0x25E);
                    goto c1body;
                c1decr:
                    if (--c1n <= 0) { *(signed char *)(d - 1) = 0; goto c1end; }
                c1body:
                    c1c = *s++; *d++ = c1c;
                    if ((signed char)c1c != 0) goto c1decr;
                c1end: ;
                }
                {
                    const unsigned char *s = (const unsigned char *)getLocalizedText(base + 0x484);
                    int c2n = 0x14, c2c;
                    unsigned char *d = (unsigned char *)(p + 0x272);
                    goto c2body;
                c2decr:
                    if (--c2n <= 0) { *(signed char *)(d - 1) = 0; goto c2end; }
                c2body:
                    c2c = *s++; *d++ = c2c;
                    if ((signed char)c2c != 0) goto c2decr;
                c2end: ;
                }
                {
                    const unsigned char *s = (const unsigned char *)&lbl_8055A2A4;
                    int c3n = 0x14, c3c;
                    unsigned char *d = (unsigned char *)(p + 0x286);
                    goto c3body;
                c3decr:
                    if (--c3n <= 0) { *(signed char *)(d - 1) = 0; goto c3end; }
                c3body:
                    c3c = *s++; *d++ = c3c;
                    if ((signed char)c3c != 0) goto c3decr;
                c3end: ;
                }
            }
        }
        x = *(float *)(p + 0x19C) - one;
        x = (lbl_80561A44 > x) ? lbl_80561A44 : x;
        if ((float)__fabs(x) <= s_floatEpsilon[0]) {
            n = 0;
            e = p;
            for (i = 0; i < *(int *)(p + 0x170); i++, e += 0x1C) {
                if (*(unsigned char *)(e + 0x91) == 0 && *(unsigned char *)(e + 0x90) != 0) n += 1;
            }
            if (n > 0) {
                {
                    const unsigned char *s = (const unsigned char *)getLocalizedText(base + 0x4A8);
                    int c4n = 0x14, c4c;
                    unsigned char *d = (unsigned char *)(p + 0x286);
                    goto c4body;
                c4decr:
                    if (--c4n <= 0) { *(signed char *)(d - 1) = 0; goto c4end; }
                c4body:
                    c4c = *s++; *d++ = c4c;
                    if ((signed char)c4c != 0) goto c4decr;
                c4end: ;
                }
                {
                    const unsigned char *s = (const unsigned char *)&lbl_8055A2A4;
                    register int c5n = 0x14, c5c;
                    unsigned char *d = (unsigned char *)(p + 0x25E);
                    goto c5body;
                c5decr:
                    if (--c5n <= 0) { *(signed char *)(d - 1) = 0; goto c5end; }
                c5body:
                    c5c = *s++; *d++ = c5c;
                    if ((signed char)c5c != 0) goto c5decr;
                c5end: ;
                }
                {
                    const unsigned char *s = (const unsigned char *)&lbl_8055A2A4;
                    int c6n = 0x14, c6c;
                    unsigned char *d = (unsigned char *)(p + 0x272);
                    goto c6body;
                c6decr:
                    if (--c6n <= 0) { *(signed char *)(d - 1) = 0; goto c6end; }
                c6body:
                    c6c = *s++; *d++ = c6c;
                    if ((signed char)c6c != 0) goto c6decr;
                c6end: ;
                }
                e = p + 0x90;
                for (i = 0; i < *(int *)(p + 0x170); e += 0x1C, i++) {
                    if (*(unsigned char *)e != 0) {
                        *(unsigned char *)e = 0;
                        *(float *)(e + 0x18) = one;
                    }
                    if (*(unsigned char *)(e + 1) != 0) {
                        pushAwardIfEnabled(i, *(int *)(e + 4) + *(int *)((char *)sCrushConfig + 0x14) * (*(int *)(e + 0xC) + *(int *)(e + 8)),
                                    getGradeRank(*(int *)(e + 4) + *(int *)((char *)sCrushConfig + 0x14) * (*(int *)(e + 0xC) + *(int *)(e + 8))));
                        pushAwardsRaceTimeIfEnabled(i, 1, (float)*(int *)(e + 4));
                    }
                }
                *(float *)(p + 0x1A0) = one;
            }
        }
    } else {
        x = getGameElapsedSeconds(p + 0x17C) - *(float *)(p + 0x180);
        int ok = 0;
        if (x >= lbl_80561A44 && x < *(float *)(p + 0x17C)) ok = 1;
        if (ok == 0) {
            char *r = p + getVehicleSlotIndex(0) * 0x1C;
            int a = *(int *)(r + 0x94);
            int b = *(int *)((char *)sCrushConfig + 0x14) * (*(int *)(r + 0x98) + *(int *)(r + 0x9C));
            updateCrushRoundResults((CrushRoundState *)(p + 0x1AC), a + b, b, a, *(int *)((char *)sCrushConfig + 0x14));
        }
    }
}
#pragma pop
extern float fltNegOne, lbl_80561AC0;
extern void *memset(void *, int, unsigned long);
extern void resetAnimPlayer(void);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Resets the "crushmaster" object to its idle state (the counterpart of the
 * builder initCrushMaster): every one of its 0x1C-byte records at +0x90 is re-enabled
 * with its per-record value back to -1 and its three ints and 8-byte tail cleared;
 * the round (CrushRoundState at +0x1AC, built by fn_8017353C) is put to idle -
 * state 0, time -1.0, and its sound, counter and text fields zeroed - clearing all
 * of its animation cues via resetAnimPlayer; and each of the eight overlay objects it
 * holds at +0x1C0..+0x2B4 (a scene node) is reset by setting its 0x4A byte and
 * zeroing its 0x4C byte. */
/* Reset the crushmaster controller to idle: re-enable and clear every per-record entry at +0x90, put the embedded round state at +0x1AC into its idle values, clear the eight scene-node overlays, and reset the animation manager's cues. */ void resetCrushMaster(void *arg0) {
    unsigned char *self = (unsigned char *)arg0;
    float copied = *(float *)(self + 0x1A4);
    int zero = 0;
    float one = -1.0f;
    unsigned char *cursor = self;
    unsigned char *entry = self + 0x90;
    int i;
    int enabled = 1;
    void *handle;
    *(unsigned char *)(self + 0x194) = zero;
    *(float *)(self + 0x19C) = copied;
    *(float *)(self + 0x1A0) = one;
    i = 0;
    while (i < *(int *)(self + 0x170)) {
        *(unsigned char *)(cursor + 0x90) = enabled;
        *(float *)(cursor + 0xA8) = one;
        *(int *)(cursor + 0x9C) = zero;
        *(int *)(cursor + 0x98) = zero;
        *(int *)(cursor + 0x94) = zero;
        memset(entry + 0x10, zero, 8);
        cursor += 0x1C;
        entry += 0x1C;
        i++;
    }
    {
        float high;
        float low;
        low = -999.0f;
        high = -1.0f;
        *(float *)(self + 0x180) = low;
        *(float *)(self + 0x188) = low;
        *(float *)(self + 0x190) = low;
        *(float *)(self + 0x178) = low;
        *(int *)(self + 0x1AC) = 0;
        *(float *)(self + 0x1B0) = high;
        *(unsigned char *)(self + 0x1B4) = 1;
        *(unsigned char *)(self + 0x1B5) = 0;
        *(unsigned char *)(self + 0x1BC) = 0;
        *(int *)(self + 0x2A4) = 0;
        *(int *)(self + 0x2A8) = 0;
        *(int *)(self + 0x2AC) = 0;
        *(int *)(self + 0x2B0) = 0;
        handle = *(void **)(self + 0x1B8);
        if (handle != 0)
            ((void (*)(void *))resetAnimPlayer)(handle);
    }
    {
        void *obj = *(void **)(self + 0x1C0);
        if (obj) { ((unsigned char *)obj)[0x4A] = 1; ((unsigned char *)obj)[0x4C] = 0; }
    }
    {
        void *obj = *(void **)(self + 0x1C4);
        if (obj) { ((unsigned char *)obj)[0x4A] = 1; ((unsigned char *)obj)[0x4C] = 0; }
    }
    {
        void *obj = *(void **)(self + 0x1C8);
        if (obj) { ((unsigned char *)obj)[0x4A] = 1; ((unsigned char *)obj)[0x4C] = 0; }
    }
    zero = 0;
    *(unsigned char *)(self + 0x1CC) = zero;
    {
        void *obj = *(void **)(self + 0x1D0);
        if (obj) { ((unsigned char *)obj)[0x4A] = 1; ((unsigned char *)obj)[0x4C] = zero; }
    }
    {
        void *obj = *(void **)(self + 0x1D4);
        if (obj) { ((unsigned char *)obj)[0x4A] = 1; ((unsigned char *)obj)[0x4C] = 0; }
    }
    {
        void *obj = *(void **)(self + 0x1D8);
        if (obj) { ((unsigned char *)obj)[0x4A] = 1; ((unsigned char *)obj)[0x4C] = 0; }
    }
    {
        void *obj = *(void **)(self + 0x2B4);
        if (obj) { ((unsigned char *)obj)[0x4A] = 1; ((unsigned char *)obj)[0x4C] = 0; }
    }
    *(unsigned char *)(self + 0x2B8) = 0;
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma processor reset
#pragma pop
/* Returns nonzero if the indexed entry at +0x90 is active and the clamped
 * difference (state->field_19C - sCurrentGameTime) exceeds s_floatEpsilon[0]. */
int isCrushRecordFinished(void *state, int index) {
    /* Return the record's enabled byte at +0x90; when enabled, report whether the
       timer field at +0x19C minus the current game time has elapsed past epsilon
       (clamped at zero), else 0. */
    extern float s_floatEpsilon[];
    extern float sCurrentGameTime;
    extern float lbl_80561A44;  /* 0.0f */
    int active = *((unsigned char *)state + index * 0x1C + 0x90);
    if (active != 0) {
        float gameTime = sCurrentGameTime;
        float elapsed = *(float *)((char *)state + 0x19C) - gameTime;
        float clamped = lbl_80561A44;
        clamped = clamped > elapsed ? clamped : elapsed;
        active = !((float)__fabs(clamped) <= s_floatEpsilon[0]);
    }
    return active;
}

/* True when the crushmaster's +0x1A0 timestamp is positive (game time stamped at round end, -1.0 when reset). */ int isCrushRoundTimeSet(void *crushmaster) {
    extern float lbl_80561A44; /* 0.0f */
    /* Reports whether the object's float field at +0x1A0 is positive. */
    return *(float *)((char *)crushmaster + 0x1A0) > lbl_80561A44;
}

/* Returns 8, the entry count of the 8-slot registeredObjects table (getRegisteredObject's bound). */ int getRegisteredObjectCount(void) {
    /* Return the fixed constant 8. */
    return 8;
}

void fn_8017431C(int arg0, int arg1)
{
  extern int fn_802B04D4(float *);
  extern float getGroundHeightAndNormal(void *, float, float);
  extern void resetCarToDefaultAppearance();
  extern void invalidateIndex(short *);
  extern void setupGroundCameraFrame(void *, void *, float *);
  extern void PSVECNormalize(float *, float *);
  extern float lbl_80561A44;
  extern float lbl_80561A74;
  extern float lbl_80561AB0;
  extern float lbl_80561AC4;
  extern float lbl_80561ACC;
  extern float fltMinDist;
  extern float lbl_80561AD4;
  Fn8017431CFrame2 cam;
  float tgt[3];
  float dir[3];
  float sp38[2];
  float sp30[2];
  float sp28[2];
  float sp20[2];
  unsigned long long ret;
  Fn8017431CV2 pv;
  float sp8[2];
  char *obj;
  float *p;
  int inside;
  float dx;
  float dz;
  float dist;
  if ((*((unsigned char *) ((arg0 + (arg1 * 0x1C)) + 0x90))) != 0)
  {
    obj = (char *) getRegisteredObject(arg1);
    resetCarToDefaultAppearance();
    cam.mark = -1;
    invalidateIndex(&cam.mark);
    cam.zero = 0;
    p = (float *) (obj + 0x60);
    cam.m = *((Mat3f *) (obj + 0x3C));
    cam.pos = *((Vec3f *) (obj + 0x60));
    cam.v.a[0] = lbl_80561A44;
    cam.v.a[1] = lbl_80561A44;
    cam.v.a[2] = lbl_80561A44;
    sp38[0] = p[0];
    sp38[1] = p[2];
    if ((fn_802B04D4(p) != 0) || (isPositionClear(sp38) == 0))
    {
      sp8[0] = p[0];
      sp8[1] = p[2];
      ret = fn_80171FF0(sp8, 99, lbl_80561AC4, lbl_80561AC8);
      *((double *) (&pv)) = *((double *) (&ret));
      tgt[1] = lbl_80561A44;
      tgt[0] = pv.a;
      tgt[2] = pv.b;
      tgt[1] = getGroundHeightAndNormal(0, tgt[0], tgt[2]);
      inside = 0;
      if ((fn_802B04D4(p) != 0) && (isPointInBoundSet(sp38) == 0))
      {
        inside = 1;
      }
      if (inside != 0)
      {
        float dy = tgt[1] - p[1];
        float s = 4.0f;
        float k = 1.0f / s;
        float dx2 = tgt[0] - p[0];
        float dz = tgt[2] - p[2];
        cam.pos.a[0] = *((float *) (obj + 0x60));
        dir[2] = k * dz;
        cam.pos.a[1] = *((float *) (obj + 0x64));
        dir[1] = (dy * k) + (9.81f * s);
        dir[0] = dx2 * k;
        cam.pos.a[2] = *((float *) (obj + 0x68));
        cam.m.a[3] = 0.0f; cam.m.a[4] = 1.0f; cam.m.a[5] = 0.0f;
        cam.m.a[6] = dir[0]; cam.m.a[7] = 0.0f; cam.m.a[8] = dir[2];
        PSVECNormalize(&cam.m.a[6], &cam.m.a[6]);
        cam.m.a[2] = -cam.m.a[6];
        cam.m.a[0] = cam.m.a[8];
        cam.m.a[1] = 0.0f;
        cam.v.a[0] = dir[0];
        cam.v.a[1] = dir[1];
        cam.v.a[2] = dir[2];
      }
      else
      {
        float d;
        sp30[0] = tgt[0];
        sp30[1] = tgt[2];
        sp28[0] = tgt[0] - sp38[0];
        sp28[1] = tgt[2] - sp38[1];
        d = (float) mslSqrt((sp28[0] * sp28[0]) + (sp28[1] * sp28[1]));
        if (fltMinDist > d)
        {
          dist = fltMinDist;
        }
        else
        {
          dist = d;
        }
        dist = fltOne / dist;
        sp28[0] = sp28[0] * dist;
        sp28[1] = sp28[1] * dist;
        setupGroundCameraFrame(&cam, sp30, sp28);
        cam.pos.a[1] = cam.pos.a[1] + lbl_80561A3C;
        cam.v.a[0] = cam.m.a[6] * lbl_80561AD4;
        cam.v.a[1] = cam.m.a[7] * lbl_80561AD4;
        cam.v.a[2] = cam.m.a[8] * lbl_80561AD4;
      }
    }
    else
      if ((*((float *) (obj + 0x4C))) < lbl_80561AB0)
    {
      float d;
      sp20[0] = *((float *) (obj + 0x54));
      sp20[1] = *((float *) (obj + 0x5C));
      d = (float) mslSqrt((sp20[0] * sp20[0]) + (sp20[1] * sp20[1]));
      if (fltMinDist > d)
      {
        dist = fltMinDist;
      }
      else
      {
        dist = d;
      }
      dist = fltOne / dist;
      sp20[0] = sp20[0] * dist;
      sp20[1] = sp20[1] * dist;
      setupGroundCameraFrame(&cam, sp38, sp20);
    }
    (*((void (**)(void *, void *)) ((*((char **) obj)) + 0x54)))(obj, &cam);
  }
}

#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling on
extern "C" void fillCarEntryList(int *carList, int *entryList, int unused) {
    /* Fills entryList with a header (the entry count at carList +0x170 and a mode
     * flag from carList's vtable slot 0x24), then one 0x14-byte record per entry:
     * a byte saying the slot is NOT the player's truck, the slot index, and a
     * scaled offset carList +0x94 + (carList +0x98 + carList +0x9C) * config[5],
     * where config is the race settings table sCrushConfig. */
    extern float sCrushConfig[];
    register int *car;
    register int *config;
    register int *entry;
    register int index;
    register int *list;
    int notPlayer;
    car = carList;
    list = entryList;
    list[0] = car[0x170 / 4];
    list[1] = 1;
    *(unsigned char *)((unsigned char *)list + 0xD) = (unsigned char)((T746D0 *)car)->v9();
    entry = (int *)((unsigned char *)list + 0x10);
    *(unsigned char *)((unsigned char *)list + 0xC) = 0;
    config = (int *)sCrushConfig;
    index = 0;
    while (index < list[0]) {
        notPlayer = !((int (*)(int))isPlayerTruck)(index);
        *(unsigned char *)((unsigned char *)entry + 0x10) = (unsigned char)notPlayer;
        entry[1] = index;
        index += 1;
        entry[2] = car[0x94 / 4] + ((car[0x9C / 4] + car[0x98 / 4]) * config[5]);
        entry = (int *)((unsigned char *)entry + 0x14);
        car += 0x1C / 4;
    }
}
#pragma cplusplus reset
/* When the time left until the deadline (getGreenFlagTimeRemaining) drops below 0.0 (lbl_80561A44)
   and the tips overlay is hidden, draws the target marker (drawTargetMarker) above
   every active opponent car (all slots except the local player's car from
   GetPlayerCarIndex(-1) that pass the car manager's active check f6). */
void drawOpponentTargetMarkers(void **carManager) {
    extern float getGreenFlagTimeRemaining(void);
    extern int isTipsOverlayShown(void);
    extern int getRealCarRecordCount(void);
    extern int GetPlayerCarIndex(int);
    extern void drawTargetMarker(int);
    extern float lbl_80561A44;
    int carCount;
    int carIdx;
    if (getGreenFlagTimeRemaining() < lbl_80561A44 && isTipsOverlayShown() == 0) {
        carCount = getRealCarRecordCount();
        for (carIdx = 0; carIdx < carCount; carIdx++) {
            if (carIdx != GetPlayerCarIndex(-1) &&
                ((CarManagerSlots *)carManager)->f6(carIdx) != 0) {
                drawTargetMarker(carIdx);
            }
        }
    }
}
/* One camera key: a point on the ground plane (x, z) the camera can be parked at. */
typedef struct { float x, z; } CameraKey;
/* The list of camera keys a route/cutscene walks through. */
typedef struct { void *f0; CameraKey *keys; int keyCount; } CameraKeyList;
/* A camera frame (basis, position and view vector, as fn_8017431C builds one) with the
   ground-query handle setupGroundCameraFrame samples the terrain through right behind it. */
typedef struct {
    Mat3f m;      /* 0x00 camera basis: rows are right, up and view direction */
    Vec3f pos;    /* 0x24 camera position */
    Vec3f v;      /* 0x30 view vector */
    int zero;            /* 0x3C cleared by setupGroundCameraFrame */
    short tileIndex;     /* 0x40 ground tile the camera is over; -1 = not looked up */
    short pad42;
    int mode;            /* 0x44 camera mode; 2 = fixed key looking at the world origin */
    int groundResult1;   /* 0x48 ground-query result */
    int groundResult2;   /* 0x4C ground-query result */
} CameraKeyFrame;

/* Aim the camera at key `index` of a camera-key list: place it on that key's ground point
   and point it back at the world origin (the key negated and normalized), then set the
   frame up as a fixed key camera.  Returns 0 if the list holds no such key. */
/* Aim the camera at key `index` of a camera-key list; returns 0 if the index is out of range. */ int aimCameraAtKey(CameraKeyList *keyList, CameraKeyFrame *frame, int index) {
    extern double mslSqrt(float);
    extern void setupGroundCameraFrame(void *, void *, float *);
    /* fltNegOne = -1.0f, fltMinDist = 0.01f (shortest vector), fltOne = 1.0f */
    extern float fltOne, fltNegOne, fltMinDist;
    float dirXZ[2], length, minimum, scale;
    CameraKey *key;
    if (index < keyList->keyCount) {
        key = &keyList->keys[index];
        dirXZ[0] = key->x * fltNegOne;
        dirXZ[1] = key->z * fltNegOne;
        length = (float)mslSqrt(dirXZ[0] * dirXZ[0] + dirXZ[1] * dirXZ[1]);
        minimum = fltMinDist;
        minimum = (minimum > length) ? minimum : length;
        scale = fltOne / minimum;
        dirXZ[0] = dirXZ[0] * scale;
        dirXZ[1] = dirXZ[1] * scale;
        setupGroundCameraFrame(frame, key, dirXZ);
        frame->mode = 2;
        frame->groundResult1 = 0;
        frame->groundResult2 = 0;
        return 1;
    }
    return 0;
}

/* Small-data strings read by the timer/message update fn_80174918: the section
   attribute makes MWCC address them through r13 (symbol@sda21) like the
   original does, instead of a lis/addi pair. */
__declspec(section ".sdata") extern char lbl_8055A2DC[];
__declspec(section ".sdata") extern char lbl_8055A2E4[];
__declspec(section ".sdata") extern const char lbl_8055A2EC[4];

#pragma cplusplus on
extern "C" int GetPlayerCarIndex(int);
extern "C" int isPadAction12Pressed(int);
extern "C" void drawCarRadarPanel(void *, int, int, float);
extern "C" void hudDrawWidgetArt(void *, void *, void *, int);
extern "C" void formatTenthsTime(void *, int, float);
extern "C" void setUiTextRaw(void *, void *, void *, void *, ...);
extern "C" void hudDrawWidgetPair(void *, const char *, const char *, int);
extern "C" void boundedSprintf(void *, int, void *, float);
extern "C" void hudSetEntryText(void *, const char *, ...);
extern "C" float getGameElapsedSeconds(void *);
extern "C" float getTimerFraction(void *);
extern "C" void notifyScoreOverlayUpdate(int, int);
extern "C" float getGameTimeSeconds(void);
extern "C" void buildMessageEntry(void **, int, int, char *, double, ...);
extern "C" char sSubtaskMgrStrings[];
extern "C" float sCrushConfig[];
extern "C" int lbl_8055A2A0;
extern "C" float lbl_80561AD8;
extern "C" float lbl_80561AC8;
extern "C" float lbl_80561A74;
extern "C" float lbl_80561A54;
extern "C" float lbl_80561A44;
extern "C" float fltOne;
extern "C" float fltNegOne;
extern "C" float lbl_80561A3C;
extern "C" float lbl_80561ADC;
extern "C" void fn_80174918(const void *arg0, int arg1)
{
    struct Vec2 {
        float x;
        float y;
    };
    struct WidgetArt {
        int f00;
        Vec2 pos;
        int f0C;
        float w;
        float h;
        int color;
    };
    struct HudTextEntry {
        int f00;
        Vec2 pos;
        int f0C;
        float f10;
        int f14;
        int f18;
        int f1C;
    };
    struct CrushVtable {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual int f6(int);
    };
    struct HudVtable {
        virtual void f0();
        virtual HudTextEntry *getEntry(const char *);
        virtual void f2();
        virtual WidgetArt *getWidget(const char *);
    };

    char * const base = sSubtaskMgrStrings;
    int idx = GetPlayerCarIndex(arg1);
    int flag = 1;
    void *temp;
    if ((*((unsigned char *)sCrushConfig + 0x10) == 0) && (isPadAction12Pressed(arg1) == 0)) {
        flag = 0;
    }

    temp = *(void **)((unsigned char *)arg0 + 0x1A8);
    if (temp != 0) {
        char tmpBuf[0x20];
        if (flag != 0) {
            if (((CrushVtable *)arg0)->f6(idx) != 0) {
                ((void (*)(float, void *, int, int))drawCarRadarPanel)(140.0f, *(void **)((unsigned char *)arg0 + 0x1A8), *(int *)((unsigned char *)arg0 + 0x198), idx);
            }
        }

        int count = *(int *)((unsigned char *)arg0 + 0x170) - 1;
        unsigned char *p = (unsigned char *)arg0 + idx * 0x1C + 0x90;
        WidgetArt *v1 = (*(HudVtable **)((unsigned char *)arg0 + 0x1A8))->getWidget(base + 0x4C4);
        WidgetArt *v2 = (*(HudVtable **)((unsigned char *)arg0 + 0x1A8))->getWidget(base + 0x4D4);
        if (v2 == 0) {
            v2 = v1;
        }
        HudTextEntry *v3 = (*(HudVtable **)((unsigned char *)arg0 + 0x1A8))->getEntry(base + 0x4E4);

        for (int i = 0; i < count; i++) {
            int active = (i < *(int *)(p + 8));
            HudTextEntry entry;
            WidgetArt widget;
            widget.f00 = v1->f00;
            *(Fn8017431CV2 *)&widget.pos = *(Fn8017431CV2 *)&v1->pos;
            widget.f0C = v1->f0C;
            widget.w = v1->w;
            widget.h = v1->h;
            widget.color = v1->color;
            widget.pos.y += (float)i * v2->h;
            if (!active) {
                widget.color = 0x66FFFFFF;
            }
            hudDrawWidgetArt(*(void **)((unsigned char *)arg0 + 0x1A8), &widget, base + 0x4F4, 0);
            if (p[i + 0x10] != 0) {
                Vec2 saved = widget.pos;
                widget.pos.x += 5.0f;
                widget.pos.y += 4.0f;
                hudDrawWidgetArt(*(void **)((unsigned char *)arg0 + 0x1A8), &widget, base + 0x4F4, 0);
                widget.pos.x = saved.x;
                widget.pos.y = saved.y;
            }
            int pts = active ? *(int *)((unsigned char *)sCrushConfig + 0x14) * (p[i + 0x10] + 1) : 0;
            if (pts != 0) {
                entry.f00 = v3->f00;
                *(Fn8017431CV2 *)&entry.pos = *(Fn8017431CV2 *)&v3->pos;
                entry.f0C = v3->f0C;
                entry.f10 = v3->f10;
                entry.f14 = v3->f14;
                entry.f18 = v3->f18;
                entry.f1C = v3->f1C;
                float cy = widget.pos.y + widget.h * 0.5f;
                float cx = widget.pos.x + widget.w * 0.5f;
                entry.pos.x = cx;
                entry.pos.y = cy;
                hudSetEntryText(&entry, (const char *)&lbl_8055A2A0, pts);
            }
        }

        if (*((unsigned char *)sCrushConfig + 0x18) != 0) {
            float x = *(float *)((unsigned char *)arg0 + 0x19C) - getGameTimeSeconds();
            x = (0.0f > x) ? 0.0f : x;
            ((void (*)(void *, int, const char *, ...))boundedSprintf)(tmpBuf, 0x20, lbl_8055A2DC, (double)x);
        } else {
            float x = *(float *)((unsigned char *)arg0 + 0x19C) - getGameTimeSeconds();
            x = (0.0f > x) ? 0.0f : x;
            formatTenthsTime(tmpBuf, 0x20, x);
        }

        int total = *(int *)((unsigned char *)arg0 + 0x170);
        int alive = 0;
        unsigned char *cur = (unsigned char *)arg0;
        for (int ctr = total; ctr > 0; ctr--) {
            if ((*(unsigned char *)(cur + 0x91) == 0) && (*(unsigned char *)(cur + 0x90) != 0)) {
                alive++;
            }
            cur += 0x1C;
        }
        if (alive > 0) {
            setUiTextRaw(*(void **)((unsigned char *)arg0 + 0x1A8), lbl_8055A2E4, (void *)lbl_8055A2EC, tmpBuf);
            hudDrawWidgetPair(*(void **)((unsigned char *)arg0 + 0x1A8), base + 0x500, base + 0x510, 0);
        }

        struct Timer {
            float duration;
            float start;
        };
        struct CrushPlayer {
            unsigned char active;
            unsigned char dead;
            unsigned char pad[6];
            int f08;
            int f0C;
            unsigned char flags[12];
        };
        struct CrushState {
            unsigned char pad00[0x90];
            CrushPlayer players[8];
            int playerCount;
            Timer timer3;
            Timer timer1;
            Timer timer0;
            Timer timer2;
            int pad194;
            int f198;
            float endTime;
            int pad1A0[2];
            void *hud;
        };
        const CrushState *self = (const CrushState *)arg0;
        {
            float x = getGameElapsedSeconds((void *)&self->timer0) - self->timer0.start;
            int ok = 0;
            if ((x >= 0.0f) && (x < self->timer0.duration)) {
                ok = 1;
            }
            if (ok != 0) {
                float y = getTimerFraction((void *)&self->timer0);
                float val;
                if (y < -1.0f) {
                    val = -1.0f;
                } else if (y > 1.0f) {
                    val = 1.0f;
                } else if (y > 0.0f) {
                    val = y * (-2.0f * y * y) + (3.0f * y * y);
                } else {
                    val = y * (-2.0f * y * y) - (3.0f * y * y);
                }
                buildMessageEntry((void **)self->hud, (int)(base + 0x528), (int)(base + 0x538), 0, (double)val);
            }
        }
        {
            float x = getGameElapsedSeconds((void *)&self->timer1) - self->timer1.start;
            int ok = 0;
            if ((x >= 0.0f) && (x < self->timer1.duration)) {
                ok = 1;
            }
            if (ok != 0) {
                float y = getTimerFraction((void *)&self->timer1);
                float val;
                if (y < -1.0f) {
                    val = -1.0f;
                } else if (y > 1.0f) {
                    val = 1.0f;
                } else if (y > 0.0f) {
                    val = y * (-2.0f * y * y) + (3.0f * y * y);
                } else {
                    val = y * (-2.0f * y * y) - (3.0f * y * y);
                }
                buildMessageEntry((void **)self->hud, (int)(base + 0x548), (int)(base + 0x554), 0, (double)val);
            }
        }
        {
            float x = getGameElapsedSeconds((void *)&self->timer2) - self->timer2.start;
            int ok = 0;
            if ((x >= 0.0f) && (x < self->timer2.duration)) {
                ok = 1;
            }
            if (ok != 0) {
                float y = getTimerFraction((void *)&self->timer2);
                float val;
                if (y < -1.0f) {
                    val = -1.0f;
                } else if (y > 1.0f) {
                    val = 1.0f;
                } else if (y > 0.0f) {
                    val = y * (-2.0f * y * y) + (3.0f * y * y);
                } else {
                    val = y * (-2.0f * y * y) - (3.0f * y * y);
                }
                buildMessageEntry((void **)self->hud, (int)(base + 0x560), (int)(base + 0x574), 0, (double)val);
            }
        }
        {
            float x = getGameElapsedSeconds((void *)&self->timer3) - self->timer3.start;
            int ok = 0;
            if ((x >= 0.0f) && (x < self->timer3.duration)) {
                ok = 1;
            }
            if (ok != 0) {
                float y = getTimerFraction((void *)&self->timer3);
                float val;
                if (y < -1.0f) {
                    val = -1.0f;
                } else if (y > 1.0f) {
                    val = 1.0f;
                } else if (y > 0.0f) {
                    val = y * (-2.0f * y * y) + (3.0f * y * y);
                } else {
                    val = y * (-2.0f * y * y) - (3.0f * y * y);
                }
                buildMessageEntry((void **)self->hud, (int)(base + 0x588), (int)(base + 0x5A0), 0, (double)val);
            }
        }
    }

    {
        struct CrushPlayer {
            unsigned char active;
            unsigned char dead;
            unsigned char pad[6];
            int f08;
            int f0C;
            unsigned char flags[12];
        };
        struct CrushStateTail {
            unsigned char pad00[0x90];
            CrushPlayer players[8];
        };
        const CrushStateTail *self = (const CrushStateTail *)arg0;
        notifyScoreOverlayUpdate(
            GetPlayerCarIndex(arg1),
            *(int *)((unsigned char *)sCrushConfig + 0x14) *
                (self->players[idx].f0C + self->players[idx].f08));
    }
}
#pragma cplusplus reset

#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" __declspec(section ".sdata") const char lbl_8055A2EC[4];
/* Builds a message/value entry: look up two entries by key in a value table,
 * convert the numeric value through the first entry (or copy the second verbatim
 * when it is absent), then attach a printf-formatted string (or clear it). */
extern "C" void buildMessageEntry(void **table, int valueKey, int fallbackKey, char *format, double number, ...) {
    struct Dummy {
        virtual void *unused();
        virtual void *get(int);
    };
    struct Pair { int b, c; };
    extern void *interpolateHudEntry(void *, void *, void *, double);
    extern void hudSetEntryText(void *, const char *, ...);
    extern void drawEntryText(void *);
    extern void Abend_Panic(const char *, ...);
    extern int vsprintf(char *, const char *, void *);
    extern unsigned int strlen(const char *);
    extern const char lbl_803314F8[];
    char result[0x20];
    char text[0x80];
    void *value;
    void *params;
    va_list args;
    value = ((Dummy *)table)->get(valueKey);
    params = ((Dummy *)table)->get(fallbackKey);
    if (value != 0) {
        interpolateHudEntry(result, value, params, number);
    } else {
        int *dst = (int *)result;
        int *src = (int *)params;
        dst[0] = src[0];
#pragma cplusplus reset
        *(struct Pair *)(dst + 1) = *(struct Pair *)(src + 1);
#pragma cplusplus on
        dst[3] = src[3];
        *(float *)(result + 0x10) = *(float *)((char *)params + 0x10);
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
    }
    if (format != 0) {
        va_start(args, number);
        vsprintf(text, format, args);
        if (strlen(text) >= 0x80) {
            Abend_Panic(lbl_803314F8, strlen(text), format);
        }
        hudSetEntryText(result, lbl_8055A2EC, text);
    } else {
        drawEntryText(result);
    }
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma processor reset
#pragma cplusplus reset
typedef void (*ObjSlot4CCallback)(void *);
#pragma cplusplus on
/* C-linkage callback: dispatch virtual slot 0x4C (TObj4C::v4C) on the object so
   the virtual can stand in for a plain C function pointer. */
extern "C" void callObjectVirtualSlot4C(void *obj) {
    ((TObj4C *)obj)->v4C();
}

#pragma cplusplus reset
extern float lbl_80561A44, fltNegOne, lbl_80561A54, lbl_80561AB8, lbl_80561ADC, lbl_80561AE0, lbl_80561AE4, lbl_80561AE8;
extern char sSubtaskMgrStrings[];
__declspec(section ".sdata") extern char lbl_8055A2E4[];
extern void *getGameStateSub(void);
extern int isChallengeTaskActive(void), getStatTableValue(void), GetPlayerCarIndex(int);
extern float getGameTimeSeconds(void);
extern void drawCountdownTimer(void), getStatHandlerRank(void), notifyScoreOverlayUpdate(int, int);
extern void *getLocalizedText(const char *);
extern void formatTenthsTime(void *, int, float);
extern float measureStyledTextWidth(void *, void *);
extern void hudDrawWidgetPair(void *, const char *, const char *, int);
extern void hudPrintFormatted(void *, void *, void *, ...);
extern float fltOne;
static inline float HudEase(float t) {
    if (t < fltNegOne) return fltNegOne;
    if (t > fltOne) return fltOne;
    if (t > lbl_80561A44) return t * (-2.0f * t * t) + 3.0f * t * t;
    return t * (-2.0f * t * t) - 3.0f * t * t;
}
#pragma cplusplus on
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline off
extern "C" int updateCrushResultsHud(void *overlay, int player) {
  /* Refresh the crush-mode results HUD: format and fade/slide the player's score
     line and the remaining-time line into their panels during their timed windows.
     `overlay` holds the scene manager at +0x1A8 and a per-frame value at +0x19C;
     lbl_80561AB8/AE0/AE4/AE8 are the score/time window fade timing constants. */
 struct TextRect { int a; float b; int c,d; float e; int f,g,h; };
 struct SceneManager { virtual void *unused(); virtual void *get(const char *); };
 struct Frame { TextRect rect2; char text2[24]; TextRect rect1; char text1[20]; } frame;
 const char *labels = sSubtaskMgrStrings;
 struct SceneManager *manager; void *line1, *line2;
 float window1, startFade1, time, endFade1, window2, startFade2, endFade2, fade, ease, seconds;
 time = *(float *)((char *)getGameStateSub()+0x10);
 window1=lbl_80561AB8; startFade1=window1-lbl_80561AE0; endFade1=startFade1-lbl_80561AE4;
 window2=endFade1-lbl_80561AE8; startFade2=window2-lbl_80561AE0; endFade2=startFade2-lbl_80561AE4;
 manager=*(struct SceneManager **)((char *)overlay+0x1a8);
 line1=manager->get(labels+0x5d8);
 manager=*(struct SceneManager **)((char *)overlay+0x1a8);
 line2=manager->get(labels+0x5e8);
 if (time < endFade2) drawCountdownTimer();
 if (!isChallengeTaskActive()) {
   if (time < window1) {
     void *panel, *detail;
     fade=(time-startFade1)/(endFade1-startFade1); ease=fltOne;
     ease = ease < fade ? ease : fade;
     ease = ease > lbl_80561A44 ? ease : lbl_80561A44;
     ease=lbl_80561A44+ease*fltOne;
     manager=*(struct SceneManager **)((char *)overlay+0x1a8);
     panel=manager->get(labels+0x5f8);
     manager=*(struct SceneManager **)((char *)overlay+0x1a8);
     detail=manager->get(labels+0x604);
     notifyScoreOverlayUpdate(GetPlayerCarIndex(player),0);
     if (line1 && line2 && panel && detail) {
       hudPrintFormatted(line1,line2,getLocalizedText(labels+0x610),HudEase(ease));
       getStatHandlerRank(); ((void (*)(void *,int,int))formatGroupedInt)(frame.text1,0x14,getStatTableValue());
       frame.rect1.a=*(int *)panel;
       { int cword; int bword; bword=*(volatile int *)((char *)panel+4); cword=*(volatile int *)((char *)panel+8); *(int *)&frame.rect1.b=bword; frame.rect1.c=cword; } frame.rect1.d=*(int *)((char *)panel+12); frame.rect1.e=*(float *)((char *)panel+16); frame.rect1.f=*(int *)((char *)panel+20); frame.rect1.g=*(int *)((char *)panel+24); frame.rect1.h=*(int *)((char *)panel+28);
       frame.rect1.b-=lbl_80561A54*measureStyledTextWidth(&frame.rect1,frame.text1);
       hudPrintFormatted(&frame.rect1,detail,frame.text1,HudEase(ease));
     }
   }
   if (time < window2) {
     void *panel, *detail;
     hudDrawWidgetPair(*(void **)((char *)overlay+0x1a8),labels+0x500,labels+0x510,0);
     fade=(time-startFade2)/(endFade2-startFade2); ease=fltOne;
     ease = ease < fade ? ease : fade;
     ease = ease > lbl_80561A44 ? ease : lbl_80561A44;
     ease=lbl_80561A44+ease*fltOne;
     manager=*(struct SceneManager **)((char *)overlay+0x1a8);
     panel=manager->get(labels+0x62c);
     manager=*(struct SceneManager **)((char *)overlay+0x1a8);
     detail=manager->get(lbl_8055A2E4);
     if (line1 && line2 && panel && detail) {
       hudPrintFormatted(line1,line2,getLocalizedText(labels+0x638),HudEase(ease));
       fade=*(float *)((char *)overlay+0x19c)-getGameTimeSeconds();
       seconds=lbl_80561A44; seconds = seconds > fade ? seconds : fade;
       formatTenthsTime(frame.text2,0x14,seconds);
       frame.rect2.a=*(int *)panel;
       { int cword; int bword; bword=*(volatile int *)((char *)panel+4); cword=*(volatile int *)((char *)panel+8); *(int *)&frame.rect2.b=bword; frame.rect2.c=cword; } frame.rect2.d=*(int *)((char *)panel+12); frame.rect2.e=*(float *)((char *)panel+16); frame.rect2.f=*(int *)((char *)panel+20); frame.rect2.g=*(int *)((char *)panel+24); frame.rect2.h=*(int *)((char *)panel+28);
       frame.rect2.b+=lbl_80561A54*measureStyledTextWidth(&frame.rect2,frame.text2);
       hudPrintFormatted(&frame.rect2,detail,frame.text2,HudEase(ease));
     }
   }
 }
 return 1;
}
#pragma pop

#pragma cplusplus reset
extern float lbl_80561AEC;
/* No-argument float query with a fixed answer: always returns the constant 7.75 (lbl_80561AEC). */
/* Fixed-answer float query: always returns the 7.75 tuning constant (lbl_80561AEC). */ float getSevenPointSevenFiveScalar(void) { return lbl_80561AEC; }

/* No-argument query with a fixed answer: this object always reports true (1).
   Sits beside getSevenPointSevenFiveScalar (constant float) and updateRangeCallbackState (computed status query). */
/* No-argument query stub that always reports true (1), beside the constant-float getSevenPointSevenFiveScalar. */ int alwaysTrueStatusQuery(void) { return 1; }

#pragma push
#pragma cplusplus on
/* Updates state for the given index and invokes callbacks based on range/state checks; returns 1 if the status field equals 4. */
extern "C" int updateRangeCallbackState(void *self, int index) {
    class Query {
    public:
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void d16(); virtual void callback(int);
        virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21();
        virtual void d22(); virtual void d23(); virtual int query();
    };
    struct State { char pad[0x17C]; volatile float upper; };
    extern int GetPlayerCarIndex(int);
    extern float getGameElapsedSeconds(void *);
    extern int applyEffectTimeline(int, int);
    extern void showContinueMenu(void);
    extern float lbl_80561A44;
    float timeDelta;
    int inWindow;
    GetPlayerCarIndex(index);
    timeDelta = getGameElapsedSeconds((char *)self + 0x17C) - *(float *)((char *)self + 0x180);
    inWindow = timeDelta >= lbl_80561A44 &&
              timeDelta < ((State *)self)->upper;
    if (inWindow != 0) {
        ((Query *)self)->callback(index);
    } else {
        if (*(unsigned char *)((char *)self + 0x1B4) != 0)
            ((Query *)self)->callback(index);
        if (*(int *)((char *)self + 0x1B8) != 0)
            applyEffectTimeline(*(int *)((char *)self + 0x1B8), 0);
    }
    if (((Query *)self)->query() != 0)
        showContinueMenu();
    {
        int status = *(int *)((char *)self + 0x1AC);
        return (unsigned int)((4 - status) | (status - 4)) >> 31;
    }
}
#pragma cplusplus reset
#pragma pop
/* Return nonzero when the crushmaster's round has reached the ended state (results shown, awaiting finish). */
/* Returns nonzero when the crushmaster's round has reached the ended state (results shown, awaiting finish). */ int isCrushRoundEnded(CrushMaster *master) {
    return master->round.state == CRUSH_ROUND_ENDED;
}

extern void syncArtAnimTimes(void);
extern float sCurrentGameTime, fltOne, lbl_80561A44;
#pragma push
#pragma scheduling invalid_target
#pragma cplusplus on
/* Handle the crushmaster's 0x58 action query, or advance its round timer and
 * wake the round's children as the timer reaches its end. */
extern "C" int handleCrushMasterAction(void *master, int unused, int action) {
    class Query {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual int query();
    };
    int handled = 0;
    if (((Query *)master)->query() != 0 && action == 0x58) {
        if (*(volatile int *)((char *)master + 0x1AC) == 2)
            *((unsigned char *)master + 0x1B5) = 1;
        handled = 1;
    } else if (*(volatile int *)((char *)master + 0x1AC) != 0) {
        float endTime = sCurrentGameTime;
        if (*(volatile int *)((char *)master + 0x1AC) == 1 &&
            *((unsigned char *)master + 0x1BC) == 0) {
            if (*(float *)((char *)master + 0x1B0) > lbl_80561A44 &&
                endTime - *(float *)((char *)master + 0x1B0) < fltOne) {
                void *child;
                int timerHandle = *(int *)((char *)master + 0x1B8);
                *((unsigned char *)master + 0x1BC) = 1;
                if (timerHandle != 0) syncArtAnimTimes();
                child = *(void **)((char *)master + 0x1C0);
                if (child) { *((unsigned char *)child + 0x4A) = 1; *((unsigned char *)child + 0x4C) = 0; }
                child = *(void **)((char *)master + 0x1C4);
                if (child) { *((unsigned char *)child + 0x4A) = 1; *((unsigned char *)child + 0x4C) = 0; }
                child = *(void **)((char *)master + 0x1D4);
                if (child) { *((unsigned char *)child + 0x4A) = 1; *((unsigned char *)child + 0x4C) = 0; }
                child = *(void **)((char *)master + 0x1D8);
                if (child) { *((unsigned char *)child + 0x4A) = 1; *((unsigned char *)child + 0x4C) = 0; }
                {
                    float finalFloor;
                    float finalEnd;
                    int zero;
                    finalEnd = sCurrentGameTime;
                    zero = 0;
                    finalFloor = fltOne;
                    if ((*((volatile unsigned char *)master + 0x1B4) = zero) == 0)
                        *(float *)((char *)master + 0x1B0) = finalEnd - finalFloor;
                }
            }
        }
        handled = 1;
    }
    return handled;
}
#pragma scheduling on
#pragma cplusplus reset
#pragma pop

/* Copy a 0x24-byte table record's X/Y (+0x18/+0x1C) into outVec and its value
 * (+0x20) into outValue, write the 0x21F tag, and report success (1). */
/* Fills the caller's marker data from the car's 0x24-byte target-marker record: ground position (X, Z) at +0x18/+0x1C into outPosition, the fade/scale value at +0x20 into outValue, and marker kind 0x21F into outTypeTag; always reports success. */ int getCarTargetMarker(void *records, float *outPosition, float *outFade, int carIndex, int unused, int *outTypeTag) {
    char *record = (char *)records + carIndex * 0x24;
    *outTypeTag = 0x21F;
    outPosition[0] = *(float *)(record + 0x18);
    outPosition[1] = *(float *)(record + 0x1C);
    *outFade = *(float *)(record + 0x20);
    return 1;
}

extern void *getRegisteredObject();
extern float fltAheadScale;
extern float lbl_80561AF4;
extern void *getRegisteredObject(int);
#pragma scheduling on
/* Marker getter for a live car (same 6-argument interface as getCarTargetMarker): extrapolate the car's +0x54 vector 50 units ahead of its +0x60 position and write its X/Z as the marker position, with the 88/9 fade and type tag 0x21F; always reports success. */ int getCarAheadTargetMarker(void *records, float *outPosition, float *outFade, int carIndex, void *unusedArg, int *outTypeTag)
{
  float *car;
  float aheadX;
  float aheadScale;
  Vec3f ahead;
  car = (float *) getRegisteredObject(carIndex);
  aheadX = car[0x54 / 4];
  aheadScale = fltAheadScale;
  ahead.a[0] = (aheadX * aheadScale) + car[0x60 / 4];
  ahead.a[1] = (car[0x58 / 4] * aheadScale) + car[0x64 / 4];
  ahead.a[2] = (car[0x5C / 4] * aheadScale) + car[0x68 / 4];
  outPosition[0] = ahead.a[0];
  outPosition[1] = ahead.a[2];
  *outTypeTag = 0x21F;
  *outFade = 88.0f / 9.0f;
  return 1;
}
extern int getDeitySlotPlacement(int);
extern float remapCrushEffectTime(float);
#pragma paired_single off
void fn_80175B0C(char *arg0)
{
  float k = lbl_80561B04;
  float b;
  float a;
  float f24;
  float f25;
  float f26;
  float d[2];
  float v[2];
  float w[2];
  float len;
  float dy;
  float c;
  float s;
  float dx;
  float inv;
  double rad;
  float step = lbl_80561A38;
  float shrink = lbl_80561B08;
  float shrink24 = lbl_80561ABC; float min25 = lbl_80561B0C; float min26 = lbl_80561A80;
  float min24 = lbl_80561A78;
  int n;
  char *obj;
  char *out = arg0;
  int i = 0;
  for (; (*((int *) (arg0 + 0x124))) > i; i++, out += 0x24)
  {
    if (getDeitySlotPlacement(i) & 1)
    {
      a = lbl_80561AF8;
      b = lbl_80561A44;
    }
    else
    {
      a = lbl_80561A44;
      b = lbl_80561AFC;
    }
    f25 = remapCrushEffectTime(sCurrentGameTime);
    f26 = lbl_80561A38;
    f24 = lbl_80561B00;
    n = 0x13;
    do
    {
      obj = (char *) getRegisteredObject(i);
      v[0] = *((float *) (obj + 0x60));
      v[1] = *((float *) (obj + 0x68));
      d[0] = *((float *) (obj + 0x54));
      d[1] = *((float *) (obj + 0x5C));
      len = (float) mslSqrt((d[0] * d[0]) + (d[1] * d[1]));
      if (!(((float) __fabs(len)) <= s_floatEpsilon[0]))
      {
        inv = f24 / len;
        d[0] *= f24 / len;
        d[1] *= inv;
      }
      rad = randFloatInRange(3, k * a, (0, k * b));
      dx = d[0];
      c = (float) cos(rad);
      s = (float) sin(rad);
      w[0] = *((float *) (obj + 0x60));
      dy = d[1];
      d[0] = (dx * c) - (((double) dy) * s);
      d[1] = (dx * s) + ((0, dy * c));
      w[0] = (0, w[0] + d[0]);
      w[1] = d[1] + (*((float *) (obj + 0x68)));
      if (fn_80171EF8(v, w) != 0)
      {
        break;
      }
      f26 = shrink * f26;
      a -= step;
      b += step;
      f26 = (f26 > min26) ? (f26) : (min26);
      f25 = shrink * f25;
      f25 = (f25 > min25) ? (f25) : (min25);
      f24 = shrink24 * f24;
      f24 = (f24 > min24) ? (f24) : (min24);
    }
    while ((n--) > 0);
    *((float *) (out + 0x18)) = w[0];
    *((float *) (out + 0x1C)) = w[1];
    *((float *) (out + 0x20)) = f25;
    *((float *) (out + 0x24)) = f26 + sCurrentGameTime;
    *((char *) (out + 4)) = 0;
    *((int *) (out + 0x14)) = -1;
  }

}
#pragma cplusplus on
extern "C" void fn_80175D40(void *arg0) {
 class ObjView {
 public:
  virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
  virtual void f4(); virtual void f5();
  virtual int active(int);
 };
 float old[2],delta[2];
 union {unsigned long long bits;float v[2];} result;
 float base[2],d[2],v[2],w[2];
 float len,c,s,dx,dy,inv;
 double rad;
 float k=lbl_80561B04;
 float step=lbl_80561A38;
 float shrink=lbl_80561B08;
 float min26=lbl_80561A80;
 float min25=lbl_80561B0C;
 float shrink24=lbl_80561ABC;
 float min24=lbl_80561A78;
 float radius=lbl_80561AB4;
 float fallback=lbl_80561AC8;
 float a,b,f25,f26,f24;
 int i=0,n;
 char *obj;
 char *out=(char *)arg0+4;
 for(;i<*(int *)((char *)arg0+0x124);i++,out+=0x24) {
  obj=*(char **)((char *)arg0+0x128);
  if(((ObjView*)obj)->active(i)==0)continue;
  obj=(char *)getRegisteredObject(i);
  old[0]=*(float *)(obj+0x60);old[1]=*(float *)(obj+0x68);
  delta[1]=old[1]-*(float *)(out+0x18);
  delta[0]=old[0]-*(float *)(out+0x14);
  if(delta[0]*delta[0]+delta[1]*delta[1]<radius*radius||sCurrentGameTime>*(float *)(out+0x20)) {
   obj=(char *)getRegisteredObject(i);
   base[0]=*(float *)(obj+0x60);base[1]=*(float *)(obj+0x68);
   if(isPositionClear(base)) {
    a=lbl_80561AF8;
    b=lbl_80561AFC;
    f25=remapCrushEffectTime(sCurrentGameTime);
    f26=lbl_80561A38;
    f24=lbl_80561B00;
    n=0x13;
    do {
     obj=(char *)getRegisteredObject(i);
     v[0]=*(float *)(obj+0x60);
     v[1]=*(float *)(obj+0x68);
     d[0]=*(float *)(obj+0x54);
     d[1]=*(float *)(obj+0x5C);
     len=(float)mslSqrt(d[0]*d[0]+d[1]*d[1]);
     if(!((float)__fabs(len)<=s_floatEpsilon[0])) {
      inv=f24/len;
      d[0]*=inv;
      d[1]*=inv;
     }
     rad=randFloatInRange(3,k*a,k*b);
     dx=d[0];
     c=(float)cos(rad);
     s=(float)sin(rad);
     w[0]=*(float *)(obj+0x60);
     dy=d[1];
     d[0]=dx*c-dy*s;
     d[1]=dx*s+dy*c;
     w[0]=w[0]+d[0];
     w[1]=*(float *)(obj+0x68)+d[1];
     if(fn_80171EF8(v,w)!=0)break;
     f26=shrink*f26;
     a-=step;
     b+=step;
     f26=(f26>min26)?f26:min26;
     f25=shrink*f25;
     f25=(f25>min25)?f25:min25;
     f24=shrink24*f24;
     f24=(f24>min24)?f24:min24;
    } while(n-->0);
    *(float *)(out+0x14)=w[0];
    *(float *)(out+0x18)=w[1];
    *(float *)(out+0x1c)=f25;
    *(float *)(out+0x20)=f26+sCurrentGameTime;
   } else {
    result.bits=fn_80171FF0(base,10,lbl_80561AC8,lbl_80561AC8);
    *(float *)(out+0x14)=result.v[0];
    *(float *)(out+0x18)=result.v[1];
    *(float *)(out+0x1c)=min25;
    *(float *)(out+0x20)=fallback+sCurrentGameTime;
   }
  }
 }
}
#pragma cplusplus reset

/* Constant predicate in the physics/effects code: always returns 0 (false). */
/* Constant-0 predicate stub in the physics/effects code, reached only via dispatch tables (companion of alwaysFalseStubF's neighbor at 0x80176038). */ int alwaysFalseStubF(void) { return 0; }

/* Constant predicate stub: always returns 0 (false), reached through a dispatch table. */ int alwaysZeroStubD(void) {
    /* Constant predicate (returns 0 / false); likely a virtual getter reached through a dispatch table. */
    return 0;
}

#pragma cplusplus on
extern "C" void *getDeitySlot(int);
extern "C" void applyForceAtPoint(void *, float *, float *);
extern "C" void buildSceneLights(void *);
extern "C" float PSVECMag(float *);
extern "C" float lbl_80561AC0;
extern "C" float fltAheadScale;
extern "C" float fltMinDist;
extern "C" float lbl_80561B10;
extern "C" void fn_80176040(char *self, int a, int b)
{
  class ObjView {
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual int m20(int);
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void m30(int);
  };
  struct Entry {
    unsigned char f0;
    unsigned char f1;
    unsigned char pad[2];
    int f4;
    int f8;
    int fC;
    bool f10[8];
    float f18;
  };
  struct CrushObj {
    unsigned char pad0[0x90];
    Entry entries[8];
    int count;
    unsigned char pad1[0x8];
    float f17C;
    float f180;
    float f184;
    float f188;
    float f18C;
    float f190;
    unsigned char pad2[0x8];
    float f19C;
  };
  CrushObj *o;
  if ((*(ObjView **)(self + 0x128))->m20(a) == 0)
  {
    return;
  }
  if ((*(ObjView **)(self + 0x128))->m20(b) == 0)
  {
    return;
  }
  int c = -1;
  if (isPlayerTruck(a) != 0)
  {
    c = b;
  }
  else if (isPlayerTruck(b) != 0)
  {
    c = a;
  }
  if (c == -1)
  {
    return;
  }
  if (a == c)
  {
    a = b;
  }
  int n = rateTruckDirectionMatch((void *)a, c);
  o = *(CrushObj **)(self + 0x128);
  float zero = lbl_80561AC0;
  o->f180 = zero;
  o->f190 = zero;
  if (n >= 1)
  {
    o->f188 = zero;
    ((ObjView *)getDeitySlot(c))->m30(a);
    updateTruckEffectSlots(c);
    float f31 = sCurrentGameTime;
    o->entries[c].f0 = 0;
    o->entries[c].f18 = f31;
    o->f180 = getGameElapsedSeconds(&o->f17C);
    o->entries[a].f10[o->entries[a].f8++] = (n == 2);
    if (n == 2)
    {
      o->entries[a].fC++;
    }
    int cnt = 0;
    char *q = (char *)o;
    for (int i = 0; i < o->count; i++, q += 0x1C)
    {
      if ((*(unsigned char *)(q + 0x91) == 0) && (*(unsigned char *)(q + 0x90) != 0))
      {
        cnt++;
      }
    }
    if (cnt == 0)
    {
      float f = lbl_80561A44;
      float g = o->f19C - f31;
      f = (f > g) ? f : g;
      f = lbl_80561A54 + f;
      if (f < lbl_80561A44)
      {
        g = f - lbl_80561A54;
      }
      else
      {
        g = lbl_80561A54 + f;
      }
      o->entries[a].f4 = (int)g;
    }
    if (n == 2)
    {
      Vec3f sp20;
      Vec3f sp14;
      Vec3f sp8;
      o->f190 = getGameElapsedSeconds(&o->f18C);
      char *p = (char *)getRegisteredObject(a);
      sp8.a[0] = (*(float *)(p + 0x60)) + ((*(float *)(p + 0x54)) * fltAheadScale);
      sp8.a[1] = (*(float *)(p + 0x64)) + ((*(float *)(p + 0x58)) * fltAheadScale);
      sp8.a[2] = (*(float *)(p + 0x68)) + ((*(float *)(p + 0x5C)) * fltAheadScale);
      char *q = (char *)getRegisteredObject(c);
      sp14.a[0] = sp8.a[0] - (*(float *)(q + 0x60));
      sp14.a[1] = sp8.a[1] - (*(float *)(q + 0x64));
      sp14.a[2] = sp8.a[2] - (*(float *)(q + 0x68));
      float mag = PSVECMag(sp14.a);
      float inv = fltOne / ((fltMinDist > mag) ? fltMinDist : mag);
      sp14.a[0] *= inv;
      sp14.a[1] *= inv;
      sp14.a[2] *= inv;
      float scale = (lbl_80561A78 * (*(float *)(q + 0xD4))) / lbl_80561B10;
      sp14.a[0] *= scale;
      sp14.a[1] *= scale;
      sp14.a[2] *= scale;
      sp14.a[1] = (lbl_80561B0C * (*(float *)(q + 0xD4))) / lbl_80561B10;
      sp20 = *(Vec3f *)(q + 0x60);
      sp20.a[1] += lbl_80561A54;
      applyForceAtPoint(q, sp14.a, sp20.a);
      buildSceneLights(q);
    }
  }
  else
  {
    float f = getGameElapsedSeconds(&o->f184) - o->f188;
    int i = 0;
    if ((f >= lbl_80561A44) && (f < o->f184))
    {
      i = 1;
    }
    if (i == 0)
    {
      o->f188 = getGameElapsedSeconds(&o->f184);
    }
  }
}
#pragma cplusplus reset
/* No-op placeholder. */
/* Empty reserved slot (a bare blr) placed immediately ahead of initUnitStateDefaults6404, the .ctors initializer that resets the global config struct lbl_80430378 and its companion words in lbl_8055E398..; no decompiled code calls it, so this build leaves it without a body. */ void noopReservedInitStub(void) {
}

/* Configuration setup at 0x80173058. Vtable offsets and the 64-bit pair return
 * follow the original loads/calls; the pair is returned in r3:r4, not f1:f2. */
typedef union { unsigned long long bits; float value[2]; } ConfigPair73058;
#pragma cplusplus on
struct Config73058 {
virtual void pad0();
virtual int contains(const char *);
virtual void pad2();
virtual void pad3();
virtual void pad4();
virtual void pad5();
virtual int integer(const char *, int);
virtual void pad7();
virtual float number(const char *, float);
virtual void pad9();
virtual unsigned char boolean(const char *, int);
virtual void pad11();
virtual void pad12();
virtual unsigned long long pair(const char *);
virtual void pad14();
virtual void pad15();
virtual void pad16();
virtual void pad17();
virtual void pad18();
virtual void pad19();
virtual void pad20();
virtual Config73058 *section(const char *);
};
#pragma cplusplus reset
extern void *getTrackRootObject(void);
extern int createSaveObject(const char *);
extern int getRealCarRecordCount(void);
extern char *getDifficultySettingString(const char *);
extern void *operatorNew(unsigned int, void *);
extern void *createAnimList(void *, int);
extern void *memset(void *, int, unsigned long);
extern void Abend_Log(void *, ...);
extern char sSubtaskMgrStrings[];
__declspec(section ".sdata") extern char lbl_8055A2B0[], lbl_8055A2B8[], lbl_8055A2C0[];
extern float sCrushConfig[];
extern float lbl_80561A94, lbl_80561A98, lbl_80561A9C, lbl_80561AA0;
extern float lbl_80561AA4, lbl_80561AA8, lbl_80561AAC, lbl_80561AB0;
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
#pragma cplusplus on
/* Initialise a freshly allocated crushmaster from the config file: set up the
   per-car radar records, load the crush tuning values into sCrushConfig, read
   the radar pair overrides, make the round's DSA player and reset the round. */
/* Initialize a freshly allocated crushmaster from the config file: set up per-car radar records, load crush tuning values and radar overrides, then create the round's DSA player and reset the round. */ extern "C" void initCrushMaster(unsigned char *crush) {
    struct { const char *p; } labelsBox;
    labelsBox.p = sSubtaskMgrStrings;
    const char *&labels = labelsBox.p;
    char key[0x20];
    register float initialTime;
    ConfigPair73058 pair;
    Config73058 *config, *root;
    char *sectionName;
    unsigned char *record;
    unsigned char *entry;
    int carIndex;
    void *animPlayer;
    *(int *)(crush + 0x1A8) = createSaveObject(labels + 0x1FC);
    *(int *)(crush + 0x170) = getRealCarRecordCount();
    record = crush;
    initialTime = -1.0f;
    entry = crush + 0x90;
    for (carIndex = 0; carIndex < *(int *)(crush + 0x170); record += 0x1C, entry += 0x1C, ++carIndex) {
        record[0x91] = isPlayerTruck(carIndex);
        record[0x90] = 1;
        *(float *)(record + 0xA8) = initialTime;
        *(int *)(record + 0x9C) = 0;
        *(int *)(record + 0x98) = 0;
        *(int *)(record + 0x94) = 0;
        memset(entry + 0x10, 0, 8);
    }
    sectionName = getDifficultySettingString(labels + 0x20C);
    root = *(Config73058 **)((unsigned char *)getTrackRootObject() + 0x20);
    config = root->section( sectionName);
    *(float *)(crush + 0x1A4) = config->number( lbl_8055A2B0, lbl_80561A94);
    sCrushConfig[0] = lbl_80561A98 * config->number( labels + 0x218, 160.0f);
    sCrushConfig[1] = lbl_80561A98 * config->number( labels + 0x224, lbl_80561AA0);
    sCrushConfig[2] = config->number( labels + 0x230, lbl_80561AA4);
    sCrushConfig[3] = config->number( labels + 0x240, lbl_80561AA8);
    ((unsigned char *)sCrushConfig)[0x10] = config->boolean( labels + 0x250, 0);
    ((unsigned char *)sCrushConfig)[0x11] = config->boolean( labels + 0x264, 0);
    *(int *)((unsigned char *)sCrushConfig + 0x14) = config->integer( labels + 0x278, 10);
    ((unsigned char *)sCrushConfig)[0x18] = config->boolean( labels + 0x288, 0);
    sCrushConfig[7] = config->number( labels + 0x2A0, lbl_80561A38);
    sCrushConfig[8] = config->number( labels + 0x2AC, lbl_80561AAC);
    sCrushConfig[9] = config->number( labels + 0x2B8, fltOne);
    sCrushConfig[10] = config->number( labels + 0x2C8, lbl_80561AB0);
    *(int *)(crush + 8) = 0;
    root = *(Config73058 **)((unsigned char *)getTrackRootObject() + 0x20);
    {
        Config73058 *config2 = root->section( lbl_8055A2B8);
        if (config2) {
            int j = 0;
            for (;;) {
                ((void (*)(void *, int, const char *, ...))boundedSprintf)(key, 0x20, lbl_8055A2C0, j);
                if (!config2->contains( key) || *(int *)(crush + 8) + 1 > *(int *)(crush + 0xC)) break;
                pair.bits = config2->pair( key);
                {
                    int index = *(int *)(crush + 8);
                    float *data = *(float **)(crush + 4);
                    ++j;
                    *(int *)(crush + 8) = index + 1;
                    data[index * 2] = pair.value[0];
                    data[index * 2 + 1] = pair.value[1];
                }
            }
        }
    }
    animPlayer = operatorNew(8, (void *)(labels + 0x2DC));
    if (animPlayer) animPlayer = createAnimList(animPlayer, 1);
    *(void **)(crush + 0x1B8) = animPlayer;
    ((void (*)(void *))fn_8017353C)(crush + 0x1AC);
    ((void (*)(void *))resetCrushRound)(crush + 0x1AC);
    Abend_Log((void *)(labels + 0x2F0), *(float *)(crush + 0x1A4),
        sCrushConfig[0] / lbl_80561A98, sCrushConfig[1] / lbl_80561A98,
        sCrushConfig[2], sCrushConfig[3]);
}
#pragma pop

#pragma cplusplus reset
