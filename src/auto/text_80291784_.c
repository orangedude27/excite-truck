// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#pragma dont_inline drawSunFlare

#pragma cplusplus on
struct QueryObject_80292114 {
    virtual int f0(int *);
    virtual int f1(int *);
    virtual int f2(int *);
    virtual int f3(int *);
    virtual int f4(int *);
};
struct QueryObject_80291A1C {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual float f8(int *, float);
    virtual void f8_unused();
    virtual void f9_unused();
    virtual float f10(int *, float);
};
struct QueryObject_802917C0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual int *getSetting(char *);
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual float getFloat(char *, float);
};
struct Manager_802917C0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual float getFinal(char *);
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual QueryObject_802917C0 *getQuery();
};
#pragma cplusplus reset

extern char gSunFlareEffect[];
extern unsigned char gLensFlareActive;
extern float fn_801EC114(void);
extern float fn_80291784(float, float, float, float);
extern void fn_80291B9C(void *, float *, float);
extern void *DrawList_getCurrentMatrix(void);
__declspec(section ".data") extern int gFlareTable;
extern unsigned char gFlareDrawEnabled;
extern int setViewRangeEnabled(int);
extern void fn_802D3BB0(int);
extern void drawSunFlare(void);
extern void drawFlareTable(void *);
#pragma dont_inline on
extern float lbl_80564480;
extern float lbl_805644A0;
extern float lbl_80564484;
extern float lbl_80564490;
extern char lbl_80349158[];
extern int lbl_8055C938;
extern int gSunQueryKey;
extern void *findParamObject(int *);
extern int RegisterTextureByName(int *, int);
extern int ZQueryPool_Allocate(float);
extern float randFloatInRange(int, float, float);
extern int lbl_8055C924;
extern int lbl_8055C930;
extern int lbl_8055C940;
extern char lbl_80349140[];
extern char lbl_8034914C[];
extern float lbl_80564488;
extern float lbl_8056448C;
extern float lbl_80564494;
extern float lbl_80564498;
extern float lbl_8056449C;
/* Fetch the four current view parameters into scratch slots (DrawList_getViewParams
 * reports tangent, view X, view Y and depth), then return view Y minus 1.0
 * (lbl_80564480). The four incoming float arguments are not used. */
float fn_80291784(float deltaX, float deltaY, float deltaZ, float deltaW) {
    int out0, out1;
    float viewY;
    int out3;
    DrawList_getViewParams(&out0, &out1, &viewY, &out3);
    return viewY - lbl_80564480;
}

#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" int populateFlareTable(void *arg0, void *arg1, void *arg2) {
    typedef struct { float x, y, z; int id; int unk10; unsigned char flags; unsigned char pad[3]; unsigned int color; float value1, value2; } Entry;
    register void *base = arg0;
    register QueryObject_802917C0 *query_object;
    register Entry *entry;
    register Manager_802917C0 *manager = (Manager_802917C0 *)arg1;
    register int zero = 0;
    register float initial;
    register float result2;
    register float scale;
    float best;
    register float result1;
    register float result3;
    best = lbl_80564484;
    initial = best;
    scale = lbl_8056449C;
    *(int *)((char *)base + 0x120) = zero;
    goto check_count;
loop:
    query_object = manager->getQuery();
    if (query_object == 0) goto finish;
    result1 = randFloatInRange(0, lbl_80564488, lbl_8056448C);
    result2 = randFloatInRange(0, lbl_80564490, lbl_80564494);
    result3 = randFloatInRange(0, lbl_80564498, lbl_80564494);
    result2 = query_object->getFloat((char *)&lbl_8055C924, result2);
    entry = (Entry *)((char *)base + *(int *)((char *)base + 0x120) * 0x24);
    entry->x = initial; entry->y = initial; entry->z = initial;
    entry->id = RegisterTextureByName(query_object->getSetting((char *)&lbl_8055C930), 0);
    entry->unk10 = 0; entry->flags = 0;
    entry->color = ((int)(result2 * scale) << 24) | 0x00FFFFFF;
    entry->value1 = query_object->getFloat((char *)&lbl_8055C938, result1);
    entry->value2 = query_object->getFloat((char *)&lbl_8055C940, result3);
    best = (best > entry->value1) ? best : entry->value1;
    *(int *)((char *)base + 0x120) = *(int *)((char *)base + 0x120) + 1;
check_count:
    if (*(int *)((char *)base + 0x120) < 8) goto loop;
finish:
    *(float *)((char *)base + 0x124) = manager->getFinal(lbl_80349140);
    *(float *)((char *)base + 0x128) = manager->getFinal(lbl_8034914C);
    *(float *)((char *)base + 0x12C) = best;
}
#pragma pop

