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
 #pragma cplusplus reset
/* A colour as the CPU keeps it: 0xAARRGGBB.  The FIFO writer (drawFifoTriangles)
   rotates it left 8 to put GX's R,G,B,A byte order on the bus. */
typedef unsigned int RgbaColor;
/* A vertex for the indexed-triangle writer DrawList_SubmitTriangles: position (pos),
   colour (w) and one texture coordinate (a = S, b = T). */
typedef struct { float pos[3]; RgbaColor w; float a, b; } Elem_801720FC;
typedef struct { float m[12]; float v[3]; } Fn8017431CCam;
typedef union { unsigned long long ull; float f[2]; } Fn8017431CPair;
typedef struct { float a[9]; } Fn8017431CM9;
typedef struct { float a[3]; } Fn8017431CV3;
typedef struct { Fn8017431CM9 m; Fn8017431CV3 pos; Fn8017431CV3 v; } Fn8017431CFrame;
typedef struct { int zero; short mark; } Fn8017431CMark;
typedef struct { float a, b; } Fn8017431CV2;
typedef struct { void *pad[8]; int (*m20)(void *, int); void *pad2[3]; void (*m30)(void *, int); } Fn80176040VT;
 typedef struct { Fn80176040VT *vt; } Fn80176040Obj;
    typedef struct { Fn8017431CM9 m; Fn8017431CV3 pos; Fn8017431CV3 v; int zero; short mark; } Fn8017431CFrame2;
   /* One entry of the effect table built by fn_8017353C: a count, a name in
      lbl_80330F48 and an owner pointer into the object. */
   typedef struct { int n; char *a; char *b; } Ent_8017353C;
extern float PSQUATMultiply(void *, void *);

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#define FOURCC_PCAR 0x50434152 /* 'PCAR' player truck, stored at +0x10 of a car resource */
extern void *getRegisteredObject();
extern void resetAnimPlayer();
extern float lbl_80561A50;
/* A Sound object (created by fn_80207848). Its update (Sound3D_update) acts on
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
   changes (cacheGeneration): fn_801312EC stores the key, fn_80131318 resolves it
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
 #define CRUSH_ROUND_ENDED 2 /* round.state: results shown, awaiting finish (fn_801758B8) */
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
extern double fn_8002F234(float), cos(double), sin(double);
extern float randFloatInRange(int,float,float);
extern unsigned long long fn_80171FF0(void *,int,float,float);
extern int fn_80171EF8(const void *,const void *);
extern float lbl_80558DC4[];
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

/* Callback wrapper (like fn_80171D18 below): forward to fn_80171930 with the
 * pointer backed up to its enclosing structure (userData - 4).  fn_80171930 is
 * one of the same family of handlers but the game left it empty: its body is a
 * single blr. */
void fn_80171D10(int userData) { fn_80171930(userData - 4); }

/* Callback wrapper: forward to firePendingTriggers with the pointer backed up to its enclosing structure (userData - 4). */
void fn_80171D18(int userData) { firePendingTriggers(userData - 4); }

/* Callback wrapper: forward to fn_80171A4C with the pointer backed up to its enclosing structure (userData - 4). */
void fn_80171D20(int userData) { fn_80171A4C(userData - 4); }

/* Callback wrapper: forward to fn_80171A80 with the pointer backed up to its enclosing structure (userData - 4). */
void fn_80171D28(int userData) { fn_80171A80(userData - 4); }

/* Callback wrapper (like fn_80171D10 above): hand the callback's userData to
 * fn_80171CE0 backed up to its enclosing structure (userData - 4).  Like
 * fn_80171930, fn_80171CE0 is one of these handlers that the game left empty:
 * its body is a single blr, so this wrapper does nothing at runtime. */
void fn_80171D30(int userData) { fn_80171CE0(userData - 4); }

/* Return nonzero if the indexed record has a nonzero flag at offset 0x20 + LFO table index (+0x30). */
int fn_80171D38(int arg0) {
    unsigned char record[0x68];
    int lfoIndex;
    int result = 0;
    if (copyPadStateRecord(record, arg0) != 0) {
        lfoIndex = *(int *)(__AXFXGetLfoSinTable_801297F4() + 0x30);
        if (*(record + 0x20 + lfoIndex) != 0)
            result = 1;
    }
    return result;
}