#pragma scheduling invalid_target
/* Release texture references for each entry in the list and mark slots as invalid. */
/* Release the texture reference of every populated lens-flare entry (0x24 bytes apart, id at +0xC) and mark each slot unused (-1). */ void releaseFlareTable(void *flareTable) {
    void *table = flareTable;
    void *entryPtr = table;
    int entryIndex = 0;

    while (entryIndex < *((int *)((char *)table + 0x120))) {
        releaseTextureRef(*((int *)((char *)entryPtr + 0xC)));
        *((int *)((char *)entryPtr + 0xC)) = -1;
        entryPtr = (char *)entryPtr + 0x24;
        entryIndex++;
    }
}
#pragma push
#pragma processor 750
/* Set up the global sun-flare settings (gSunFlareEffect): read the "sun" param query's "radius" (default lbl_805644A0), register the burst texture, allocate a depth query with the fade step, and store the radius. */ void setupSunFlare(void) {
#define querySun  gSunQueryKey
#define keyRadius lbl_8055C938
#define kBurstTex lbl_80349158
#define kZero     lbl_80564484
#define kFadeStep lbl_80564490
#define getFloat  f8
    /* Set up the global sun-flare settings: read the "sun" query's "radius"
     * (default 300), then fill in the burst texture, Z-query effect and fade. */
    struct QueryObject_80291A1C *sunQuery;
    int *flare;
    float radius = 300.0f;
    sunQuery = (struct QueryObject_80291A1C *)findParamObject(&querySun);
    if (sunQuery != 0) {
        radius = sunQuery->getFloat(&keyRadius, lbl_805644A0);
    }
    *(float *)&gSunFlareEffect = kZero;
    flare = (int *)&gSunFlareEffect;
    ((float *)flare)[1] = kZero;
    ((float *)flare)[2] = kZero;
    flare[3] = RegisterTextureByName((int *)&kBurstTex, 0);
    getTextureSlotTexObj();
    flare[4] = ZQueryPool_Allocate(kFadeStep);
    *((unsigned char *)flare + 0x14) = 0;
    flare[6] = -1;
    ((float *)flare)[7] = radius;
#undef getFloat
#undef kFadeStep
#undef kZero
#undef kBurstTex
#undef keyRadius
#undef querySun
}
#pragma pop
/* Releases the texture and effect object held by the global sun/flare settings and clears their slots. */
/* Release the sun-flare burst texture (gSunFlareEffect+0xC, reset to -1) and free its effect object (+0x10, reset to 0). */ void releaseSunFlareEffect(void) {
    int *settings = (int *)&gSunFlareEffect;
    releaseTextureRef(settings[3]);
    {
        int effect = settings[4];
        settings[3] = -1;
        ZQueryPool_Free(effect);
    }
    settings[4] = 0;
}
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling on
/* Submit a world-space point to the debug draw list: project it through the current
 * view matrix into the shared scratch at gSunFlareEffect (using depth), test the
 * projected point against the viewport, queue it for drawing, and record the
 * on-screen result as a byte flag in the scratch. */
/* Projects a world-space point into the shared sun-flare scratch, tests it against the viewport, and stores whether it is on screen. */ void projectSunFlarePoint(void *worldPos, float depth)
{
  int ignored;
  signed char isOnScreen;
  fn_802C8E70((int *) worldPos, (int *) gSunFlareEffect);
  *((float *) (gSunFlareEffect + 8)) = depth;
  ;
  isOnScreen = 0;
  if ((fn_802C8FF4((int *) gSunFlareEffect, *((float *) (gSunFlareEffect + 0x1C))) != 0) && (fn_802D3A5C(*((int *) (gSunFlareEffect + 0x10)), (int *) gSunFlareEffect) != 0))
  {
    isOnScreen = 1;
  }
  if (gSunFlareEffect)
  {
  }
      *((unsigned char *) (gSunFlareEffect + 0x14)) = isOnScreen;
  }
#pragma scheduling on
#pragma opt_common_subs off
void fn_80291B9C(void *arg0, float *arg1, float arg2) {
    float c = arg1[2];
    float b = arg1[1];
    float a = arg1[0];
    char *entry;
    int i;
    *((float *)((char *)arg0 + 0x130)) = a;
    *((float *)((char *)arg0 + 0x134)) = b;
    *((float *)((char *)arg0 + 0x138)) = c;
    fn_802C8E70(arg1, (char *)arg0 + 0x13C);
    *((float *)((char *)arg0 + 0x144)) = arg2;
    if (fn_802C8FF4((char *)arg0 + 0x13C, *((float *)((char *)arg0 + 0x12C)))) {
        *((unsigned char *)arg0 + 0x148) = *((int *)((char *)arg0 + 0x120)) > 0;
        entry = (char *)arg0;
        i = 0;
        while (i < *((int *)((char *)arg0 + 0x120))) {
            *((unsigned char *)entry + 0x14) = 1;
            entry += 0x24;
            i++;
        }
    } else {
        *((unsigned char *)arg0 + 0x148) = 0;
        entry = (char *)arg0;
        i = 0;
        while (i < *((int *)((char *)arg0 + 0x120))) {
            *((unsigned char *)entry + 0x14) = 0;
            entry += 0x24;
            i++;
        }
    }
}
extern double fabs(double);
extern double sin(double);
extern double cos(double);
extern double fn_8002EFB4(float, double);
extern void fn_802D3BB4(int, float *, float *, float *, unsigned int, float);
extern int sScreenWidth;
extern float lbl_80564494, lbl_805644A4, lbl_805644A8, lbl_805644AC;
extern double lbl_805644B0;
extern float lbl_805644B8, lbl_805644BC;
extern double __fabs(double);
extern double lbl_805644C0;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
#pragma scheduling invalid_target
void drawFlareQuad(void *arg0, int arg1) {
    struct Vec3 { float x, y, z; };
    struct Vec3 pos = *(struct Vec3 *)arg0;
    float *p = (float *)arg0;
    float a[3], b[3];
    float ratio = 0.0f;
    float target, s, angle, c;
    unsigned int color;
    int amount;
    double d;

    float num, den;

    d = __fabs((double)(pos.x - lbl_80564494 * (float)sScreenWidth));
    num = (float)d - lbl_805644A4 * (float)sScreenWidth;
    den = lbl_80564494 * (float)sScreenWidth - lbl_805644A4 * (float)sScreenWidth;
    ratio = 0.0f;
    target = num / den;
    pos.z = 1.0f;
    ratio = ratio < target ? target : ratio;
    ratio = ratio > 1.0f ? 1.0f : ratio;

    color = *(unsigned int *)((char *)arg0 + 0x18);
    amount = (int)((float)(color >> 24) * (lbl_80564480 + ratio * lbl_805644A8));
    if (amount <= 0) {
        return;
    }
    color = (amount << 24) | (color & 0xFFFFFF);
    if (arg1 == 0) {
        angle = fn_8002EFB4((pos.x - pos.y) / lbl_805644AC, lbl_805644B0);
        s = sin(angle);
        c = cos(angle);
        a[0] = c;
        a[1] = s;
        a[2] = 1.0f;
        b[0] = s;
        b[1] = -c;
        b[2] = 1.0f;
    } else {
        a[0] = lbl_805644B8;
        a[1] = lbl_805644BC;
        a[2] = 1.0f;
        b[0] = lbl_805644BC;
        b[1] = lbl_805644BC;
        b[2] = 1.0f;
    }
    fn_802D3BB4(*(int *)((char *)&gSunFlareEffect + 0x10), (float *)&pos, a, b, color, p[7]);
}
 #pragma pop

 extern double lbl_805644C0;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void drawFlareTable(void *arg0)
{
  char *ent;
  int i;
  char *ctx;
  float o[3];
  float d[3];
  float sy;
  double s[3];
  double e[3];
  float v[3];
  float *p;
  float t;
  float negd;
  float w;
  float one;
  float zero;
  float step;
  float scale;
  float k;
  float sx;
  float sz;
  ctx = (char *) arg0;
  p = (float *) DrawList_getCurrentMatrix();
  t = *((float *) (ctx + 0x124));
  o[0] = p[0x24 / 4] + (p[0x18 / 4] * t);
  o[1] = p[0x28 / 4] + (p[0x1C / 4] * t);
  o[2] = p[0x2C / 4] + (p[0x20 / 4] * t);
  d[0] = o[0] - (*((float *) (((char *) arg0) + 0x130)));
  d[1] = o[1] - (*((float *) (ctx + 0x134)));
  d[2] = o[2] - (*((float *) (((char *) arg0) + 0x138)));
  PSVECNormalize(d, d);
  w = *((float *) (ctx + 0x128));
  negd = -(w - (*((float *) (ctx + 0x124))));
  one = lbl_80564480;
  k = (*((float *) (ctx + 0x13C))) / ((float) sScreenWidth);
  zero = lbl_80564484;
  s[0] = o[0] + (((0, d[0])) * negd);
  s[1] = o[1] + (d[0, 1] * negd);
  s[2] = o[2] + (negd * d[2]);
  e[0] = s[0] + (d[0] * w);
  step = one / ((float) (*((int *) (ctx + 0x120))));
  e[1] = s[1] + (d[1] * w);
  e[2] = s[2] + (d[2] * w);
  sx = ((float) e[0]) - ((float) s[0]);
  sy = ((float) e[1]) - ((float) s[1]);
  sz = ((0, (float) e[2])) - ((float) s[2]);
  ent = ctx;
  for (i = 0; i < (*((int *) (ctx + 0x120))); ent += 0x24, i++)
  {
    scale = (((float) i) * step) + ((*((float *) (ent + 0x20))) * k);
    if (one < scale)
    {
      if (1)
      {
        scale = one;
      }
    }
    if (zero > scale)
    {
      scale = zero;
    }
    v[1] = ((float) s[1]) + (scale * sy);
    v[0] = ((float) s[0]) + (scale * sx);
    v[2] = ((float) s[2]) + (scale * sz);
    fn_802C8E70(v, ent);
    if (((*((unsigned char *) (ent + 0x14))) != 0) && (fn_802C8FF4(ent, lbl_80564484) != 0))
    {
      DrawList_beginOrthoProjection(*((int *) (ent + 0xC)));
      drawFlareQuad(ent, 0);
      DrawList_RestoreNormalMode();
    }
  }

}
#pragma pop