/* Calls fn_8018F76C for indices 0..3 on the object/context returned by getRegisteredObject. */
void fn_80171D94(int unused) {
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
int fn_80171DE4(void *point) {
    extern int fn_80139EC4(int, float, float);
    extern int lbl_8055E3A4;

    /* Returns 1 if a global spatial container exists and the given 2D point hits it. */
    int hit = 0;

    if (lbl_8055E3A4 != 0 && fn_80139EC4(lbl_8055E3A4, *(float *)point, *(float *)((char *)point + 4)) != 0) {
        hit = 1;
    }

    return hit;
}

#pragma scheduling invalid_target
int fn_80171E3C(void *__restrict arg0) {
    extern int fn_802B04D4(float *);
    extern int fn_80139EC4(int, float, float);
    extern int lbl_8055E3A4;
    extern float lbl_80561A38;
    float last = *(float *)((char *)arg0 + 4);
    float position[3];

    position[0] = *(float *)arg0;
    position[1] = lbl_80561A38;
    position[2] = last;
    if (fn_802B04D4(position)) return 0;
    if (lbl_8055E3A4 && fn_80139EC4(lbl_8055E3A4, *(float *)arg0, *(float *)((char *)arg0 + 4))) return 0;
    return 1;
}

/* Return whether the car in the given slot is the player's truck: its resource
 * (getRegisteredObject, with the slot index forwarded in r3) has the 'PCAR' magic at +0x10. */
int fn_80171EC0(int carIndex) {
    return *(int *)((char *)getRegisteredObject() + 0x10) == FOURCC_PCAR;
}

extern float lbl_80561A3C, lbl_80561A40;
#pragma processor 750
#pragma use_lmw_stmw off
int fn_80171EF8(const void *arg0, const void *arg1) {
    struct Frame {
        float coords[2];
        volatile float savedX;
        volatile float savedY;
        double point;
    } f;
    float dx;
    float dy;
    float sum;
    float distance;
    float limit;
    float step;
    float t;
    dy = ((const float *)arg0)[1] - ((const float *)arg1)[1];
    dx = ((const float *)arg0)[0] - ((const float *)arg1)[0];
    sum = dx * dx + dy * dy;
    f.savedY = dy;
    f.savedX = dx;
    distance = (float)fn_8002F234(sum);
    step = lbl_80561A3C / distance;
    limit = lbl_80561A40 - step;
    t = step;
    goto check;
    do {
        f.coords[1] = ((const float *)arg0)[1] + (((const float *)arg1)[1] - ((const float *)arg0)[1]) * t;
        f.coords[0] = ((const float *)arg0)[0] + (((const float *)arg1)[0] - ((const float *)arg0)[0]) * t;
        f.point = *(double *)f.coords;
        if (fn_80171E3C(&f.point) == 0)
            return 0;
        t += step;
    check:
        ;
    } while (t < limit);
    return 1;
}

#pragma push
#pragma processor 750
unsigned long long fn_80171FF0(void *arg0, int arg1, float angle, float step)
{
  extern float fn_80129DC4(int, float, float);
  extern double cos(double);
  extern int fn_80171E3C(void *);
  extern float lbl_80561A44;
  extern float lbl_80561A48;
  float pos[2];
  extern double sin(double);
  float off[2];
  float rad;
  float c;
  float zero;
  float s;
  float temp2;
  zero = lbl_80561A44;
  while ((arg1--) > 0)
  {
    float temp;
    off[0] = angle;
    off[1] = zero;
    rad = fn_80129DC4(3, zero, lbl_80561A48);
    c = (float) cos(rad);
    s = (float) sin(rad);
    temp2 = off[1];
    off[1] = (off[0] * s) + (temp2 * c);
    temp = *(((float *) arg0) + 1);
    pos[1] = temp + off[1];
    off[0] = (angle * c) - (s * zero);
    pos[0] = (*((float *) arg0)) + off[0];
    if (fn_80171E3C(pos) != 0)
    {
      break;
    }
    angle += step;
  }

  return *((unsigned long long *) pos);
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
RgbaColor fn_801720E0(RgbaColor color) {
    return ((color >> 1) & 0x7F7F7F) | (color & 0xFF000000);
}
#pragma pop

#pragma scheduling invalid_target
void fn_801720FC(float *__restrict arg0, int arg1, float arg2) {
    extern float PSVECMag(float *);
    extern float lbl_8055E3A8;
    extern float lbl_80561A40, lbl_80561A44, lbl_80561A4C, lbl_80561A50, lbl_80561A54, lbl_80561A58;
    extern double lbl_80561A60;
    extern unsigned short lbl_802F9520[];
    extern void fn_802C8BD0(int);
    extern void DrawList_SubmitTriangles(void *, int, void *, int);
    extern void DrawList_RestoreNormalMode(void);
    struct {
        unsigned short s[6];
        float v2[3];
        float v3[3];
        float v1[3];
        Elem_801720FC e[5];
    } L;
    Elem_801720FC *p;
    unsigned short *src;
    unsigned int t;
    float scale;
    float mag;
    float k;
    int r;
    int i;

    scale = lbl_80561A4C * arg2;
    L.v1[0] = lbl_80561A44;
    L.v1[1] = lbl_80561A50;
    L.v1[2] = lbl_80561A44;
    L.v2[0] = lbl_80561A40;
    L.v2[1] = lbl_80561A44;
    L.v2[2] = lbl_80561A44;
    L.v3[0] = lbl_80561A44;
    L.v3[1] = lbl_80561A44;
    L.v3[2] = lbl_80561A40;
    mag = PSVECMag(L.v1);
    if (!((float)__fabs(mag) <= lbl_80558DC4[0])) {
        k = -arg2 / mag;
        L.v1[0] *= k;
        L.v1[1] *= k;
        L.v1[2] *= k;
    }
    mag = PSVECMag(L.v2);
    if (!((float)__fabs(mag) <= lbl_80558DC4[0])) {
        k = scale * lbl_80561A54 / mag;
        L.v2[0] *= k;
        L.v2[1] *= k;
        L.v2[2] *= k;
    }
    mag = PSVECMag(L.v3);
    if (!((float)__fabs(mag) <= lbl_80558DC4[0])) {
        k = scale * lbl_80561A54 / mag;
        L.v3[0] *= k;
        L.v3[1] *= k;
        L.v3[2] *= k;
    }
    L.e[0].pos[0] = lbl_80561A44;
    L.e[0].pos[1] = lbl_80561A44;
    L.e[0].pos[2] = lbl_80561A44;
    L.e[1].pos[0] = L.v1[0] + L.v2[0] * lbl_80561A50;
    L.e[1].pos[1] = L.v1[1] + L.v2[1] * lbl_80561A50;
    L.e[1].pos[2] = L.v1[2] + L.v2[2] * lbl_80561A50;
    L.e[2].pos[0] = L.v1[0] + L.v2[0] * lbl_80561A40;
    L.e[2].pos[1] = L.v1[1] + L.v2[1] * lbl_80561A40;
    L.e[2].pos[2] = L.v1[2] + L.v2[2] * lbl_80561A40;
    L.e[3].pos[0] = L.v1[0] + L.v3[0] * lbl_80561A50;
    L.e[3].pos[1] = L.v1[1] + L.v3[1] * lbl_80561A50;
    L.e[3].pos[2] = L.v1[2] + L.v3[2] * lbl_80561A50;
    L.e[4].pos[0] = L.v1[0] + L.v3[0] * lbl_80561A40;
    L.e[4].pos[1] = L.v1[1] + L.v3[1] * lbl_80561A40;
    L.e[4].pos[2] = L.v1[2] + L.v3[2] * lbl_80561A40;
    r = fn_801720E0(arg1);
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
    fn_802C8BD0(*(int *)&lbl_8055E3A8);
    DrawList_SubmitTriangles(L.e, 5, L.s, 6);
    DrawList_RestoreNormalMode();
    t = L.e[0].w; *(volatile unsigned int *)&L.e[0].w = t & 0x3FFFFFFF;
    t = L.e[1].w; *(volatile unsigned int *)&L.e[1].w = t & 0x3FFFFFFF;
    t = L.e[2].w; *(volatile unsigned int *)&L.e[2].w = t & 0x3FFFFFFF;
    t = L.e[3].w; *(volatile unsigned int *)&L.e[3].w = t & 0x3FFFFFFF;
    t = L.e[4].w; *(volatile unsigned int *)&L.e[4].w = t & 0x3FFFFFFF;
    fn_802C8BD0(-1);
    DrawList_SubmitTriangles(L.e, 5, L.s, 6);
    DrawList_RestoreNormalMode();
}
#pragma scheduling on
extern void *DrawList_getCurrentMatrix(void);
extern double fn_8002EFB4(float, double);
extern float lbl_80561A44, lbl_80561A68, lbl_80561A6C;
extern float lbl_80561A70, lbl_80561A74, lbl_80561A7C;
extern double lbl_80561A88;
extern double lbl_80561A60;
extern float lbl_80561A70, lbl_80561A74;
#pragma optimization_level 4
void fn_8017248C(int arg0) {
    float sp[3];
    void *state;
    void *camera;
    float value;
    float clamp;
    float temp_f31;
    float temp_f30;
    float temp_f29;
    float wave;
    float offset;

    state = getRegisteredObject(arg0);
    camera = DrawList_getCurrentMatrix();
    value = (PSQUATMultiply((char *)state + 0x60,
                            (char *)camera + 0x24) - lbl_80561A68) /
            lbl_80561A6C;
    if ((clamp = lbl_80561A40) < value) {
        clamp = value;
    } else {
        clamp = clamp;
    }
    if (clamp > lbl_80561A44) {
        clamp = lbl_80561A44;
    } else {
        clamp = clamp;
    }

    temp_f31 = lbl_80561A70 + (clamp * lbl_80561A70);
    sp[0] = *(float *)((char *)state + 0x60);
    temp_f30 = lbl_80561A74;
    sp[1] = *(float *)((char *)state + 0x64);
    temp_f29 = lbl_80561A78;
    sp[2] = *(float *)((char *)state + 0x68);

    wave = (float)fn_8002EFB4(
        (lbl_80561A7C * (lbl_80561A80 * (float)arg0)) + sCurrentGameTime,
        lbl_80561A88) - lbl_80561A40;
    offset = temp_f30 + (temp_f29 * (lbl_80561A40 - ((wave * wave) / lbl_80561A40)));
    sp[1] += offset;
    fn_801720FC(sp, -0x100, temp_f31);
}
float fn_801725C8(float arg0) {
    /* Remap arg0 from the range [lbl_8043038C[2], lbl_8043038C[3]] to
       [lbl_8043038C[0], lbl_8043038C[1]], clamping the normalized value to [0, 1]. */
    extern float lbl_8043038C[];
    extern float lbl_80561A40;
    extern float lbl_80561A44;
    float rangeStart = lbl_8043038C[2];
    float rangeEnd = lbl_8043038C[3];
    float outStart = lbl_8043038C[0];
    float outEnd = lbl_8043038C[1];
    float normalized = (arg0 - rangeStart) / (rangeEnd - rangeStart);
    float t = lbl_80561A40;
    t = (t < normalized) ? t : normalized;
    t = (t > lbl_80561A44) ? t : lbl_80561A44;
    return outStart + t * (outEnd - outStart);
}
#pragma dont_inline reset

/* Compare two objects by dot product of their vectors at +0x118, weighted with object A's threshold at +0x25D4 and lbl_8043038C coefficients, returning 2/1/0 by threshold bands. */
int fn_80172624(void *arg0, int arg1) {
      extern void *getRegisteredObject();
  extern float PSQUATMultiply(void *, void *);
    extern float lbl_8043038C[];
    void *objectA = getRegisteredObject((int)arg0);
    void *objectB = getRegisteredObject(arg1);
    float dot = PSQUATMultiply((char *)objectA + 0x118, (char *)objectB + 0x118);
    float objectAThreshold = *(float *)((char *)objectA + 0x25D4);
    float upperWeight = lbl_8043038C[9];
    int result;
    float score = upperWeight * dot + lbl_8043038C[10] * objectAThreshold;
    result = 0;
    if (score >= lbl_8043038C[8])
        return 2;
    if (score >= lbl_8043038C[7])
        result = 1;
    return result;
}

/* Allocate and initialize a 0x12C-byte object with vtable, runtime value, and owner pointer. */
void *fn_801726C4(void *owner) {
    extern void *operatorNew(unsigned int, void *);
    extern char lbl_80330F48[];
    extern char lbl_80330FE8[];
    void *object = operatorNew(0x12C, lbl_80330F48);
    if (object != 0) {
        *(void **)object = lbl_80330FE8;
        *(int *)((char *)object + 0x124) = fn_801EA994();
        *(void **)((char *)object + 0x128) = owner;
    }
    return object;
}

unsigned char *__AXGetStackHead();                             /* extern */
void formatGroupedInt(void *, int, int);          /* extern */
void fn_80130980(void *, int, int, float); /* extern */
void fn_801312EC(void *, void *);      /* extern */
int fn_80131318();                              /* extern */
void boundedSprintf(void *, int, void *, float); /* extern */
void buildMessageEntry(void **, int, int, char *, double, ...);
void fn_80147230(void *, const char *, ...);
int fn_801609C4(int);                               /* extern */
/* fn_802ADFF4/fn_802AE02C/fn_802AE0B8 (ArtAnimManager start/pause/resume) are
   declared where they are used, with their real (manager, cue) signature. */
void fn_802AE168(void *);                           /* extern */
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
extern float fn_8001DAE8(void *);
extern float fn_801B306C(void);
extern int isChallengeTaskActive(void);
extern int fn_80179630(int);
extern int fn_80179650(void);
extern int fn_80009C84(void);
extern void fn_801CB5DC(int, int, int);
extern void fn_801CB648(int, int, float);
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
    extern void fn_802ADFF4(void *, int);  /* ArtAnimManager::StartAnim(manager, cue) */
    extern void fn_802AE02C(void *, int);  /* ArtAnimManager::PauseAnim(manager, cue) */
    extern void fn_802AE0B8(void *, int);  /* ArtAnimManager::ResumeAnim(manager, cue) */
    extern int lbl_8055A2A0;               /* "%d" */
    extern unsigned char lbl_8055A2A4;     /* "" */
    extern unsigned char lbl_8055A2A8;     /* "-" */
    extern unsigned int cacheGeneration;      /* message table stamp */
    extern unsigned char lbl_8055E3AC;     /* the time-bonus caption has been cached */
    extern float sCurrentGameTime;             /* current game time */
    extern float lbl_80561A40;             /* 1.0f: how long the count-up takes */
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
                progress = lbl_80561A40;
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
                fn_801312EC((CachedMessage *) &lbl_804303B8, &lbl_80330F54);
                lbl_8055E3AC = 1;
            }
            fn_80130980(round->timeText, 0x14, 2, (float) left);
            stamp = ((CachedMessage *) &lbl_804303B8)->tag;
            if (stamp != cacheGeneration) {
                fn_80131318((CachedMessage *) &lbl_804303B8);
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
        if (fn_801609C4(totalScore) != -1) {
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
            fn_802ADFF4(round->animPlayer, round->animIndex);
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
                fn_802AE02C(round->animPlayer, round->animIndex);
                round->state = 2;
            }
            break;
        case 2:
            if (round->flag9 != 0) {
                fn_802AE0B8(round->animPlayer, round->animIndex);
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
                fn_802AE02C(round->animPlayer, round->animIndex);
                round->state = 4;
            }
            break;
        }
        fn_802AE168(round->animPlayer);
    }
}