#pragma dont_inline on
void drawSunFlare(void) {
    /* Reset/close the track camera state: release resource slot [3], apply state update, then finalize. */
    int *state = (int *)&gSunFlareEffect;
    DrawList_beginOrthoProjection(state[3]);
    drawFlareQuad(state, 1);
    DrawList_RestoreNormalMode();
}

extern void *getWeatherState(void);
extern void *getQuietValueFile(int *);
extern void releaseValueFile(void *);
extern int populateFlareTable(void *, void *, void *);
extern void setupSunFlare(void);
extern int kFlareValFile;
__declspec(section ".data") extern int kFlareValFile;
#pragma cplusplus on
#pragma scheduling invalid_target
/* Enable the lens-flare system only when the weather state is clear (precip
 * type 0 and the flag at +4 == 0), caching the result in gLensFlareActive.
 * When active: load the "flare.val" config; if its "sun" query exposes a
 * manager (f2 != 0) use it to populate gFlareTable, otherwise reset the
 * table's entry count at +0x120 to 0; then set up the sun flare. */
extern "C" void initLensFlareSystem(void) {
    void *weather;
    void *config;
    int enabled;
    unsigned char active;

    weather = getWeatherState();
    active = 0;
    enabled = 0;
    if (*((unsigned char *)weather + 4) == 0 && *((int *)weather) == 0)
        enabled = 1;
    if (enabled != 0)
        active = 1;
    gLensFlareActive = active;

    if (active != 0) {
        config = getQuietValueFile(&kFlareValFile);
        if (config != 0) {
            if (((QueryObject_80292114 *)config)->f2(&gSunQueryKey) != 0) {
                int manager = ((QueryObject_80292114 *)config)->f0(&gSunQueryKey);
                ((int (*)(void *, void *))populateFlareTable)(&gFlareTable, (void *)manager);
            }
            releaseValueFile(config);
        } else {
            int *entryCount = (int *)((char *)&gFlareTable + 0x120);
            *entryCount = 0;
        }
        setupSunFlare();
    }
}
#pragma scheduling on
#pragma cplusplus reset
void releaseLensFlareSystem(void) {
    /* If the lens-flare system is active, release its global effects and every effect held in the flare table. */
    #define ReleaseGlobal  releaseSunFlareEffect
    #define ReleaseTable   releaseFlareTable
    if (gLensFlareActive != 0) {
        ReleaseGlobal();
        ReleaseTable((int *)&gFlareTable);
    }
    #undef ReleaseTable
    #undef ReleaseGlobal
}