#pragma push
#pragma scheduling invalid_target
/* Allocate and initialize the crush-mode "crushmaster" controller: its vtable,
 * buffer and round-result strings, overlay textures and prerace sound. */
void *createCrushMaster(void) {
    extern void *operatorNew(unsigned int, void *);
    extern void fn_8001DAE0(void *, float);
    extern int fn_80139D4C(void *);
    extern int fn_80207848(void *, int);
    extern int RegisterTextureByName(void *, int);
    extern void Abend_Log(void *, ...);
    extern void *memset(void *, int, unsigned long);
    extern char lbl_80330F48[];
    extern char lbl_80331018[];
    extern float lbl_80561A44, lbl_80561A80, lbl_80561A90, lbl_8055E3A8;
    extern int lbl_8055E3A4;
    char *strings = lbl_80330F48;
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
        fn_8001DAE0(bytes + 0x174, initialValue);
        fn_8001DAE0(bytes + 0x17C, lbl_80561A80);
        fn_8001DAE0(bytes + 0x184, lbl_80561A90);
        fn_8001DAE0(bytes + 0x18C, lbl_80561A90);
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
            lbl_8055E3A4 = fn_80139D4C(zoneSetName);
            *(int *)&lbl_8055E3A8 = RegisterTextureByName(strings + 0x48, 0);
            *(int *)(bytes + 0x198) = RegisterTextureByName(strings + 0x58, 0);
            if (lbl_8055E3A4 != 0)
                Abend_Log(strings + 0x64, zoneSetName);
            *(int *)(bytes + 0x2B4) = fn_80207848(strings + 0x8C, 1);
            bytes[0x2B8] = (unsigned char)zero;
        }
    }
    return master;
}
#pragma scheduling on
#pragma pop
/* CodeWarrior deleting-destructor helper: free object via Mem_freeObject (fn_80128668)
   when deleteFlag > 0, then return object. */