#pragma processor 750
void fn_8029222C(void) {
    int *base;
    char *p;
    int count;
    char zero;
    if (gLensFlareActive == 0) return;
    p = (char *)&gFlareTable;
    base = (int *)p;
    count = 0;
    zero = 0;
    goto check;
loop:
    p[0x14] = zero;
    p += 0x24;
    count++;
check:
    if (count < base[0x48]) goto loop;
    *((char *)&gSunFlareEffect + 0x14) = 0;
}
/* Per-frame lens-flare pass: when flares are active and enabled, temporarily disable view-range clipping, draw the on-screen sun flare and the flare-table billboards, then restore the previous view-range setting. */ /* Debug draw hook gated on two flags: temporarily disable view-range clipping, refresh the track camera and effect overlays when enabled, then restore the previous view-range setting. */ void drawLensFlares(void)
{
  int prevViewRange;
  if (gLensFlareActive == 0)
  {
    goto done;
  }
  if (gFlareDrawEnabled == 0)
  {
    if (gFlareDrawEnabled)
    {
      goto done;
    }
    else
    {
      goto done;
    }
  }
  goto body;
  done2:
  goto done;

  body:
  prevViewRange = setViewRangeEnabled(0);

  if (*((unsigned char *) (gSunFlareEffect + 0x14)))
  {
    fn_802D3BB0(*((int *) (gSunFlareEffect + 0x10)));
  }
  if (*((unsigned char *) (gSunFlareEffect + 0x14)))
  {
    drawSunFlare();
  }
  if (*(((unsigned char *) (&gFlareTable)) + 0x148))
  {
    drawFlareTable(&gFlareTable);
  }
  setViewRangeEnabled(prevViewRange);
  done:
  ;

  ;
}

#pragma push
#pragma processor 750
/* Advance the sun/flare position: add the sun direction scaled by frame time to the draw-matrix translation, then refresh the flare table when lens flares are active. */ void updateSunFlarePosition(float *sunDirection) {
    float *base;
    register float dt;
    volatile float flarePos[3];
    register float deltaZ;
    register float deltaY;
    register float newX;
    register float deltaX;
    /* Advance the sun/flare position by arg0 scaled by frame time when enabled. */
    if (gLensFlareActive != 0) {
        dt = fn_801EC114();
        base = (float *)DrawList_getCurrentMatrix();
        deltaX = sunDirection[0] * dt;
        deltaY = sunDirection[1] * dt;
        newX = base[9];
        newX += deltaX;
        deltaZ = sunDirection[2] * dt;
        flarePos[0] = newX;
        flarePos[1] = base[10] + deltaY;
        flarePos[2] = base[11] + deltaZ;
        dt = fn_80291784(deltaZ, deltaY, newX, deltaX);
        projectSunFlarePoint((float *)flarePos, dt);
        fn_80291B9C(&gFlareTable, (float *)flarePos, dt);
    }
}
#pragma pop
void fn_802923C4(int color) {
    unsigned int packedColor;
    unsigned int *settings;
    unsigned int rgb;
    /* When the lens-flare system is active, set the low 24 bits (RGB) of the
       packed color/intensity word at settings+0x18, keeping its high byte. */
    if (gLensFlareActive == 0) return;
    settings = (unsigned int *)gSunFlareEffect;
    packedColor = settings[6];
    rgb = (unsigned int)color & 0x00FFFFFF;
    settings[6] = (packedColor & 0xFF000000) | rgb;
}

extern float lbl_8056449C;
extern double lbl_805644C8;
__declspec(section ".data") extern int gFlareTable;
void setSunFlareIntensity(float scale) {
#define kOne      lbl_80564480  /* 1.0f - upper clamp for the intensity scale */
#define kZero     lbl_80564484  /* 0.0f - lower clamp for the intensity scale */
#define kMaxAlpha lbl_8056449C  /* 255.0f - alpha byte when the scale is 1 */
    /* When the lens-flare system is active, clamp the intensity scale to [0,1], set the
       sun-flare settings' packed word at gSunFlareEffect+0x18 to alpha 255*scale (keeping
       its RGB), and rescale every gFlareTable entry's alpha byte by the same factor. */
    register int *settingsPtr;
    register int scaledAlpha;
    register int *entryPtr;
    register int entryIndex;
    register unsigned int packedWord;
    register float clampedScale;
    if (gLensFlareActive != 0) {
        clampedScale = kOne < scale ? kOne : scale;
        clampedScale = clampedScale > kZero ? clampedScale : kZero;
        settingsPtr = (int *)&gSunFlareEffect;
        packedWord = (unsigned int)settingsPtr[6];
        packedWord &= 0xFFFFFFu;
        scaledAlpha = (int)(kMaxAlpha * clampedScale);
        settingsPtr[6] = (int)(((unsigned int)scaledAlpha << 24) | packedWord);
        entryPtr = (int *)&gFlareTable;
        for (entryIndex = 0; entryIndex < (&gFlareTable)[0x48]; entryIndex++) {
            packedWord = (unsigned int)entryPtr[6];
            entryPtr[6] = (int)(((unsigned int)(int)(clampedScale * (float)(packedWord >> 24)) << 24) | (packedWord & 0xFFFFFFu));
            entryPtr = (int *)((char *)entryPtr + 0x24);
        }
    }
#undef kOne
#undef kZero
#undef kMaxAlpha
}