int fn_80172E24(int object, int deleteFlag) {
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
    extern int lbl_8055E3A4;
    extern float lbl_8055E3A8;
    extern void fn_80139E18(void *noGoZones);
    extern void fn_802CAC54(int texture);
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
        if (lbl_8055E3A4 != 0) {
            fn_80139E18((void *)lbl_8055E3A4);
            lbl_8055E3A4 = 0;
        }
        fn_802CAC54(*(int *)&lbl_8055E3A8);
        fn_802CAC54(self->radarTexture);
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

extern void fn_80130980(void *, int, int, float);    /* extern */
extern int fn_80204CF0(void);                                  /* extern */
extern int fn_80207848(void *, int);                   /* extern */
extern int fn_802ADF34(void *, char *, int *);                /* extern */
extern int lbl_802FAA40[3];
extern int lbl_8055A2C8;
extern unsigned char lbl_8055A2D0;
extern unsigned char lbl_8055A2D4;
extern unsigned char lbl_8055A2D8;
extern float lbl_80561AB4;
void fn_8017353C(unsigned char *arg0, void *arg_sp0)
{
  union Word
  {
    int i;
    void *p;
  } stack[94];
  extern char lbl_80330F48[];
  char *var_r4;
  int temp_r0;
  int temp_r0_2;
  int temp_r10;
  int temp_r11;
  int temp_r12;
  int temp_r4;
  int temp_r10_2;
  int temp_r5;
  void *temp_r25_2;
  int temp_r7;
  int temp_r7_2;
  int temp_r8;
  int temp_r9;
  int var_ctr;
  int var_r24;
  volatile short var_r6;
  int var_r6_2;
  unsigned char *var_r22;
  unsigned char *var_r4_2;
  unsigned char *var_r5;
  unsigned char *var_r5_2;
  unsigned char *var_r7;
  unsigned char temp_r4_2;
  unsigned char temp_r4_3;
  int temp_r6;
  unsigned char temp_r5_2;
  unsigned char *var_r7_2;
  void *temp_r27;
  void *temp_r24;
  void *temp_r24_2;
  void *temp_r23;
  void *temp_r26;
  void *temp_r25;
  void *temp_r26_2;
  void *temp_r28;
  void *temp_r29;
  var_ctr = 0x18;
  var_r4 = (char *) (&stack[45].i);
  do
  {
    *((int *) (var_r4 - (-4))) = 0;
    var_r4 += 8;
    *((int *) var_r4) = 0;
  }
  while ((--var_ctr) != 0);
  temp_r0 = (int) (arg0 + 0xF8);
  stack[44].i = temp_r0;
  stack[48].i = temp_r0;
  temp_r26 = lbl_80330F48 + 0x338;
  temp_r28 = lbl_80330F48 + 0x320;
  stack[30].i = 1;
  temp_r11 = (int) (arg0 + 0xFC);
  ;
  stack[42].i = 3;
  temp_r7 = (int) (arg0 + 0x104);
  temp_r25 = lbl_80330F48 + 0x344;
  stack[43].p = temp_r28;
  temp_r6 = (int) (arg0 + 0x30);
  temp_r5 = (int) (arg0 + 0x44);
  stack[46].i = 3;
  temp_r24 = lbl_80330F48 + 0x350;
  temp_r4 = (int) (arg0 + 0x58);
  stack[47].p = temp_r28;
  temp_r0_2 = (int) (arg0 + 0x6C);
  stack[39].i = 3;
  temp_r8 = (int) (arg0 + (0x80 & 0xFFFF));
  temp_r29 = lbl_80330F48 + 0x32C;
  stack[40].p = temp_r29;
  stack[41].i = temp_r11;
  stack[49].i = 3;
  stack[50].p = temp_r29;
  stack[51].i = temp_r11;
  stack[36].i = 3;
  stack[37].p = &lbl_8055A2C8;
  stack[38].i = (int) (arg0 + 0x100);
  stack[52].i = 3;
  stack[53].p = &lbl_8055A2C8;
  stack[54].i = (int) (arg0 + 0x100);
  stack[33].i = 3;
  stack[34].p = temp_r26;
  stack[35].i = temp_r7;
  stack[55].i = 3;
  stack[56].p = temp_r26;
  stack[57].i = temp_r7;
  stack[31].p = temp_r25;
  stack[32].i = temp_r6;
  stack[58].i = 1;
  stack[59].p = temp_r25;
  stack[60].i = temp_r6;
  stack[27].i = 1;
  stack[28].p = temp_r29;
  stack[29].i = temp_r5;
  stack[61].i = 1;
  stack[62].p = temp_r29;
  stack[63].i = temp_r5;
  stack[24].i = 1;
  stack[25].p = temp_r24;
  stack[26].i = temp_r4;
  stack[64].i = 1;
  stack[65].p = temp_r24;
  stack[66].i = temp_r4;
  stack[21].i = 1;
  stack[22].p = temp_r26;
  stack[23].i = temp_r0_2;
  stack[67].i = 1;
  stack[68].p = temp_r26;
  stack[69].i = temp_r0_2;
  stack[18].i = 1;
  stack[19].p = &lbl_8055A2C8;
  stack[20].i = temp_r8;
  stack[70].i = 1;
  var_r4_2 = arg0 + 0x8A;
  temp_r24_2 = lbl_80330F48 + 0x368;
  temp_r12 = (int) (arg0 + 0x9E);
  temp_r25_2 = lbl_80330F48 + 0x384;
  stack[71].p = &lbl_8055A2C8;
  temp_r11 = (int) (arg0 + 0xB2);
  temp_r23 = lbl_80330F48 + 0x39C;
  stack[72].i = temp_r8;
  temp_r10_2 = (int) (arg0 + 0xC6);
  temp_r26_2 = lbl_80330F48 + 0x3B4;
  stack[15].i = 1;
  temp_r9 = (int) (arg0 + 0xDA);
  temp_r27 = lbl_80330F48 + 0x3C8;
  stack[16].p = temp_r24_2;
  temp_r7_2 = (int) (arg0 + 0xF0);
  stack[74].p = temp_r24_2;
  var_r22 = &lbl_8055A2D0;
  stack[17].p = var_r4_2;
  var_r24 = 0x14;
  stack[73].i = 1;
  stack[75].p = var_r4_2;
  stack[12].i = 1;
  stack[13].p = temp_r28;
  stack[14].i = temp_r12;
  stack[76].i = 1;
  stack[77].p = temp_r28;
  stack[78].i = temp_r12;
  stack[9].i = 1;
  stack[10].p = temp_r25_2;
  stack[11].i = temp_r11;
  stack[79].i = 1;
  stack[80].p = temp_r25_2;
  stack[81].i = temp_r11;
  stack[6].i = 1;
  stack[7].p = temp_r23;
  stack[8].i = temp_r10_2;
  stack[82].i = 1 & 0xFFFFFFFFu;
  stack[83].p = temp_r23;
  stack[84].i = temp_r10_2;
  stack[3].i = 1;
  stack[4].p = temp_r26_2;
  stack[5].i = temp_r9;
  stack[85].i = 1;
  stack[86].p = temp_r26_2;
  stack[87].i = temp_r9;
  stack[0].i = 2;
  stack[1].p = temp_r27;
  stack[2].i = temp_r7_2;
  stack[88].i = 2;
  stack[89].p = temp_r27;
  stack[90].i = temp_r7_2;
  stack[91].i = *((int *) (((char *) (&lbl_802FAA40)) + 0));
  stack[92].i = *((int *) (((char *) (&lbl_802FAA40)) + 4));
  stack[93].i = *((int *) (((char *) (&lbl_802FAA40)) + 8));
  loop_5:
  temp_r5_2 = *var_r22;

  var_r22 += 1;
  *var_r4_2 = temp_r5_2;
  var_r4_2 += 1;
  if (((signed char) temp_r5_2) != 0)
  {
    var_r24 -= 1;
    if (var_r24 <= 0)
    {
      *((signed char *) (((char *) var_r4_2) + (-1))) = 0;
    }
    else
    {
      goto loop_5;
    }
  }
  var_r7 = arg0 + 0x44;
  var_r5 = &lbl_8055A2D4;
  var_r6 = 0x14;
  loop_9:
  temp_r4_2 = *var_r5;

  var_r5 += 1;
  *var_r7 = temp_r4_2;
  var_r7 += 1;
  if (((signed char) temp_r4_2) != 0)
  {
    var_r6 -= 1;
    if (var_r6 <= 0)
    {
      *((signed char *) (((char *) var_r7) + (-1))) = 0;
    }
    else
    {
      goto loop_9;
    }
  }
  if (!(lbl_80330F48 || temp_r5))
  {
    var_r7_2 = arg0 + 0x6C;
    var_r5_2 = &lbl_8055A2D8;
    var_r6_2 = 0x14;
  }
  else
  {
    var_r7_2 = arg0 + 0x6C;
    var_r5_2 = &lbl_8055A2D8;
    var_r6_2 = 0x14;
  }
  loop_13:
  temp_r4_3 = *var_r5_2;

  var_r5_2 += 1;
  *var_r7_2 = temp_r4_3;
  var_r7_2 += 1;
  if (((signed char) temp_r4_3) != 0)
  {
    var_r6_2 -= 1;
    if (var_r6_2 <= 0)
    {
      *((signed char *) (((char *) var_r7_2) + (-1))) = 0;
    }
    else
    {
      if (1)
      {
      }
      goto loop_13;
    }
  }
  fn_80130980(arg0 + 0x9E, 0x14, 2, lbl_80561AB4);
  *((int *) (((char *) arg0) + 0xF0)) = (int) (fn_80204CF0() + 1);
  *((int *) (((char *) arg0) + 0xF4)) = fn_802ADF34((void *) (*((int *) (((char *) arg0) + 0xC))), lbl_80330F48 + 0x3DC, &stack[46].i);
  *((int *) (((char *) arg0) + 0x14)) = fn_80207848(lbl_80330F48 + 0x3F0, 1);
  *((int *) (((char *) arg0) + 0x18)) = fn_80207848(lbl_80330F48 + 0x404, 1);
  *((int *) (((char *) arg0) + 0x1C)) = fn_80207848(lbl_80330F48 + 0x420, 1);
  *((int *) (((char *) arg0) + 0x24)) = fn_80207848(lbl_80330F48 + 0x434, 1);
  *((int *) (((char *) arg0) + 0x28)) = fn_80207848(lbl_80330F48 + 0x448, 1);
  *((int *) (((char *) arg0) + 0x2C)) = fn_80207848(lbl_80330F48 + 0x454, 1);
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
int fn_80173A84(void *arg0) {
    int entryCount = *(int *)((char *)arg0 + 0x170);
    int found = 0;
    int i;
    for (i = 0; i < entryCount; i++) {
        if (*(unsigned char *)((char *)arg0 + 0x91) == 0 &&
            *(unsigned char *)((char *)arg0 + 0x90) != 0)
            found++;
        arg0 = (char *)arg0 + 0x1C;
    }
    return found != 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void fn_80173ACC(void *arg0) {
    /* candidate: rebuilt via getRegisteredObject/updateCrushRoundResults */
    extern float lbl_8043038C[];
    extern char lbl_80330F48[];
    extern unsigned char lbl_8055A2A4;
    extern float lbl_80561A44, lbl_80561AB8, lbl_80561ABC, sCurrentGameTime;
    extern float lbl_80558DC4[];
    struct Dummy { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual int f7(); };
    int i, n;
    char *e;
    char *base = lbl_80330F48;
    const float one = sCurrentGameTime;
    float big, zero;
    float x;
    char *p = (char *)arg0;
    if (*(unsigned char *)(p + 0x2B8) == 0 && fn_801B306C() < lbl_80561AB8) {
        *(unsigned char *)(p + 0x2B8) = 1;
        if (*(int *)(p + 0x2B4) != 0 && isChallengeTaskActive() == 0 && fn_80179650() == 1 && fn_80009C84() == 0) {
            char *q = *(char **)(p + 0x2B4);
            *(unsigned char *)(q + 0x49) = 1;
            *(unsigned char *)(q + 0x4B) = 0;
            *(unsigned char *)(q + 0x4A) = 0;
        }
    }
    if (fn_801B306C() >= lbl_80561A44) {
        *(float *)(p + 0x19C) = one + *(float *)(p + 0x1A4);
    }
    zero = lbl_80561A44;
    big = lbl_80561ABC;
    e = p;
    for (i = 0; i < *(int *)(p + 0x170); i++, e += 0x1C) {
        if (*(unsigned char *)(e + 0x91) != 0 && *(unsigned char *)((char *)lbl_8043038C + 0x11) != 0) {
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
            x = fn_8001DAE8(p + 0x174) - *(float *)(p + 0x178);
            int ok = 0;
            if (x >= lbl_80561A44 && x < *(float *)(p + 0x174)) ok = 1;
            if (ok == 0) {
                if (*(unsigned char *)(p + 0x194) != 0) {
                    e = p + 0x90;
                    for (i = 0; i < *(int *)(p + 0x170); i++, e += 0x1C) {
                        if (*(unsigned char *)e != 0) {
                            *(unsigned char *)e = 0;
                            *(float *)(e + 0x18) = one;
                        }
                        if (*(unsigned char *)(e + 1) != 0) {
                            fn_801CB5DC(i, *(int *)(e + 4) + *(int *)((char *)lbl_8043038C + 0x14) * (*(int *)(e + 0xC) + *(int *)(e + 8)),
                                        fn_801609C4(*(int *)(e + 4) + *(int *)((char *)lbl_8043038C + 0x14) * (*(int *)(e + 0xC) + *(int *)(e + 8))));
                            fn_801CB648(i, 1, (float)*(int *)(e + 4));
                        }
                    }
                    *(float *)(p + 0x1A0) = one;
                } else {
                    *(float *)(p + 0x178) = fn_8001DAE8(p + 0x174);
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
        if (lbl_80561A44 > x) x = lbl_80561A44;
        if ((float)__fabs(x) <= lbl_80558DC4[0]) {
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
                for (i = 0; i < *(int *)(p + 0x170); i++, e += 0x1C) {
                    if (*(unsigned char *)e != 0) {
                        *(unsigned char *)e = 0;
                        *(float *)(e + 0x18) = one;
                    }
                    if (*(unsigned char *)(e + 1) != 0) {
                        fn_801CB5DC(i, *(int *)(e + 4) + *(int *)((char *)lbl_8043038C + 0x14) * (*(int *)(e + 0xC) + *(int *)(e + 8)),
                                    fn_801609C4(*(int *)(e + 4) + *(int *)((char *)lbl_8043038C + 0x14) * (*(int *)(e + 0xC) + *(int *)(e + 8))));
                        fn_801CB648(i, 1, (float)*(int *)(e + 4));
                    }
                }
                *(float *)(p + 0x1A0) = one;
            }
        }
    } else {
        x = fn_8001DAE8(p + 0x17C) - *(float *)(p + 0x180);
        int ok = 0;
        if (x >= lbl_80561A44 && x < *(float *)(p + 0x17C)) ok = 1;
        if (ok == 0) {
            char *r = p + fn_80179630(0) * 0x1C;
            int a = *(int *)(r + 0x94);
            int b = *(int *)((char *)lbl_8043038C + 0x14) * (*(int *)(r + 0x98) + *(int *)(r + 0x9C));
            updateCrushRoundResults((CrushRoundState *)(p + 0x1AC), a + b, b, a, *(int *)((char *)lbl_8043038C + 0x14));
        }
    }
}
#pragma pop
extern float lbl_80561A50, lbl_80561AC0;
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
 * difference (state->field_19C - sCurrentGameTime) exceeds lbl_80558DC4[0]. */
int fn_80174298(void *state, int index) {
    extern float lbl_80558DC4[];
    extern float sCurrentGameTime;
    extern float lbl_80561A44;
    int result = *((unsigned char *)state + index * 0x1C + 0x90);
    if (result != 0) {
        float one = sCurrentGameTime;
        float value = *(float *)((char *)state + 0x19C) - one;
        float limit = lbl_80561A44;
        limit = limit > value ? limit : value;
        result = !((float)__fabs(limit) <= lbl_80558DC4[0]);
    }
    return result;
}

int fn_801742FC(void *state) {
    extern float lbl_80561A44; /* 0.0f */
    /* Reports whether the object's float field at +0x1A0 is positive. */
    return *(float *)((char *)state + 0x1A0) > lbl_80561A44;
}

int fn_80174314(void) {
    /* Return the fixed constant 8. */
    return 8;
}

void fn_8017431C(int arg0, int arg1)
{
  extern int fn_802B04D4(float *);
  extern float fn_801DCF48(void *, float, float);
  extern void fn_8018AF04();
  extern void fn_801E9DC4(short *);
  extern void fn_801B7C8C(void *, void *, float *);
  extern void PSVECNormalize(float *, float *);
  extern float lbl_80561A44;
  extern float lbl_80561A74;
  extern float lbl_80561AB0;
  extern float lbl_80561AC4;
  extern float lbl_80561ACC;
  extern float lbl_80561AD0;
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
    obj = (char *) fn_8017960C(arg1);
    fn_8018AF04();
    cam.mark = -1;
    fn_801E9DC4(&cam.mark);
    cam.zero = 0;
    p = (float *) (obj + 0x60);
    cam.m = *((Fn8017431CM9 *) (obj + 0x3C));
    cam.pos = *((Fn8017431CV3 *) (obj + 0x60));
    cam.v.a[0] = lbl_80561A44;
    cam.v.a[1] = lbl_80561A44;
    cam.v.a[2] = lbl_80561A44;
    sp38[0] = p[0];
    sp38[1] = p[2];
    if ((fn_802B04D4(p) != 0) || (fn_80171E3C(sp38) == 0))
    {
      sp8[0] = p[0];
      sp8[1] = p[2];
      ret = fn_80171FF0(sp8, 99, lbl_80561AC4, lbl_80561AC8);
      *((double *) (&pv)) = *((double *) (&ret));
      tgt[1] = lbl_80561A44;
      tgt[0] = pv.a;
      tgt[2] = pv.b;
      tgt[1] = fn_801DCF48(0, tgt[0], tgt[2]);
      inside = 0;
      if ((fn_802B04D4(p) != 0) && (fn_80171DE4(sp38) == 0))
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
        cam.m.a[0] = cam.m.a[8];
        cam.m.a[1] = 0.0f;
        cam.m.a[2] = -cam.m.a[6];
        cam.v.a[0] = dir[0];
        cam.v.a[1] = dir[1];
        cam.v.a[2] = dir[2];
      }
      else
      {
        float d;
        dz = tgt[2] - sp38[1];
        dx = tgt[0] - sp38[0];
        sp30[1] = tgt[2]; sp30[0] = tgt[0];
        sp28[1] = dz; sp28[0] = dx;
        d = (float) fn_8002F234((dx * dx) + (dz * dz));
        if (lbl_80561AD0 > d)
        {
          dist = lbl_80561AD0;
        }
        else
        {
          dist = d;
        }
        dist = lbl_80561A40 / dist;
        sp28[0] = sp28[0] * dist;
        sp28[1] = sp28[1] * dist;
        fn_801B7C8C(&cam, sp30, sp28);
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
      d = (float) fn_8002F234((sp20[0] * sp20[0]) + (sp20[1] * sp20[1]));
      if (lbl_80561AD0 > d)
      {
        dist = lbl_80561AD0;
      }
      else
      {
        dist = d;
      }
      dist = lbl_80561A40 / dist;
      sp20[0] = sp20[0] * dist;
      sp20[1] = sp20[1] * dist;
      fn_801B7C8C(&cam, sp38, sp20);
    }
    (*((void (**)(void *, void *)) ((*((char **) obj)) + 0x54)))(obj, &cam);
  }
}

#pragma cplusplus on
#pragma use_lmw_stmw off
#pragma scheduling on
/* Copies this object's entry count and mode flag to the output, writes a per-entry
 * status/index/offset record for each entry using fn_80171EC0 and lbl_8043038C[5]. */
extern "C" void fn_801746D0(int *arg0, int *arg1, int arg2) {
    extern float lbl_8043038C[];
    register int *src;
    register int *table;
    register int *row;
    register int i;
    register int *dst;
    int is_zero;
    src = arg0;
    dst = arg1;
    dst[0] = src[0x170 / 4];
    dst[1] = 1;
    *(unsigned char *)((unsigned char *)dst + 0xD) = (unsigned char)((T746D0 *)src)->v9();
    row = (int *)((unsigned char *)dst + 0x10);
    *(unsigned char *)((unsigned char *)dst + 0xC) = 0;
    table = (int *)lbl_8043038C;
    i = 0;
    while (i < dst[0]) {
        is_zero = !((int (*)(int))fn_80171EC0)(i);
        *(unsigned char *)((unsigned char *)row + 0x10) = (unsigned char)is_zero;
        row[1] = i;
        i += 1;
        row[2] = src[0x94 / 4] + ((src[0x9C / 4] + src[0x98 / 4]) * table[5]);
        row = (int *)((unsigned char *)row + 0x14);
        src += 0x1C / 4;
    }
}
#pragma cplusplus reset
/* When the race timer is below zero (lbl_80561A44) and not paused, draws the
   target marker (fn_8017248C) above every active opponent car (all slots except
   the local player's car from GetPlayerCarIndex(-1) that pass virtual check f6). */
void fn_80174794(void **crushMaster) {
    extern float fn_801B306C(void);
    extern int isTipsOverlayShown(void);
    extern int fn_801EA994(void);
    extern int GetPlayerCarIndex(int);
    extern void fn_8017248C(int);
    extern float lbl_80561A44;
    int carCount;
    int carIdx;
    if (fn_801B306C() < lbl_80561A44 && isTipsOverlayShown() == 0) {
        carCount = fn_801EA994();
        for (carIdx = 0; carIdx < carCount; carIdx++) {
            if (carIdx != GetPlayerCarIndex(-1) &&
                ((struct Dummy_80174794 *)crushMaster)->f6(carIdx) != 0) {
                fn_8017248C(carIdx);
            }
        }
    }
}
/* One camera key: a point on the ground plane (x, z) the camera can be parked at. */
typedef struct { float x, z; } Fn8017483CKey;
/* The list of camera keys a route/cutscene walks through. */
typedef struct { void *f0; Fn8017483CKey *keys; int keyCount; } Fn8017483CKeyList;
/* A camera frame (basis, position and view vector, as fn_8017431C builds one) with the
   ground-query handle fn_801B7C8C samples the terrain through right behind it. */
typedef struct {
    Fn8017431CM9 m;      /* 0x00 camera basis: rows are right, up and view direction */
    Fn8017431CV3 pos;    /* 0x24 camera position */
    Fn8017431CV3 v;      /* 0x30 view vector */
    int zero;            /* 0x3C cleared by fn_801B7C8C */
    short tileIndex;     /* 0x40 ground tile the camera is over; -1 = not looked up */
    short pad42;
    int mode;            /* 0x44 camera mode; 2 = fixed key looking at the world origin */
    int f48;             /* 0x48 ground-query result */
    int f4C;             /* 0x4C ground-query result */
} Fn8017483CFrame;

/* Aim the camera at key `index` of a camera-key list: place it on that key's ground point
   and point it back at the world origin (the key negated and normalized), then set the
   frame up as a fixed key camera.  Returns 0 if the list holds no such key. */
int fn_8017483C(Fn8017483CKeyList *keyList, Fn8017483CFrame *frame, int index) {
    extern double fn_8002F234(float);
    extern void fn_801B7C8C(void *, void *, float *);
    /* lbl_80561A50 = -1.0f, lbl_80561AD0 = 0.01f (shortest vector), lbl_80561A40 = 1.0f */
    extern float lbl_80561A40, lbl_80561A50, lbl_80561AD0;
    float dirXZ[2], length, minimum, scale;
    Fn8017483CKey *key;
    if (index < keyList->keyCount) {
        key = &keyList->keys[index];
        dirXZ[0] = key->x * lbl_80561A50;
        dirXZ[1] = key->z * lbl_80561A50;
        length = (float)fn_8002F234(dirXZ[0] * dirXZ[0] + dirXZ[1] * dirXZ[1]);
        minimum = lbl_80561AD0;
        minimum = (minimum > length) ? minimum : length;
        scale = lbl_80561A40 / minimum;
        dirXZ[0] = dirXZ[0] * scale;
        dirXZ[1] = dirXZ[1] * scale;
        fn_801B7C8C(frame, key, dirXZ);
        frame->mode = 2;
        frame->f48 = 0;
        frame->f4C = 0;
        return 1;
    }
    return 0;
}

/* Small-data strings read by the timer/message update fn_80174918: the section
   attribute makes MWCC address them through r13 (symbol@sda21) like the
   original does, instead of a lis/addi pair. */
__declspec(section ".sdata") extern char lbl_8055A2DC[];
__declspec(section ".sdata") extern char lbl_8055A2E4[];

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fn_80174918(void *arg0, int arg1) {
    extern int GetPlayerCarIndex(int);
    extern int fn_80171D38(int);
    extern void fn_80139318(void *, int, int, float);
    extern void fn_80147940(void *, void *, void *, int);
    extern void formatTenthsTime(void *, int, float);
    extern void fn_801475D0(void *, void *, void *, void *, ...);
    extern void hudDrawWidgetPair(void *, const char *, const char *, int);
    extern void boundedSprintf(void *, int, void *, float);
    extern void fn_80147230(void *, const char *, ...);
    extern float fn_8001DAE8(void *);
    extern float fn_8001DAF0(void *);
    extern void notifyScoreOverlayUpdate(int, int);
    extern float getGameTimeSeconds(void);
    extern char lbl_80330F48[];
    extern float lbl_8043038C[];
    extern int lbl_8055A2A0;
    extern const char lbl_8055A2EC[];
    extern float lbl_80561AD8, lbl_80561AC8, lbl_80561A74, lbl_80561A54, lbl_80561A44, lbl_80561A40, lbl_80561A50, lbl_80561A3C, lbl_80561ADC;
    char *const base = lbl_80330F48;
    int idx = GetPlayerCarIndex(arg1);
    int flag = 1;
    int k;
    int i;
    int count;
    void *obj;
    void *v1;
    void *v2;
    void *v3;
    unsigned char *p;
    float x;
    float y;
    float val;
    int ok;
    float sp8, spC;
    int sp10;
    float sp14, sp18;
    int sp1c;
    float sp20, sp24;
    int sp28;
    int sp30;
    float sp34, sp38;
    int sp3c;
    float sp40;
    int sp44, sp48, sp4c;
    char tmpBuf[0x20];
    if (*(unsigned char *)((unsigned char *)lbl_8043038C + 0x10) == 0 && fn_80171D38(arg1) == 0)
        flag = 0;
    if (*(void **)((unsigned char *)arg0 + 0x1A8) != 0) {
        if (flag != 0) {
            if (((int (*)(void *, int))(*(void ***)arg0)[8])(arg0, idx) != 0)
                fn_80139318(*(void **)((unsigned char *)arg0 + 0x1A8), *(int *)((unsigned char *)arg0 + 0x198), idx, lbl_80561AD8);
        }
        p = (unsigned char *)arg0 + idx * 0x1C + 0x90;
        count = *(int *)((unsigned char *)arg0 + 0x170) - 1;
        obj = *(void **)((unsigned char *)arg0 + 0x1A8);
        v1 = ((void *(*)(void *, void *, void *))(*(void ***)obj)[5])(obj, base + 0x4C4, (unsigned char *)arg0 + idx * 0x1C);
        obj = *(void **)((unsigned char *)arg0 + 0x1A8);
        v2 = ((void *(*)(void *, void *))(*(void ***)obj)[5])(obj, base + 0x4D4);
        if (v2 == 0)
            v2 = v1;
        obj = *(void **)((unsigned char *)arg0 + 0x1A8);
        v3 = ((void *(*)(void *, void *))(*(void ***)obj)[3])(obj, base + 0x4E4);
        {
            float c28 = lbl_80561AC8, c29 = lbl_80561A74, c30 = lbl_80561A54;
            for (k = 0; k < count; k++) {
                int e8 = *(int *)(p + 8);
                int xx = e8 ^ k;
                int neg = (int)((unsigned int)((xx >> 1) - (xx & e8)) >> 31);
                int m;
                sp10 = *(int *)v1;
                sp14 = *(float *)((unsigned char *)v1 + 4);
                sp18 = *(float *)((unsigned char *)v1 + 8);
                sp1c = *(int *)((unsigned char *)v1 + 12);
                sp20 = *(float *)((unsigned char *)v1 + 16);
                sp24 = *(float *)((unsigned char *)v1 + 20);
                sp28 = *(int *)((unsigned char *)v1 + 24);
                sp18 += (float)k * *(float *)((unsigned char *)v2 + 20);
                if (neg == 0)
                    sp28 = 0x66FFFFFF;
                fn_80147940(*(void **)((unsigned char *)arg0 + 0x1A8), &sp10, base + 0x4F4, 0);
                if (p[k + 0x10] != 0) {
                    float t = sp14 + c28;
                    float u = sp18 + c29;
                    sp8 = sp14;
                    spC = sp18;
                    sp14 = t;
                    sp18 = u;
                    fn_80147940(*(void **)((unsigned char *)arg0 + 0x1A8), &sp10, base + 0x4F4, 0);
                    sp14 = sp8;
                    sp18 = spC;
                }
                if (neg != 0)
                    m = *(int *)((unsigned char *)lbl_8043038C + 0x14) * (p[k + 0x10] + 1);
                else
                    m = 0;
                if (m != 0) {
                    float b1;
                    float b2;
                    sp30 = *(int *)v3;
                    sp34 = *(float *)((unsigned char *)v3 + 4);
                    sp38 = *(float *)((unsigned char *)v3 + 8);
                    sp3c = *(int *)((unsigned char *)v3 + 12);
                    sp40 = *(float *)((unsigned char *)v3 + 16);
                    sp44 = *(int *)((unsigned char *)v3 + 20);
                    sp48 = *(int *)((unsigned char *)v3 + 24);
                    sp4c = *(int *)((unsigned char *)v3 + 28);
                    b1 = sp14 + sp20 * c30;
                    b2 = sp18 + sp24 * c30;
                    sp34 = b1;
                    sp38 = b2;
                    ((void (*)(void *, const char *, float, float, float, ...))fn_80147230)(&sp30, (const char *)&lbl_8055A2A0, b1, sp18, sp14);
                }
            }
        }
        if (*(unsigned char *)((unsigned char *)lbl_8043038C + 0x18) != 0) {
            x = *(float *)((unsigned char *)arg0 + 0x19C) - getGameTimeSeconds();
            x = lbl_80561A44 > x ? lbl_80561A44 : x;
            boundedSprintf(tmpBuf, 0x20, lbl_8055A2DC, x);
        } else {
            x = *(float *)((unsigned char *)arg0 + 0x19C) - getGameTimeSeconds();
            x = lbl_80561A44 > x ? lbl_80561A44 : x;
            formatTenthsTime(tmpBuf, 0x20, x);
        }
        count = *(int *)((unsigned char *)arg0 + 0x170);
        i = 0;
        {
            unsigned char *cur = (unsigned char *)arg0;
            int ctr;
            for (ctr = count; ctr > 0; ctr--) {
                if (*(unsigned char *)(cur + 0x91) == 0 && *(unsigned char *)(cur + 0x90) != 0)
                    i++;
                cur += 0x1C;
            }
        }
        if (i > 0) {
            fn_801475D0(*(void **)((unsigned char *)arg0 + 0x1A8), lbl_8055A2E4, (void *)lbl_8055A2EC, tmpBuf);
            hudDrawWidgetPair(*(void **)((unsigned char *)arg0 + 0x1A8), base + 0x500, base + 0x510, 0);
        }
        {
            x = fn_8001DAE8((unsigned char *)arg0 + 0x184) - *(float *)((unsigned char *)arg0 + 0x188);
            ok = 0;
            if (x >= lbl_80561A44 && x < *(float *)((unsigned char *)arg0 + 0x184))
                ok = 1;
            if (ok != 0) {
                y = fn_8001DAF0((unsigned char *)arg0 + 0x184);
                if (y < lbl_80561A50)
                    val = y;
                else if (y > lbl_80561A40)
                    val = y;
                else if (y > lbl_80561A44)
                    val = y * (lbl_80561ADC * y * y) + (lbl_80561A3C * y * y);
                else
                    val = y * (lbl_80561ADC * y * y) - (lbl_80561A3C * y * y);
                buildMessageEntry(*(void ***)((unsigned char *)arg0 + 0x1A8), (int)(base + 0x528), (int)(base + 0x538), 0, (double)val);
            }
        }
        {
            x = fn_8001DAE8((unsigned char *)arg0 + 0x17C) - *(float *)((unsigned char *)arg0 + 0x180);
            ok = 0;
            if (x >= lbl_80561A44 && x < *(float *)((unsigned char *)arg0 + 0x17C))
                ok = 1;
            if (ok != 0) {
                y = fn_8001DAF0((unsigned char *)arg0 + 0x17C);
                if (y < lbl_80561A50)
                    val = y;
                else if (y > lbl_80561A40)
                    val = y;
                else if (y > lbl_80561A44)
                    val = y * (lbl_80561ADC * y * y) + (lbl_80561A3C * y * y);
                else
                    val = y * (lbl_80561ADC * y * y) - (lbl_80561A3C * y * y);
                buildMessageEntry(*(void ***)((unsigned char *)arg0 + 0x1A8), (int)(base + 0x548), (int)(base + 0x554), 0, (double)val);
            }
        }
        {
            x = fn_8001DAE8((unsigned char *)arg0 + 0x18C) - *(float *)((unsigned char *)arg0 + 0x190);
            ok = 0;
            if (x >= lbl_80561A44 && x < *(float *)((unsigned char *)arg0 + 0x18C))
                ok = 1;
            if (ok != 0) {
                y = fn_8001DAF0((unsigned char *)arg0 + 0x18C);
                if (y < lbl_80561A50)
                    val = y;
                else if (y > lbl_80561A40)
                    val = y;
                else if (y > lbl_80561A44)
                    val = y * (lbl_80561ADC * y * y) + (lbl_80561A3C * y * y);
                else
                    val = y * (lbl_80561ADC * y * y) - (lbl_80561A3C * y * y);
                buildMessageEntry(*(void ***)((unsigned char *)arg0 + 0x1A8), (int)(base + 0x560), (int)(base + 0x574), 0, (double)val);
            }
        }
        {
            x = fn_8001DAE8((unsigned char *)arg0 + 0x174) - *(float *)((unsigned char *)arg0 + 0x178);
            ok = 0;
            if (x >= lbl_80561A44 && x < *(float *)((unsigned char *)arg0 + 0x174))
                ok = 1;
            if (ok != 0) {
                y = fn_8001DAF0((unsigned char *)arg0 + 0x174);
                if (y < lbl_80561A50)
                    val = y;
                else if (y > lbl_80561A40)
                    val = y;
                else if (y > lbl_80561A44)
                    val = y * (lbl_80561ADC * y * y) + (lbl_80561A3C * y * y);
                else
                    val = y * (lbl_80561ADC * y * y) - (lbl_80561A3C * y * y);
                buildMessageEntry(*(void ***)((unsigned char *)arg0 + 0x1A8), (int)(base + 0x588), (int)(base + 0x5A0), 0, (double)val);
            }
        }
    }
    GetPlayerCarIndex(arg1);
    notifyScoreOverlayUpdate(idx, *(int *)((unsigned char *)lbl_8043038C + 0x14) * (*(int *)((unsigned char *)arg0 + idx * 0x1C + 0x9C) + *(int *)((unsigned char *)arg0 + idx * 0x1C + 0x98)));
}
#pragma pop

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
    extern void *fn_80147CEC(void *, void *, void *, double);
    extern void fn_80147230(void *, const char *, ...);
    extern void fn_801476C4(void *);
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
        fn_80147CEC(result, value, params, number);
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
        fn_80147230(result, lbl_8055A2EC, text);
    } else {
        fn_801476C4(result);
    }
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma processor reset
#pragma cplusplus reset
typedef void (*Fn_80175228)(void *);
#pragma cplusplus on
extern "C" void fn_80175228(void *obj) {
    /* C-linkage adapter: dispatch virtual slot v4C() at vtable offset 0x4C on a TObj4C object. */
    ((TObj4C *)obj)->v4C();
}

#pragma cplusplus reset
extern float lbl_80561A44, lbl_80561A50, lbl_80561A54, lbl_80561AB8, lbl_80561ADC, lbl_80561AE0, lbl_80561AE4, lbl_80561AE8;
extern char lbl_80330F48[];
__declspec(section ".sdata") extern char lbl_8055A2E4[];
extern void *getGameStateSub(void);
extern int isChallengeTaskActive(void), getStatTableValue(void), GetPlayerCarIndex(int);
extern float getGameTimeSeconds(void);
extern void drawCountdownTimer(void), getStatHandlerRank(void), notifyScoreOverlayUpdate(int, int);
extern void *getLocalizedText(const char *);
extern void formatTenthsTime(void *, int, float);
extern float parseScaledTextNumber(void *, void *);
extern void hudDrawWidgetPair(void *, const char *, const char *, int);
extern void hudPrintFormatted(void *, void *, void *, ...);
extern float lbl_80561A40;
static inline float HudEase(float t) {
    if (t < lbl_80561A50) return lbl_80561A50;
    if (t > lbl_80561A40) return lbl_80561A40;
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
 const char *labels = lbl_80330F48;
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
     fade=(time-startFade1)/(endFade1-startFade1); ease=lbl_80561A40;
     ease = ease < fade ? ease : fade;
     ease = ease > lbl_80561A44 ? ease : lbl_80561A44;
     ease=lbl_80561A44+ease*lbl_80561A40;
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
       frame.rect1.b-=lbl_80561A54*parseScaledTextNumber(&frame.rect1,frame.text1);
       hudPrintFormatted(&frame.rect1,detail,frame.text1,HudEase(ease));
     }
   }
   if (time < window2) {
     void *panel, *detail;
     hudDrawWidgetPair(*(void **)((char *)overlay+0x1a8),labels+0x500,labels+0x510,0);
     fade=(time-startFade2)/(endFade2-startFade2); ease=lbl_80561A40;
     ease = ease < fade ? ease : fade;
     ease = ease > lbl_80561A44 ? ease : lbl_80561A44;
     ease=lbl_80561A44+ease*lbl_80561A40;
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
       frame.rect2.b+=lbl_80561A54*parseScaledTextNumber(&frame.rect2,frame.text2);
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
float fn_801757A8(void) { return lbl_80561AEC; }

/* No-argument query with a fixed answer: this object always reports true (1).
   Sits beside fn_801757A8 (constant float) and fn_801757B8 (computed status query). */
int fn_801757B0(void) { return 1; }

#pragma push
#pragma cplusplus on
/* Updates state for the given index and invokes callbacks based on range/state checks; returns 1 if the status field equals 4. */
extern "C" int fn_801757B8(void *self, int index) {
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
    extern float fn_8001DAE8(void *);
    extern int fn_802AE220(int, int);
    extern void fn_8001DFCC(void);
    extern float lbl_80561A44;
    float value;
    int inRange;
    GetPlayerCarIndex(index);
    value = fn_8001DAE8((char *)self + 0x17C) - *(float *)((char *)self + 0x180);
    inRange = value >= lbl_80561A44 &&
              value < ((State *)self)->upper;
    if (inRange != 0) {
        ((Query *)self)->callback(index);
    } else {
        if (*(unsigned char *)((char *)self + 0x1B4) != 0)
            ((Query *)self)->callback(index);
        if (*(int *)((char *)self + 0x1B8) != 0)
            fn_802AE220(*(int *)((char *)self + 0x1B8), 0);
    }
    if (((Query *)self)->query() != 0)
        fn_8001DFCC();
    {
        int status = *(int *)((char *)self + 0x1AC);
        return (unsigned int)((4 - status) | (status - 4)) >> 31;
    }
}
#pragma cplusplus reset
#pragma pop
/* Return nonzero when the crushmaster's round has reached the ended state (results shown, awaiting finish). */
int fn_801758B8(CrushMaster *master) {
    return master->round.state == CRUSH_ROUND_ENDED;
}

extern void fn_802AE118(void);
extern float sCurrentGameTime, lbl_80561A40, lbl_80561A44;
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
                endTime - *(float *)((char *)master + 0x1B0) < lbl_80561A40) {
                void *child;
                int timerHandle = *(int *)((char *)master + 0x1B8);
                *((unsigned char *)master + 0x1BC) = 1;
                if (timerHandle != 0) fn_802AE118();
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
                    finalFloor = lbl_80561A40;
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
int fn_80175A38(void *table, float *outVec, float *outValue, int index, int unused, int *outTag) {
    char *p = (char *)table + index * 0x24;
    *outTag = 0x21F;
    outVec[0] = *(float *)(p + 0x18);
    outVec[1] = *(float *)(p + 0x1C);
    *outValue = *(float *)(p + 0x20);
    return 1;
}

extern void *getRegisteredObject();
extern float lbl_80561AF0;
extern float lbl_80561AF4;
extern void *getRegisteredObject(int);
#pragma scheduling on
int fn_80175A68(void *unused, float *arg0, float *arg1, int arg2, void *unused2, int *arg3)
{
  float *p;
  float first;
  float s;
  float af4;
  Fn8017431CV3 v;
  p = (float *) fn_8017960C(arg2);
  first = p[0x54 / 4];
  s = lbl_80561AF0;
  af4 = lbl_80561AF4;
  v.a[0] = (first * s) + p[0x60 / 4];
  v.a[1] = (p[0x58 / 4] * s) + p[0x64 / 4];
  v.a[2] = (0, (p[0x5C / 4] * s) + p[0x68 / 4]);
  arg0[0] = v.a[0];
  arg0[1] = v.a[2];
  *arg3 = 0x21F;
  *arg1 = af4;
  return 1;
}
extern int fn_801B3050(int);
extern float fn_801725C8(float);
#pragma paired_single off
void fn_80175B0C(char *arg0) {
    float k = lbl_80561B04;
    float a, b, f24, f25, f26;
    float d[2], v[2], w[2];
    float len, c, s, dx, dy, inv;
    double rad;
    float step = lbl_80561A38;
    float shrink = lbl_80561B08;
    float min26 = lbl_80561A80;
    float min25 = lbl_80561B0C;
    float shrink24 = lbl_80561ABC;
    float min24 = lbl_80561A78;
    int n;
    char *obj;
    char *out = arg0;
    int i = 0;
    for (; i < *(int *)(arg0 + 0x124); i++, out += 0x24) {
        if (fn_801B3050(i) & 1) {
            a = lbl_80561AF8;
            b = lbl_80561A44;
        } else {
            a = lbl_80561A44;
            b = lbl_80561AFC;
        }
        f25 = fn_801725C8(sCurrentGameTime);
        f26 = lbl_80561A38;
        f24 = lbl_80561B00;
        n = 0x13;
        do {
            obj = (char *)getRegisteredObject(i);
            v[0] = *(float *)(obj + 0x60);
            v[1] = *(float *)(obj + 0x68);
            d[0] = *(float *)(obj + 0x54);
            d[1] = *(float *)(obj + 0x5C);
            len = (float)fn_8002F234(d[0] * d[0] + d[1] * d[1]);
            if (!((float)__fabs(len) <= lbl_80558DC4[0])) {
                inv = f24 / len;
                d[0] *= inv;
                d[1] *= inv;
            }
            rad = randFloatInRange(3, k * a, k * b);
            dx = d[0];
            c = (float)cos(rad);
            s = (float)sin(rad);
            w[0] = *(float *)(obj + 0x60);
            dy = d[1];
            d[0] = dx * c - dy * s;
            d[1] = dx * s + dy * c;
            w[0] = w[0] + d[0];
            w[1] = *(float *)(obj + 0x68) + d[1];
            if (fn_80171EF8(v, w) != 0)
                break;
            f26 = shrink * f26;
            a -= step;
            b += step;
            f26 = (f26 > min26) ? f26 : min26;
            f25 = shrink * f25;
            f25 = (f25 > min25) ? f25 : min25;
            f24 = shrink24 * f24;
            f24 = (f24 > min24) ? f24 : min24;
        } while (n-- > 0);
        *(float *)(out + 0x18) = w[0];
        *(float *)(out + 0x1C) = w[1];
        *(float *)(out + 0x20) = f25;
        *(float *)(out + 0x24) = f26 + sCurrentGameTime;
        *(char *)(out + 4) = 0;
        *(int *)(out + 0x14) = -1;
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
   if(fn_80171E3C(base)) {
    a=lbl_80561AF8;
    b=lbl_80561AFC;
    f25=fn_801725C8(sCurrentGameTime);
    f26=lbl_80561A38;
    f24=lbl_80561B00;
    n=0x13;
    do {
     obj=(char *)getRegisteredObject(i);
     v[0]=*(float *)(obj+0x60);
     v[1]=*(float *)(obj+0x68);
     d[0]=*(float *)(obj+0x54);
     d[1]=*(float *)(obj+0x5C);
     len=(float)fn_8002F234(d[0]*d[0]+d[1]*d[1]);
     if(!((float)__fabs(len)<=lbl_80558DC4[0])) {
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
int fn_80176030(void) { return 0; }

int fn_80176038(void) {
    /* Constant predicate (returns 0 / false); likely a virtual getter reached through a dispatch table. */
    return 0;
}

void fn_80176040(char *self, int a, int b) {
    extern float fn_8001DAE8();
    extern void *fn_801B2EC0();
    extern void fn_8017B3A8(void *, float *, float *);
    extern void buildSceneLights(void *);
    extern float PSVECMag(float *);
    extern float lbl_80561AC0, lbl_80561A44, lbl_80561A54, lbl_80561AF0, lbl_80561AD0, lbl_80561A40, lbl_80561B10;
    Fn8017431CV3 sp20;
    float sp14[3];
    float sp8[3];
    int n;
    char *o;
    char *ent;
    char *ent2;
    char *p;
    int k;
    int cnt;
    char *q;
    float f31;
    float f;
    float g;
    float zero;
    int i;
    if ((*(Fn80176040Obj **)(self + 0x128))->vt->m20(*(void **)(self + 0x128), a) == 0) return;
    if ((*(Fn80176040Obj **)(self + 0x128))->vt->m20(*(void **)(self + 0x128), b) == 0) return;
    {
        int c = -1;
        if (fn_80171EC0(a) != 0) c = b;
        else if (fn_80171EC0(b) != 0) c = a;
        if (c == -1) return;
        if (a == c) a = b;
        n = fn_80172624((void *)a, c);
        o = *(char **)(self + 0x128);
        zero = lbl_80561AC0;
        *(float *)(o + 0x180) = zero;
        *(float *)(o + 0x190) = zero;
        if (n >= 1) {
            *(float *)(o + 0x188) = zero;
            p = (char *)fn_801B2EC0(c);
            ((Fn80176040Obj *)p)->vt->m30(p, a);
            fn_80171D94(c);
            f31 = sCurrentGameTime;
            ent = o + c * 0x1C;
            *(unsigned char *)(ent + 0x90) = 0;
            *(float *)(ent + 0xA8) = f31;
            *(float *)(o + 0x180) = fn_8001DAE8(o + 0x17C, ent);
            ent2 = o + a * 0x1C;
            k = *(int *)(ent2 + 0x98);
            *(unsigned char *)(ent2 + k + 0xA0) = n == 2;
            *(int *)(ent2 + 0x98) = k + 1;
            if (n == 2) *(int *)(ent2 + 0x9C) = *(int *)(ent2 + 0x9C) + 1;
            cnt = 0;
            q = o;
            for (i = 0; i < *(int *)(o + 0x170); i++) {
                if (*(unsigned char *)(q + 0x91) == 0 && *(unsigned char *)(q + 0x90) != 0) cnt++;
                q += 0x1C;
            }
            if (cnt == 0) {
                f = lbl_80561A44;
                g = *(float *)(o + 0x19C) - f31;
                f = (f <= g) ? g : f;
                f = lbl_80561A54 + f;
                if (f < lbl_80561A44) g = f - lbl_80561A54;
                else g = lbl_80561A54 + f;
                *(int *)((o + 0x94) + (a * 0x1C)) = (int)g;
            }
            if (n == 2) {
                *(float *)(o + 0x190) = fn_8001DAE8(o + 0x18C);
                p = (char *)fn_8017960C(a);
                sp8[0] = *(float *)(p + 0x60) + *(float *)(p + 0x54) * lbl_80561AF0;
                sp8[1] = *(float *)(p + 0x64) + *(float *)(p + 0x58) * lbl_80561AF0;
                sp8[2] = *(float *)(p + 0x68) + *(float *)(p + 0x5C) * lbl_80561AF0;
                q = (char *)fn_8017960C(c);
                sp14[0] = sp8[0] - *(float *)(q + 0x60);
                sp14[1] = sp8[1] - *(float *)(q + 0x64);
                sp14[2] = sp8[2] - *(float *)(q + 0x68);
                f = PSVECMag(sp14);
                if (lbl_80561AD0 > f) f = lbl_80561AD0;
                f = lbl_80561A40 / f;
                sp14[0] = sp14[0] * f;
                sp14[1] = sp14[1] * f;
                sp14[2] = sp14[2] * f;
                f = (lbl_80561A78 * *(float *)(q + 0xD4)) / lbl_80561B10;
                sp14[0] = sp14[0] * f;
                sp14[1] = sp14[1] * f;
                sp14[2] = sp14[2] * f;
                sp14[1] = (lbl_80561B0C * *(float *)(q + 0xD4)) / lbl_80561B10;
                sp20 = *(Fn8017431CV3 *)(q + 0x60);
                sp20.a[1] = sp20.a[1] + lbl_80561A54;
                fn_8017B3A8(q, sp14, sp20.a);
                buildSceneLights(q);
            }
        } else {
            f = fn_8001DAE8(o + 0x184) - *(float *)(o + 0x188);
            i = 0;
            if (f >= lbl_80561A44 && f < *(float *)(o + 0x184)) i = 1;
            if (i == 0) *(float *)(o + 0x188) = fn_8001DAE8(o + 0x184);
        }
    }
}
#pragma scheduling on
/* No-op placeholder. */
void fn_80176400(void) {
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
extern void *fn_8000AC38(void);
extern int createSaveObject(const char *);
extern int fn_801EA994(void);
extern char *getDifficultySettingString(const char *);
extern void *operatorNew(unsigned int, void *);
extern void *fn_802ADDD8(void *, int);
extern void *memset(void *, int, unsigned long);
extern void Abend_Log(void *, ...);
extern char lbl_80330F48[];
__declspec(section ".sdata") extern char lbl_8055A2B0[], lbl_8055A2B8[], lbl_8055A2C0[];
extern float lbl_8043038C[];
extern float lbl_80561A94, lbl_80561A98, lbl_80561A9C, lbl_80561AA0;
extern float lbl_80561AA4, lbl_80561AA8, lbl_80561AAC, lbl_80561AB0;
#pragma push
#pragma use_lmw_stmw off
#pragma processor 750
#pragma cplusplus on
/* Initialise a freshly allocated crushmaster from the config file: set up the
   per-car radar records, load the crush tuning values into lbl_8043038C, read
   the radar pair overrides, make the round's DSA player and reset the round. */
/* Initialize a freshly allocated crushmaster from the config file: set up per-car radar records, load crush tuning values and radar overrides, then create the round's DSA player and reset the round. */ extern "C" void initCrushMaster(unsigned char *crush) {
    struct { const char *p; } labelsBox;
    labelsBox.p = lbl_80330F48;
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
    *(int *)(crush + 0x170) = fn_801EA994();
    record = crush;
    initialTime = -1.0f;
    entry = crush + 0x90;
    for (carIndex = 0; carIndex < *(int *)(crush + 0x170); record += 0x1C, entry += 0x1C, ++carIndex) {
        record[0x91] = fn_80171EC0(carIndex);
        record[0x90] = 1;
        *(float *)(record + 0xA8) = initialTime;
        *(int *)(record + 0x9C) = 0;
        *(int *)(record + 0x98) = 0;
        *(int *)(record + 0x94) = 0;
        memset(entry + 0x10, 0, 8);
    }
    sectionName = getDifficultySettingString(labels + 0x20C);
    root = *(Config73058 **)((unsigned char *)fn_8000AC38() + 0x20);
    config = root->section( sectionName);
    *(float *)(crush + 0x1A4) = config->number( lbl_8055A2B0, lbl_80561A94);
    lbl_8043038C[0] = lbl_80561A98 * config->number( labels + 0x218, 160.0f);
    lbl_8043038C[1] = lbl_80561A98 * config->number( labels + 0x224, lbl_80561AA0);
    lbl_8043038C[2] = config->number( labels + 0x230, lbl_80561AA4);
    lbl_8043038C[3] = config->number( labels + 0x240, lbl_80561AA8);
    ((unsigned char *)lbl_8043038C)[0x10] = config->boolean( labels + 0x250, 0);
    ((unsigned char *)lbl_8043038C)[0x11] = config->boolean( labels + 0x264, 0);
    *(int *)((unsigned char *)lbl_8043038C + 0x14) = config->integer( labels + 0x278, 10);
    ((unsigned char *)lbl_8043038C)[0x18] = config->boolean( labels + 0x288, 0);
    lbl_8043038C[7] = config->number( labels + 0x2A0, lbl_80561A38);
    lbl_8043038C[8] = config->number( labels + 0x2AC, lbl_80561AAC);
    lbl_8043038C[9] = config->number( labels + 0x2B8, lbl_80561A40);
    lbl_8043038C[10] = config->number( labels + 0x2C8, lbl_80561AB0);
    *(int *)(crush + 8) = 0;
    root = *(Config73058 **)((unsigned char *)fn_8000AC38() + 0x20);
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
    if (animPlayer) animPlayer = fn_802ADDD8(animPlayer, 1);
    *(void **)(crush + 0x1B8) = animPlayer;
    ((void (*)(void *))fn_8017353C)(crush + 0x1AC);
    ((void (*)(void *))resetCrushRound)(crush + 0x1AC);
    Abend_Log((void *)(labels + 0x2F0), *(float *)(crush + 0x1A4),
        lbl_8043038C[0] / lbl_80561A98, lbl_8043038C[1] / lbl_80561A98,
        lbl_8043038C[2], lbl_8043038C[3]);
}
#pragma pop

#pragma cplusplus reset
