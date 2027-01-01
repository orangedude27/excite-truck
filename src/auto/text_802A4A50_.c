// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed char s8;
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef struct V3A70E4 { f32 x, y, z; } V3A70E4;
extern f32 PSQUATMultiply(void *, void *);
extern f32 PSVECDotProduct(f32 *, f32 *);
extern void PSVECCrossProduct(f32 *, f32 *, f32 *);
extern f32 PSVECMag(f32 *);
extern s32 randomIntBelow(s32);
extern f32 randFloatBetween(f32, f32);
extern s32 emitEffectEntryFullSpread(s32, f32 *, f32 *);
extern void DrawList_ResetAndBeginMode2(s32);
extern s32 beginParticleMeshPass(s32);
extern void endParticleDraw(void);
extern void drawBillboardParticle(void *, s32, f32, double, double, double);
extern f32 lbl_805648D8;
extern f32 lbl_80564860;
extern s32 getCurrentPlayerIndex(void);
extern int DrawList_getCurrentMatrix(void);
extern void MRModel_SetInstanceTransform(s32, f32 *);
extern void DrawList_setAlpha(f32);
extern void DrawList_resetAlpha(void);
extern double cos(double), sin(double);
extern double mslSqrt(double);
extern f32 lbl_80564858, lbl_8056485C, lbl_80564878;
extern f32 lbl_8056487C, lbl_80564880, lbl_80564884, lbl_80564864;
extern s32 gRainSystem;
extern char lbl_80349C88[];
extern s32 operatorNew(s32, char *);
extern s32 fn_802A6944(s32, s32, s32);
extern s32 operatorNewArray();
extern s32 constructNewArray(s32, void *, s32, s32, s32);
extern void noopVec3ElementInit(void);
extern char lbl_80349CAC[];
extern s32 lbl_8055CBC0;
extern char lbl_80349CA0[];
extern s32 lbl_8055CBB8, lbl_8055CBBC;
/* Weather drop object whose camera-depth fields updateRainDepthRange fills in. */
typedef struct RainDepthObj {
    u8 pad0[0x10];
    s32 playerId;    /* +0x10: also the model/draw-list index in fn_802A6A7C */
    f32 tanHalfFov;  /* +0x14: lateral spread tan(fov/2) */
    f32 dropNear;    /* +0x18: nearest drop depth (near plane + 1) */
    f32 dropFar;     /* +0x1C: farthest drop depth (quadratic root) */
} RainDepthObj;
typedef union { double d; struct { f32 x, z; }; } Vec2_802A775C;
typedef struct {
    void *points;
    s32 count;
    s32 unk8;
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 radius;
    f32 unk1C;
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    f32 unk38;
    f32 unk3C;
} Obj802A775C;
void setViewRangeEnabled(s32);
void *getWeatherState(void);
void setViewRangeEnabled(s32);
s32 setModelColor(s32);
s32 setViewScaleRange(f32, f32, f32);
f32 updateWeatherDeltaTime(void);
void fn_802A6A7C();
void updateRainDepthRange(void *);
void fn_802A6F70(void *, void *);
void generateFrustumEffectSamples(void *);
s32 generateEffectSamples(void *, f32, f32, f32);
void fn_802A5CA4();
void updateAllMistItems(void);
void generateParticlePoints(void *);
extern s32 gSnowSystem;
extern s32 gRainSystem;
extern f32 sWeatherDeltaTime;
s32 initRainEmitter(s32 *);
void initSnowEmitter();
void scatterAllMistItems(void);
extern s32 mistItemTable[];
extern s32 mistItemCount;
void scatterWeatherParticles(s32);
extern s32 weatherParticleEffect, snowModelInstance, snowQuadTexture;
extern u8 lbl_80349BF0[], lbl_8055CBC8;
s32 MRModel_ReleaseModel(void);
s32 releaseTextureRef(s32);
extern s32 freeNewArrayBlock(s32);
extern s32 fn_80128668(void *);
s32 destroyAllMistItems(void);
s32 destroyEffect(void);
s32 destroySnowSystem(s32, s32);
void *destroyRainSystem(void *, s32);
s32 getRecordEntryCount(void);
s32 spawnWeatherSystem(s32);
void fn_802A53B0(void *, s32);
s32 registerCarCallback(void *);
s32 collectMistChildItems(void);
s32 RegisterTextureByName(void *, s32);
void *findParamObject(void *);
s32 mrModelCreateFromPath(void *, s32, s32);
s32 isTipsOverlayActive(void);
f32 readFrameTime(void);
s32 KERNEL_GetTimeMs(void);
extern s32 sLastWeatherTickMs;
extern f32 kMillisPerSecond, kScalarPoint05;
extern f32 lbl_80564850, lbl_80564858, lbl_8056485C, kDefaultRangeMax;
void randomizeSpawnPoints();
void appendSampleVector(void *, f32 *);
f32 randFloatInRange(s32, f32, f32);
extern f32 lbl_80564894, lbl_80564898, lbl_805648AC, lbl_805648B0;
extern void getWindVector(f32 *);
extern float getDisplayAspectScale(void);
static inline void Mtx33MultVec_802A6470(const f32 *m, const f32 *src, f32 *dst) {
    if (src == dst) {
        f32 t0 = src[1] * m[1];
        f32 t1 = src[0] * m[0];
        f32 t2 = src[2] * m[2];
        f32 x = t2 + (t1 + t0);
        f32 u0 = src[1] * m[4];
        f32 u1 = src[0] * m[3];
        f32 u2 = src[2] * m[5];
        f32 y = u2 + (u1 + u0);
        f32 w0 = src[1] * m[7];
        f32 w1 = src[0] * m[6];
        f32 w2 = src[2] * m[8];
        f32 z = w2 + (w1 + w0);
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    } else {
        f32 t0 = src[1] * m[1];
        f32 t1 = src[0] * m[0];
        f32 t2 = src[2] * m[2];
        dst[0] = t2 + (t1 + t0);
        {
            f32 u0 = src[1] * m[4];
            f32 u1 = src[0] * m[3];
            f32 u2 = src[2] * m[5];
            dst[1] = u2 + (u1 + u0);
        }
        {
            f32 w0 = src[1] * m[7];
            f32 w1 = src[0] * m[6];
            f32 w2 = src[2] * m[8];
            dst[2] = w2 + (w1 + w0);
        }
    }
}
static inline f32 dot_802A53B0(f32 ax, f32 bx, f32 ay, f32 by, f32 az, f32 bz) {
    return (az * bz) + ((ax * bx) + (ay * by));
}
static inline void VecMtxMult_802A53B0(const f32 *m, const f32 *src, f32 *dst) {
    f32 tx, ty, tz;
    if (dst == src) {
        tx = dot_802A53B0(src[0], m[0], src[1], m[3], src[2], m[6]);
        ty = dot_802A53B0(src[0], m[1], src[1], m[4], src[2], m[7]);
        tz = dot_802A53B0(src[0], m[2], src[1], m[5], src[2], m[8]);
        dst[0] = tx;
        dst[1] = ty;
        dst[2] = tz;
    } else {
        dst[0] = dot_802A53B0(src[0], m[0], src[1], m[3], src[2], m[6]);
        dst[1] = dot_802A53B0(src[0], m[1], src[1], m[4], src[2], m[7]);
        dst[2] = dot_802A53B0(src[0], m[2], src[1], m[5], src[2], m[8]);
    }
}
extern f32 __fabsf(f32);
extern char s_floatEpsilon[];
extern f32 lbl_80564854;
extern s32 sScreenWidth, sScreenHeight;
void drawAllMistItems(void);
void drawRainParticles(void *);
void gxDisableFog(void);
void drawWeatherOverlay(void *);
void *getPlayerFrameData(void);
extern float setFloatStateStub(float);
extern void DrawList_beginMode2Draw(int, int);
extern int beginPointBatch(int, void *, float, int);
extern void addBatchQuad(void *, float, float, float);
extern void endPointBatch(void);
extern void DrawList_RestoreNormalMode(void);
extern f32 particleLog2Ten;
extern f32 lbl_80564884;
extern f32 lbl_80564890;
extern double lbl_80564848;
typedef struct { f32 *pts; s32 count; s32 maxCount; s32 texHandle; s32 unk10; f32 scale; f32 rangeMin; f32 rangeMax; f32 pad20[3]; f32 vec[3]; } RainSystem;
typedef struct { f32 *pts; s32 count; s32 pad8; s32 unkC; s32 unk10; f32 x14; f32 y18; char pad1C[0x28]; f32 vec[3]; } Obj802A5FE4;
s32 DrawList_setupMode3(s32);
void DrawList_endOverlayPass(void);
void drawTexturedScreenQuad(s32, s32, f32, f32, u32, f32, f32, f32, f32);

/* Weather/particle frame delta in seconds: while the tips overlay is up use the real-time millisecond delta (capped at 0.05 s) so effects keep animating, otherwise the game's fixed timestep. */ f32 updateWeatherDeltaTime(void) {
    f32 cappedDelta;
    s32 nowMs;
    s32 deltaMs;
    if (isTipsOverlayActive() != 0) {
        nowMs = KERNEL_GetTimeMs();
        deltaMs = nowMs - sLastWeatherTickMs;
        cappedDelta = kScalarPoint05;
        sLastWeatherTickMs = nowMs;
        if ((f32)deltaMs / kMillisPerSecond < cappedDelta)
            return (f32)deltaMs / kMillisPerSecond;
        return cappedDelta;
    }
    return readFrameTime();
}

/* Return the cached frame delta time in seconds, refreshed each frame by updateWeatherEffects via updateWeatherDeltaTime. */
/* Return the cached frame delta time in seconds, refreshed each frame by updateWeatherEffects via updateWeatherDeltaTime. */ f32 getWeatherDeltaTime(void) {
    return sWeatherDeltaTime;
}

#pragma cplusplus on
extern "C" void initWeatherResources(void) {
    /* Initialize weather presentation: spawn the rain/snow system for the current
     * weather state, register the car splash callback, load the snow quad texture,
     * then resolve and load the snow model. */
    struct WeatherParams {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual s32 resolveModelPath(void *, void *);
    };
    u8 *stringBase = lbl_80349BF0;
    s32 weatherState = (s32)getWeatherState();
    if (getRecordEntryCount() == 1) spawnWeatherSystem(weatherState);
    registerCarCallback((void *)fn_802A53B0);
    collectMistChildItems();
    snowQuadTexture = RegisterTextureByName((char *)stringBase + 0x28, 0);
    {
        s32 modelPath = (s32)((char *)stringBase + 0x38);
        struct WeatherParams *params = (struct WeatherParams *)findParamObject(&lbl_8055CBC8);
        if (params != 0) modelPath = params->resolveModelPath((void *)((char *)stringBase + 0x48), (void *)modelPath);
        snowModelInstance = mrModelCreateFromPath((void *)modelPath, 0, 0);
    }
}
#pragma cplusplus reset
/* Release everything initWeatherResources loaded: the snow model, the snow quad texture, the registered effect objects, the weather particle effect and the rain/snow systems, clearing each handle. */ void shutdownWeatherResources(void) {
    /* Release tracked resources/handles and reset their globals to inactive sentinels. */
    s32 handle;
    handle = snowModelInstance;
    if (handle != -1) { ((s32 (*)(s32))MRModel_ReleaseModel)(handle); snowModelInstance = -1; }
    releaseTextureRef(snowQuadTexture);
    destroyAllMistItems();
    handle = weatherParticleEffect;
    if (handle != 0) { ((s32 (*)(s32))destroyEffect)(handle); weatherParticleEffect = 0; }
    handle = gSnowSystem;
    if (handle != 0) { ((void (*)(s32, s32))destroySnowSystem)(handle, 1); gSnowSystem = 0; }
    handle = gRainSystem;
    if (handle != 0) { destroyRainSystem((void *)handle, 1); gRainSystem = 0; }
}

/* Reinitialize the weather subsystems: reset the active rain system and snow
 * system through their init helpers, then refresh every registered mist item. */
void resetWeatherSystems(void) {
    if (gRainSystem != 0) initRainEmitter((s32 *)gRainSystem);
    if (gSnowSystem != 0) ((void (*)(void *))initSnowEmitter)((void *)gSnowSystem);
    scatterAllMistItems();
}

#pragma dont_inline on
/* Updates the stored time value and refreshes the active subsystems. */
/* Per-frame weather tick: cache the frame delta via updateWeatherDeltaTime, then update the active rain and snow systems and every registered mist item. */ void updateWeatherEffects(void) {
    sWeatherDeltaTime = updateWeatherDeltaTime();
    if (gRainSystem != 0) fn_802A6A7C(gRainSystem);
    if (gSnowSystem != 0) fn_802A5CA4(gSnowSystem);
    updateAllMistItems();
}
#pragma dont_inline reset
/* Apply the level's fog parameters (model color, view range, scale range) when the weather state has fog active. */ void applyWeatherFog(void) {
    /* Apply the level's fog parameters when the weather state has fog active. */
    u8 *weather = (u8 *)getWeatherState();
    if (weather[0x18] != 0) {
        setViewRangeEnabled(1);
        setModelColor(*(s32 *)(weather + 8));
        setViewScaleRange(*(f32 *)(weather + 0xC), *(f32 *)(weather + 0x10), *(f32 *)(weather + 0x14));
    }
}

/* Turn off the view-scale range scrolling (setViewRangeEnabled(0) clears the enabled flag and snaps to the end range). */
void disableViewRange(void) { setViewRangeEnabled(0); }

#pragma scheduling invalid_target
/* Per-frame weather pass: draws the snow quad sprites, clears fog when the weather
 * state has fog disabled, draws whichever particle system is active (rain, else
 * snow) and then the fading full-screen weather overlay quad. */
void drawWeatherEffects(void) {
    u8 *weather = (u8 *)getWeatherState();
    s32 activeSystem;
    f32 fade;
    s32 scaledAlpha;
    s32 nonnegativeAlpha;
    s32 alpha;

    drawAllMistItems();
    if (weather[0x18] != 0)
        gxDisableFog();

    activeSystem = gRainSystem;
    if (activeSystem != 0) {
        drawRainParticles((void *)activeSystem);
    } else {
        activeSystem = gSnowSystem;
        if (activeSystem != 0)
            ((void (*)(s32))drawWeatherOverlay)(activeSystem);
    }

    fade = *(f32 *)((u8 *)getPlayerFrameData() + 0xDC);
    if (!((f32)__fabs((double)fade) <= *(f32 *)(void *)&s_floatEpsilon)) {
        scaledAlpha = (s32)(lbl_80564850 * (lbl_80564854 * fade));
        nonnegativeAlpha = scaledAlpha & ((-scaledAlpha & ~scaledAlpha) >> 31);
        alpha = 0xFF;
        if (nonnegativeAlpha < 0xFF)
            alpha = nonnegativeAlpha;

        DrawList_setupMode3(snowQuadTexture);
        ((void (*)(f32, f32, f32, f32, s32, s32, s32, s32, s32))drawTexturedScreenQuad)(
            lbl_80564858, lbl_80564858, lbl_8056485C, lbl_8056485C,
            0, 0, sScreenWidth, sScreenHeight,
            (alpha << 24) | 0x00FFFFFF);
        DrawList_endOverlayPass();
    }
}

/* One 0xE0-byte weather entry in the array owned by the weather object
 * (getPlayerFrameData() = the object, getCurrentPlayerIndex() = the entry being drawn).
 * Only the snow fields this file reads are named. */
typedef struct SnowLayer {
    u8 pad_00[0xD8];
    f32 modelFade; /* +0xD8 snow model fade-in, 0..1 */
    f32 quadAlpha; /* +0xDC screen snow quad opacity, 0..1 */
    f32 spinAngle; /* +0xE0 yaw of the snow model, radians (one float past the entry) */
} SnowLayer;

/* Constants of the snow pass; the game keeps the floats in the small-data pool. */
#define SNOW_LAYER_SIZE 0xE0                   /* bytes per weather entry */
#define FLOAT_EPSILON (*(f32 *)s_floatEpsilon)   /* 2^-15: |x| at or below this counts as zero */
#define FADE_TO_ALPHA lbl_80564854             /* 255.0f: 0..1 fade -> 8-bit alpha */
#define FLOAT_ZERO lbl_80564858                /* 0.0f */
#define FLOAT_ONE lbl_8056485C                 /* 1.0f */
#define FLOAT_HALF lbl_80564850                /* 0.5f */
#define EFFECT_MIN_FALL_VELOCITY lbl_805648C4  /* -0.01f: at or above this a drop is falling or level */
#define FADE_TO_BRIGHTNESS lbl_80564860        /* 2.0f: snow fade -> model brightness */
#define SNOW_TINT_RGB 0x00E6F0FF               /* pale blue snow tint; alpha is OR'd on top */
#define RENDER_WIDTH sScreenWidth              /* 640 */
#define RENDER_HEIGHT sScreenHeight             /* 480 */
/* drawTexturedScreenQuad really takes UVs, then the screen rectangle and a packed RGBA colour. */
typedef void DrawTexturedQuad(f32, f32, f32, f32, s32, s32, s32, s32, s32);

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Draw the snow weather pass: a tinted full-screen quad plus the spinning, camera-centred snow model. */ void drawSnowWeather(void) {
    /* Draw the snow weather pass for the entry being rendered: a full-screen
     * snowquad.tex quad tinted pale blue with the entry's +0xDC alpha, then the
     * snow model (snowModelInstance) centred on the camera, spun about Y by the +0xE0
     * angle and lit by min(1, 2 * the +0xD8 fade). */
    register s32 alpha;
    SnowLayer *layer;
    s32 layerOff;
    f32 quadAlpha;
    f32 magnitude;
    s32 scaledAlpha;
    s32 clampedAlpha;
    const f32 *viewMtx;
    f32 modelMtx[12];
    f32 angle;
    f32 cosine;
    f32 sine;
    f32 brightness;
    f32 fadeBrightness;
    layerOff = getCurrentPlayerIndex() * SNOW_LAYER_SIZE;
    layer = (SnowLayer *)((u8 *)getPlayerFrameData() + layerOff);
    quadAlpha = layer->quadAlpha;
    magnitude = (f32)__fabs((double)quadAlpha);
    if (!(magnitude <= FLOAT_EPSILON)) {
        alpha = 0xFF;
        scaledAlpha = (s32)(FADE_TO_ALPHA * quadAlpha);
        clampedAlpha = scaledAlpha & ((-scaledAlpha & ~scaledAlpha) >> 31);
        if (clampedAlpha < 0xFF)
            alpha = clampedAlpha;
        DrawList_setupMode3(snowQuadTexture); /* start a 2D batch on the snowquad.tex texture */
        ((DrawTexturedQuad *)drawTexturedScreenQuad)(
            FLOAT_ZERO, FLOAT_ZERO, FLOAT_ONE, FLOAT_ONE,
            0, 0, RENDER_WIDTH, RENDER_HEIGHT,
            (alpha << 24) | SNOW_TINT_RGB);
        DrawList_endOverlayPass();
    }
    magnitude = (f32)__fabs((double)layer->modelFade);
    if (!(magnitude <= FLOAT_EPSILON) && snowModelInstance != -1) {
        viewMtx = (const f32 *)DrawList_getCurrentMatrix();
        modelMtx[9] = viewMtx[9];
        modelMtx[10] = viewMtx[10];
        modelMtx[11] = viewMtx[11];
        angle = layer->spinAngle;
        cosine = (f32)cos((double)angle);
        sine = (f32)sin((double)angle);
        modelMtx[0] = cosine;
        modelMtx[1] = FLOAT_ZERO;
        modelMtx[2] = -sine;
        modelMtx[3] = FLOAT_ZERO;
        modelMtx[4] = FLOAT_ONE;
        modelMtx[5] = FLOAT_ZERO;
        modelMtx[6] = sine;
        modelMtx[7] = FLOAT_ZERO;
        modelMtx[8] = cosine;
        brightness = FLOAT_ONE;
        fadeBrightness = FADE_TO_BRIGHTNESS * layer->modelFade;
        brightness = (brightness < fadeBrightness) ? brightness : fadeBrightness;
        DrawList_setAlpha(brightness); /* model brightness */
        MRModel_SetInstanceTransform(snowModelInstance, modelMtx);
        DrawList_resetAlpha();
    }
}
#pragma scheduling on
#pragma pop
extern void PSVECCrossProduct(float *, float *, float *);
extern float PSVECMag(float *);
extern void Abend_Panic(const char *, ...);
extern const char strDropletSourceTooSmall[];
extern const char KEY_DROPLET_N, KEY_DROPLET_ORIG, KEY_DROPLET_SV, KEY_DROPLET_TV;
extern float lbl_80564860, lbl_80564864;
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" s32 readDropletSource(float *out, void *object) {
    struct Vec3 {
        float x, y, z;
    };
    /* A droplet source object: its named vector parameters ("n", "orig", "sv",
     * "tv") are fetched through the string-keyed getter below the v0..v10 slots. */
    struct DropletSource {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual Vec3 get(const char *key);
    };
    /* Copies the source's four vectors into out[0..11] (n, orig, sv, tv) and
     * checks the emission rectangle is not degenerate; 0 when no source. */
    if (object != 0) {
        const Vec3 &normal = ((DropletSource *)object)->get(&KEY_DROPLET_N);
        out[0] = normal.x; out[1] = normal.y; out[2] = normal.z;
        const Vec3 &origin = ((DropletSource *)object)->get(&KEY_DROPLET_ORIG);
        out[3] = origin.x; out[4] = origin.y; out[5] = origin.z;
        const Vec3 &sv = ((DropletSource *)object)->get(&KEY_DROPLET_SV);
        out[6] = sv.x; out[7] = sv.y; out[8] = sv.z;
        const Vec3 &tv = ((DropletSource *)object)->get(&KEY_DROPLET_TV);
        out[9] = tv.x; out[10] = tv.y; out[11] = tv.z;
        Vec3 cross;
        PSVECCrossProduct(out + 6, out + 9, &cross.x);
        /* 2.5 * |sv x tv| < 2.0: the source rectangle is too small. */
        if (lbl_80564864 * PSVECMag(&cross.x) < lbl_80564860)
            Abend_Panic(strDropletSourceTooSmall);
        return 1;
    }
    return 0;
}
#pragma cplusplus reset
#pragma scheduling on

extern f32 lbl_8056485C, lbl_80564868, lbl_8056486C, lbl_80564870, lbl_80564874;
extern s32 weatherParticleEffect;
extern unsigned char lbl_80349BF0[];
extern unsigned char particleEffectEntryPool[];
extern s32 lbl_8055CBE8;
s32 getTrackCount(void);
void *getNoteTrack(s32);
s32 sceneObjectMatchesName(void *, s32);
void *getSceneObjectByName(void *, s32);
void clearEffectArgs(void *);
s32 createParticleEffect(void *, void *, void *, f32, f32, f32, f32);
int sprintf(char *, const char *, ...);
#pragma scheduling on
#pragma cplusplus on
extern "C" void fn_802A50F8(void) {
    struct Init { s32 a, b; f32 c[15]; s32 d; f32 e[12]; };
    struct Frame { u8 pad[0x18]; struct Init init; u8 unkTail[0x10]; };
    struct Lookup {
        virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
        virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
        virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
        virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19();
        virtual void f20();
        virtual void *get(const char *);
    };
    struct Frame frame;
    char name[4];
    u8 *base;
    u8 *entry;
    s32 i;
    void *section;
    void *track;
    struct Init *initPtr;
    base = lbl_80349BF0;
    clearEffectArgs(&frame.init);
    frame.init.a = 0;
    frame.init.c[0] = lbl_80564868;
    frame.init.b = 0x100;
    frame.init.c[1] = lbl_8056485C;
    frame.init.c[2] = lbl_8056486C;
    frame.init.c[3] = lbl_8056486C;
    frame.init.c[4] = lbl_8056486C;
    frame.init.c[5] = lbl_8056485C;
    frame.init.c[6] = lbl_8056485C;
    frame.init.c[7] = lbl_8056485C;
    frame.init.c[10] = lbl_8056485C;
    ((s32 *)&frame.init)[17] = 5;
    frame.init.c[19] = lbl_80564870;
    frame.init.c[18] = lbl_80564870;
    frame.init.c[21] = lbl_8056485C;
    frame.init.c[20] = lbl_80564874;
    frame.init.c[27] = lbl_8056485C;
    frame.init.c[25] = lbl_8056485C;
    frame.init.c[23] = lbl_8056485C;
    initPtr = &frame.init;
    weatherParticleEffect = createParticleEffect(initPtr, base + 0x80, base + 0x1c, lbl_80564870, lbl_8056486C, lbl_8056485C, lbl_80564868);
    entry = particleEffectEntryPool;
    for (i = 0; i < getTrackCount(); entry += 0xC4, ++i) {
        track = getNoteTrack(i);
        *(s32 *)(entry + 0xC0) = 0;
        if (((s32 (*)(void *, s32))sceneObjectMatchesName)(track, (s32)&lbl_8055CBE8)) {
            section = getSceneObjectByName(track, (s32)&lbl_8055CBE8);
            *(s32 *)(entry + 0xC0) = 0;
            while (*(s32 *)(entry + 0xC0) < 4) {
                void *value;
                sprintf(name, (char *)(base + 0x8c), *(s32 *)(entry + 0xC0) + 1);
                value = ((Lookup *)section)->get(name);
                if (!readDropletSource((float *)(entry + *(s32 *)(entry + 0xC0) * 0x30), value)) break;
                *(s32 *)(entry + 0xC0) = *(s32 *)(entry + 0xC0) + 1;
            }
        }
    }
}
#pragma cplusplus reset
#pragma scheduling invalid_target
void spawnRainSystem(f32 intensity) {
    /* Spawn the rain system: clamp intensity to 0..1, scale it to at most 512
       drops, allocate and initialize the "rain system" object, publish it to
       the global rain handle, then rebuild its particle tracks. */
    f32 clampedIntensity;
    s32 dropCount;
    s32 rainSystem;

    clampedIntensity = 1.0f < intensity ? 1.0f : intensity;
    clampedIntensity = clampedIntensity > lbl_80564858 ? clampedIntensity : lbl_80564858;
    dropCount = (s32)(lbl_80564878 * clampedIntensity);
    rainSystem = operatorNew(0x44, lbl_80349C88);
    if (rainSystem != 0) {
        rainSystem = fn_802A6944(rainSystem, dropCount, 0);
    }
    gRainSystem = rainSystem;
    fn_802A50F8();
}
#pragma scheduling on
extern f32 lbl_80564858, lbl_8056485C, lbl_80564878;
extern char lbl_80349C94[];
s32 operatorNew(s32, char *);
void *fn_802A5AE8(void *, s32, s32);
#pragma processor 750
#pragma scheduling on
/* Spawn the snow system: clamp intensity to 0..1, turn it into a flake count
 * (0..512), allocate/init the "snow system" object via fn_802A5AE8 and publish
 * it to the global snow-system handle gSnowSystem. */
/* Spawn the snow system: clamp intensity to 0..1, convert it to a flake count, allocate and initialize the emitter, and publish it to gSnowSystem. */ void createSnowSystem(f32 intensity) {
    f32 norm;
    s32 system;
    s32 flakeCount;

    norm = 1.0f < intensity ? 1.0f : intensity;
    norm = norm > lbl_80564858 ? norm : lbl_80564858;
    flakeCount = (s32)(lbl_80564878 * norm);
    system = operatorNew(0xBC, lbl_80349C94);
    if (system != 0) system = (s32)fn_802A5AE8((void *)system, flakeCount, 0);
    gSnowSystem = system;
}
void spawnRainSystem(f32);
#define SpawnRainSystem spawnRainSystem /* creates the "rain system" effect (resource 0x44) */
#define SpawnSnowSystem createSnowSystem /* creates the "snow system" effect (resource 0xBC) */
/* Spawn the rain weather system (mode 1) or the snow weather system (mode 2) at intensity 1.0f; other modes do nothing. */ s32 spawnWeatherSystem(s32 modePtr) {
    /* Select a weather effect from the mode at `modePtr`: 1 spawns the rain
     * system, 2 the snow system; any other value does nothing. */
    s32 mode = *(s32 *)modePtr;

    if (mode == 2) {
        goto special;
    }
    if (mode >= 2) {
        return;
    }
    if (mode < 1) {
        return;
    }
    return ((s32 (*)(f32))SpawnRainSystem)(lbl_8056485C);
special:
    return ((s32 (*)(f32))SpawnSnowSystem)(lbl_8056485C);
}

#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
void fn_802A53B0(void *arg0, s32 arg1) {
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    f32 sp14[3];
    f32 sp8[3];
    register s32 cnt2;
    s32 k;
    u8 *p;
    u8 *item;
    register f32 dot;
    s32 i;
    u8 *base;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 f27;
    f32 f1;
    u8 *entry;
    f32 mag;
    f32 *mat;
    s32 j;
    if ((f32)__fabs((double)((f32 (*)(void))getWeatherDeltaTime)()) <= *(f32 *)(void *)&s_floatEpsilon || !weatherParticleEffect) {
        return;
    }
    base = (u8 *)gRainSystem;
    f27 = lbl_8056487C;
    f1 = -(lbl_8056485C / (f32)mslSqrt(PSVECDotProduct((f32 *)(base + 0x2C), (f32 *)(base + 0x2C))));
    f29 = lbl_80564880;
    f30 = lbl_80564884;
    sp38[0] = *(f32 *)(base + 0x2C) * f1;
    f28 = lbl_80564864;
    sp38[1] = *(f32 *)(base + 0x30) * f1;
    sp38[2] = *(f32 *)(base + 0x34) * f1;
    for (i = 0; i < arg1; i++) {
        item = (u8 *)arg0 + i * 0x10;
        entry = particleEffectEntryPool + (*(s32 *)(item + 4) * 0xC4);
        if (*(f32 *)(item + 8) > f27) {
            continue;
        }
        if (((u8 *)(item + 0xC))[0] == 0) {
            continue;
        }
        if (*(s32 *)(entry + 0xC0) < 1) {
            continue;
        }
        mat = *(f32 **)item;
        j = 0;
        if (*(s32 *)(entry + 0xC0) > 0) {
            p = entry;
            for (; j < *(s32 *)(entry + 0xC0); p += 0x30, j++) {
                f32 tmp;
                VecMtxMult_802A53B0(mat, (f32 *)p, sp2C);
                dot = PSVECDotProduct(sp38, sp2C);
                PSVECCrossProduct((f32 *)(p + 0x18), (f32 *)(p + 0x24), sp14);
                mag = PSVECMag(sp14);
                tmp = f28 * mag;
                if (((s32)(-dot * tmp)) < 1) {
                    continue;
                }
                cnt2 = (s32)(-dot * tmp);
                {
                    f32 t = f29 * dot;
                    f32 *mp;
                    sp20[0] = sp38[0] + sp2C[0] * t;
                    sp20[1] = sp38[1] + sp2C[1] * t;
                    sp20[2] = sp38[2] + sp2C[2] * t;
                    mp = *(f32 **)item;
                    sp20[0] = mp[13] + sp20[0] * f30;
                    sp20[1] = mp[14] + sp20[1] * f30;
                    sp20[2] = mp[15] + sp20[2] * f30;
                }
                cnt2 = randomIntBelow(cnt2) + 1;
                for (k = 0; k < cnt2; k++) {
                    f32 r = randFloatBetween(lbl_80564858, lbl_8056485C);
                    f32 r2 = randFloatBetween(lbl_80564858, lbl_8056485C);
                    f32 *pf = (f32 *)p;
                    sp8[0] = pf[3] + pf[6] * r;
                    sp8[1] = pf[4] + pf[7] * r;
                    sp8[2] = pf[5] + pf[8] * r;
                    sp8[0] += pf[9] * r2;
                    sp8[1] += pf[10] * r2;
                    sp8[2] += pf[11] * r2;
                    VecMtxMult_802A53B0(mat, sp8, sp8);
                    sp8[0] += mat[9];
                    sp8[1] += mat[10];
                    sp8[2] += mat[11];
                    emitEffectEntryFullSpread(weatherParticleEffect, sp8, sp20);
                }
            }
        }
    }
}
}
#pragma cplusplus reset
#pragma pop
extern void *getSceneObjectByIndex(s32);
extern s32 initMistItemFromObject(s32, void *);
extern int strncmp(const char *, const char *, unsigned long);
extern char lbl_8055CBF0;
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" s32 collectMistChildItems(void) {
    /* Collect "spar" child items from each list: allocate/init an entry per match and append its handle to mistItemTable, tracking count in mistItemCount. */
    struct Item {
        virtual const char *name();
        virtual void *child(s32);
    };
    s32 *handleTable;
    Item *listItem;
    s32 listIndex;
    s32 childIndex;
    Item *childItem;
    s32 mistItem;
    s32 itemCount;

    mistItemCount = 0;
    if (getRecordEntryCount() > 1) {
        goto done;
    }
    handleTable = mistItemTable;
    listIndex = 0;
    while ((listItem = (Item *)getSceneObjectByIndex(listIndex)) != 0) {
        childIndex = 0;
        while (listItem->child(childIndex) != 0) {
            childItem = (Item *)listItem->child(childIndex);
            if (strncmp(childItem->name(), &lbl_8055CBF0, 4) == 0) {
                mistItem = operatorNew(0x40, &lbl_8055CBF0);
                if (mistItem != 0) {
                    mistItem = initMistItemFromObject(mistItem, childItem);
                }
                itemCount = mistItemCount;
                handleTable[itemCount] = mistItem;
                mistItemCount = itemCount + 1;
            }
            childIndex++;
        }
        listIndex++;
    }
done:
    ;
}
#pragma cplusplus off
#pragma pop

void *destroyMistItem(void *, s32);
/* Destroys every registered effect object and resets the list count. */
/* Destroy every registered mist item (delete flag 1) and reset the table count; called when weather shuts down. */ s32 destroyAllMistItems(void) {
    s32 *objectSlot = mistItemTable;
    s32 index = 0;
    goto check;
loop:
    destroyMistItem((void *)*objectSlot, 1);
    objectSlot++;
    index++;
check:
    if (index < mistItemCount) goto loop;
    mistItemCount = 0;
}

/* Scatter the particles of every registered mist item. */ void scatterAllMistItems(void) {
    /* Call scatterWeatherParticles for each registered object handle in mistItemTable (count mistItemCount). */
    s32 *objectSlot = mistItemTable;
    s32 index = 0;
    goto check;
loop:
    scatterWeatherParticles(*objectSlot);
    objectSlot++;
    index++;
check:
    if (index < mistItemCount) goto loop;
}

void updateMistItemFog(void *);
/* Calls updateMistItemFog for each registered "spar" object handle in mistItemTable (count mistItemCount). */
/* Update the fog of every registered mist item. */ void updateAllMistItems(void) {
    s32 *objectSlot = mistItemTable;
    s32 index = 0;
    goto check;
loop:
    updateMistItemFog((void *)*objectSlot);
    objectSlot++;
    index++;
check:
    if (index < mistItemCount) goto loop;
}

void drawAllMistItems(void);
s32 drawSnowQuadBillboards(s32);
/* Calls drawSnowQuadBillboards for each registered "spar" object handle in mistItemTable (count mistItemCount). */
/* Draw each registered mist item's snow quad billboards (iterate mistItemTable up to mistItemCount). */ void drawAllMistItems(void) {
    s32 *objectSlot = mistItemTable;
    s32 index = 0;
    goto check;
loop:
    drawSnowQuadBillboards(*objectSlot);
    objectSlot++;
    index++;
check:
    if (index < mistItemCount) goto loop;
}

#pragma scheduling on
void *fn_802A5AE8(void *arg0, s32 arg1, s32 arg2) {
    s32 size = 0xC * arg1;
    s32 buffer = ((s32 (*)(s32, void *, s32, s32))operatorNewArray)(size + 0x10, lbl_80349CA0, arg1, size);
    *(s32 *)arg0 = constructNewArray(buffer, (void *)noopVec3ElementInit, 0, 0xC, arg1);
    *(s32 *)((u8 *)arg0 + 8) = arg1;
    *(s32 *)((u8 *)arg0 + 0xC) = RegisterTextureByName((void *)lbl_8055CBBC, 0);
    *(s32 *)((u8 *)arg0 + 0x10) = RegisterTextureByName((void *)lbl_8055CBB8, 0);
    *(s32 *)((u8 *)arg0 + 0x1C) = arg2;
    initSnowEmitter(arg0);
    return arg0;
}
extern s32 mistItemTable[];
extern s32 mistItemCount;
#pragma push
#pragma scheduling 604
s32 destroySnowSystem(s32 arg0, s32 arg1)
{
  s32 temp;
  s32 t;
  s32 *p = (s32 *)arg0;
  if (arg0 != 0)
  {
    releaseTextureRef(p[4]);
    t = p[3];
    p[4] = -1;
    releaseTextureRef(t);
    temp = p[0];
    p[3] = -1;
    if (temp != 0)
    {
      freeNewArrayBlock(temp - 0x10);
    }
    p[0] = 0;
    if (arg1 > 0)
    {
      fn_80128668((void *)arg0);
    }
  }
  return arg0;
}
#pragma pop
/* Initialize a snow emitter: default depth range (0.5..5.0), lateral spread and cleared
 * motion/offset params, then seed the 8 spawn offsets and generate the first particles. */
void initSnowEmitter(void *emitter) {
    struct SnowEmitter {
        s32 *points;       /* +0x00 particle xyz array */
        s32 count;         /* +0x04 live particle count */
        s32 limit;         /* +0x08 particle capacity */
        s32 textureA;      /* +0x0C */
        s32 textureB;      /* +0x10 */
        f32 offsetX;       /* +0x14 per-particle spawn offset */
        f32 offsetZ;       /* +0x18 */
        s32 viewId;        /* +0x1C */
        f32 spread;        /* +0x20 lateral spread per unit depth */
        f32 depthMin;      /* +0x24 near depth */
        f32 depthMax;      /* +0x28 far depth */
        f32 motion[9];     /* +0x2C..+0x4F wind/curve parameters */
        f32 sizeMin;       /* +0x50 */
        f32 sizeMax;       /* +0x54 */
        f32 tilt;          /* +0x58 */
        f32 spawn[8][3];   /* +0x5C randomised spawn offsets */
    };
    struct SnowEmitter *self = (struct SnowEmitter *)emitter;
    f32 zero = 0.0f;
    f32 depthMax = kDefaultRangeMax;
    f32 depthMin = 0.5f;
    f32 spread = 1.0f;
    self->spread = spread;
    self->depthMin = depthMin;
    self->depthMax = depthMax;
    self->motion[0] = zero;
    self->motion[1] = zero;
    self->motion[2] = zero;
    self->motion[3] = zero;
    self->motion[4] = zero;
    self->motion[5] = zero;
    self->motion[6] = zero;
    self->motion[7] = zero;
    self->motion[8] = zero;
    self->sizeMin = zero;
    self->sizeMax = spread;
    self->tilt = zero;
    self->offsetZ = zero;
    self->offsetX = zero;
    randomizeSpawnPoints(emitter);
    generateParticlePoints(emitter);
}
#pragma opt_propagation reset
extern f32 lbl_8056488C;
extern void *getPlayerDrawListSlot();
extern void setupWeatherParticleFrustum(void *, s32);
extern s32 checkPlayerEntryFlags(s32);
extern f32 PSVECDotProduct(f32 *, f32 *);
extern void fn_802A6470(void *, f32 *, f32 *, f32);
extern void fn_802A6838(void *);
extern void randomizeWeatherParticleOffsets(void *);
extern void generateParticlePoints(void *);
#pragma scheduling invalid_target
void fn_802A5CA4(void *arg0)
{
  f32 out2;
  struct Obj
  {
    u8 pad0[0x1C];
    s32 model;
    u8 pad20[0x0C];
    f32 pos[3];
    f32 axis[3];
    f32 scaled[3];
    f32 base[3];
  };
  struct Work
  {
    f32 input[3];
    f32 cross[3];
    f32 transformed[3];
    s32 pad;
    s32 matrix[12];
  } w;
  struct Obj *obj = (struct Obj *) arg0;
  s32 *source = (s32 *) getPlayerDrawListSlot(obj->model);
  s32 a;
  s32 b;
  b = source[0]; a = source[1]; w.matrix[0] = b; w.matrix[1] = a;
  a = source[2]; b = source[3]; w.matrix[2] = a; w.matrix[3] = b;
  a = source[4]; b = source[5]; w.matrix[4] = a; w.matrix[5] = b;
  a = source[6]; b = source[7]; w.matrix[6] = a; w.matrix[7] = b;
  a = source[8]; w.matrix[8] = a;
  a = source[9]; b = source[10]; w.matrix[9] = a; w.matrix[10] = b;
  a = source[11]; w.matrix[11] = a;
  setupWeatherParticleFrustum(obj, w.matrix[9]);
  {
    f32 y = lbl_80564874;
    f32 x = lbl_80564858;
    f32 z = lbl_80564858;
    f32 *m = (f32 *) w.matrix;
    f32 *temp;
    temp = w.input;
    temp[0] = x; w.input[1] = y; w.input[2] = z;
    if (obj->base == (&w.input[0]))
    {
      f32 xx0 = x * m[0];
      f32 xy1 = m[1] * y;
      f32 xx1 = x * m[3];
      f32 xx2 = x * m[6];
      f32 yy5 = y * m[7];
      f32 s0;
      f32 yy4 = y * m[4];
      f32 s1 = xx1 + yy4;
      f32 s2;
      f32 o0 = (m[2] * z) + (xx0 + xy1);
      f32 o1 = (z * m[5]) + s1;
      f32 o2 = (z * m[8]) + (xx2 + yy5);
      obj->base[0] = o0; obj->base[1] = o1; obj->base[2] = o2;
    }
    else
    {
      obj->base[0] = (w.input[2] * m[2]) + ((w.input[1] * m[1]) + (w.input[0] * m[0]));
      obj->base[1] = (m[5] * w.input[2]) + ((m[4] * w.input[1]) + (m[3] * w.input[0]));
      obj->base[2] = (m[8] * w.input[2]) + ((m[7] * w.input[1]) + (m[6] * w.input[0]));
    }
  }
  {
    f32 b0 = obj->base[0];
    f32 scale = kScalarPoint05;
    obj->scaled[0] = b0 * scale;
    obj->scaled[1] = obj->base[1] * scale;
    obj->scaled[2] = obj->base[2] * scale;
  }
  if (checkPlayerEntryFlags(obj->model) == 0)
  {
    f32 *m = (f32 *) w.matrix;
    w.transformed[0] = obj->pos[0] - m[9];
    w.transformed[1] = obj->pos[1] - m[10];
    w.transformed[2] = obj->pos[2] - m[11];
    {
      f32 x = w.transformed[0];
      f32 y = w.transformed[1];
      f32 z = w.transformed[2];
      f32 out0 = ((x * m[0]) + (y * m[1])) + (m[2] * z);
      f32 out1 = ((x * m[3]) + (y * m[4])) + (m[5] * z);
      out2 = ((y * m[7]) + (x * m[6])) + (z * m[8]);
      w.transformed[0] = out0; w.transformed[1] = out1; w.transformed[2] = out2;
    }
    {
      obj->scaled[0] += (out2 = lbl_8056488C) * w.transformed[0];
      obj->scaled[1] += w.transformed[1] * out2;
      obj->scaled[2] += w.transformed[2] * out2;
    }
    PSVECCrossProduct((f32 *) (&w.matrix[6]), obj->axis, w.cross);
    fn_802A6470(obj, m, w.transformed, PSVECDotProduct((f32 *) (&w.matrix[3]), w.cross));
    fn_802A6838(obj);
    randomizeWeatherParticleOffsets(obj);
  }
  else
  {
    generateParticlePoints(obj);
  }
  obj->pos[0] = ((f32 *) w.matrix)[9]; obj->pos[1] = ((f32 *) w.matrix)[10]; obj->pos[2] = ((f32 *) w.matrix)[11];
  obj->axis[0] = ((f32 *) w.matrix)[6];
  ((struct Obj *) arg0)->axis[1] = ((f32 *) w.matrix)[7];
  ((struct Obj *) arg0)->axis[2] = ((f32 *) w.matrix)[8];
}

#pragma push
#pragma processor 750
#pragma scheduling on
#pragma use_lmw_stmw off
/* Draw the weather overlay when the effect is active: a point-sprite batch for the particles (point size scaled by 1/PSVECMag of the wind vector, clamped to 0xff) with per-point fallback projection if the batch overflows, then a full-screen grid of 64px textured quads (0x6EFFFFFF) offset by the drift floats at +0x14/+0x18. */ void drawWeatherOverlay(void *arg0) {
    Obj802A5FE4 *o = (Obj802A5FE4 *)arg0;
    f32 saved;
    s32 scaled, t;
    f32 one, c888, c884;
    s32 i, j;
    if (o->count >= 1) {
        saved = setFloatStateStub(particleLog2Ten);
        DrawList_beginMode2Draw(o->unkC, DrawList_getCurrentMatrix());
        scaled = (s32)(lbl_80564854 * (lbl_8056485C / (lbl_80564890 * PSVECMag(o->vec))));
        t = scaled & ~(scaled >> 31);
        if (beginPointBatch(o->count, o->vec, kScalarPoint05, (u8)(t < 0xff ? t : 0xff)) != 0) {
            s32 off, k;
            k = 0;
            off = 0;
            while (k < o->count) {
                f32 *e = (f32 *)((char *)o->pts + off);
                addBatchQuad(e, e[0], e[1], e[2]);
                off += 0xC;
                k++;
            }
            endPointBatch();
        }
        DrawList_RestoreNormalMode();
        setFloatStateStub(saved);
        DrawList_setupMode3(o->unk10);
        i = 0;
        while (i < sScreenWidth / 64 + 1) {
            j = 0;
            while (j < sScreenHeight / 64 + 1) {
                s32 h = sScreenHeight;
                ((void (*)(s32, s32, s32, s32, f32, f32, f32, f32, u32))drawTexturedScreenQuad)(
                    i << 6, j << 6,
                    sScreenWidth < ((i + 1) << 6) ? sScreenWidth : ((i + 1) << 6),
                    h < ((j + 1) << 6) ? h : ((j + 1) << 6),
                    o->x14 + (f32)(i * 7) / 3.0f,
                    o->y18 + (f32)(j * 7) / 5.0f,
                    (1.0f + o->x14) + (f32)(i * 7) / 3.0f,
                    (1.0f + o->y18) + (f32)(j * 7) / 5.0f,
                    0x6EFFFFFF);
                j++;
            }
            i++;
        }
        DrawList_endOverlayPass();
    }
}
void randomizeSpawnPoints(void *emitter) {
    /* Initialize 8 XYZ float triplets at offsets 0x5C.. with random values in [-0.1, 0.1]. */
    f32 randomZ;
    f32 randomY;
    s32 point = (s32)emitter;
    s32 i = 0;
    do {
        randomZ = randFloatInRange(0, lbl_80564894, lbl_80564898);
        randomY = randFloatInRange(0, lbl_80564894, lbl_80564898);
        *(f32 *)(point + 0x5C) = randFloatInRange(0, lbl_80564894, lbl_80564898);
        i += 1;
        *(f32 *)(point + 0x60) = randomY;
        *(f32 *)(point + 0x64) = randomZ;
        point += 0xC;
    } while (i < 8);
}
extern double __ieee754_tan(f32);
extern f32 getPlayerProgress(s32);
extern f32 getPlayerNearPlane(s32);
extern f32 getPlayerFarPlane(s32);
extern void getPlayerViewportRect(f32 *, f32 *, s32 *, f32 *, s32);
extern f32 lbl_80564860;
extern f32 lbl_80564890;
extern f32 lbl_80564894;
extern f32 lbl_8056489C;
extern f32 lbl_805648A0;
extern double lbl_80564848;
#pragma optimization_level 4
/** Weather particle emitter frustum setup. From this player's camera config (index at +0x1C) it
 *  stores the spawn-depth range that generateParticlePoints samples: +0x20 = tan(FOV/2), the
 *  lateral spread per unit depth (SnowEmitter::spread), +0x24 = near plane + 0.3
 *  (SnowEmitter::depthMin) and +0x28 = the larger root of the depth quadratic built from both
 *  planes and the viewport width, i.e. the farthest spawn depth (SnowEmitter::depthMax).
 *  cameraZ is unused and kept only for the caller's call shape. */
void setupWeatherParticleFrustum(void *emitter, s32 cameraZ) {
    f32 viewportLeft;
    f32 viewportTop;
    s32 viewportRight;
    f32 viewportBottom;
    f32 halfFov;
    f32 nearPlane;
    f32 farPlane;
    f32 nearFarSum;
    f32 tanHalfFov;
    f32 quadB;
    f32 quadC;
    f32 quadDisc;
    s32 *camConfig = (s32 *)((u8 *)emitter + 0x1C); /* +0x1C: this player's camera-config index */
    f32 quadBSquared;

    halfFov = getPlayerProgress(*camConfig) * 0.5f;
    nearPlane = getPlayerNearPlane(*camConfig);
    farPlane = getPlayerFarPlane(*camConfig);
    getPlayerViewportRect(&viewportLeft, &viewportTop, &viewportRight, &viewportBottom, *camConfig);

    tanHalfFov = (f32)__ieee754_tan(halfFov);
    *((f32 *)((u8 *)emitter + 0x20)) = tanHalfFov;

    quadB = (-0.1f * (nearFarSum = farPlane + nearPlane)) - ((2.0f * farPlane) * nearPlane);
    {
        f32 k = 0.005f; /* near*far scale inside quadC's first term */
        quadC = (nearPlane * (farPlane * k)) -
            ((0.05f * ((f32)viewportRight * (4.0f * nearPlane))) * (farPlane - nearPlane) / (2.0f * tanHalfFov));
    }
    *((f32 *)((u8 *)emitter + 0x24)) = 0.3f + nearPlane;
    quadBSquared = quadB * quadB;
    quadDisc = quadBSquared - ((4.0f * nearFarSum) * quadC);
    *((f32 *)((u8 *)emitter + 0x28)) =
        (f32)(((-quadB) + (f32)mslSqrt(quadDisc)) / (2.0f * nearFarSum));
}
f32 randFloatInRange(s32, f32, f32);
extern f32 lbl_80564894, lbl_80564898;
f32 getWeatherDeltaTime(void);
f32 randFloatBetween(f32, f32);
extern f32 lbl_805648A4, lbl_805648A8;
/* Randomize this weather particle's X/Z offsets (+0x14, +0x18) in [min, max] when the frame delta time is nonzero. */ void randomizeWeatherParticleOffsets(void *self) {
    /* If getWeatherDeltaTime returns non-zero, randomize this object's X/Z offsets (+0x14, +0x18) in [lbl_805648A4, lbl_805648A8]. */
    f32 value = ((f32 (*)(void))getWeatherDeltaTime)();
    f32 abs = (f32)__fabs((double)value);
    if (!(abs <= *(f32 *)(void *)&s_floatEpsilon)) {
        *(f32 *)((u8 *)self + 0x14) = randFloatBetween(lbl_805648A4, lbl_805648A8);
        *(f32 *)((u8 *)self + 0x18) = randFloatBetween(lbl_805648A4, lbl_805648A8);
    }
}

void fn_802A6470(void *arg0, f32 *arg1, f32 *arg2, f32 farg0) {
    typedef struct { f32 x, y, z; } V3;
    V3 v;
    volatile V3 p;
    f32 ratioY, ratioX, scale, d;
    V3 *out;
    int i;

    d = getDisplayAspectScale();
    ratioY = *(f32 *)((u8 *)arg0 + 0x20);
    ratioX = ratioY / d;
    scale = ((f32 (*)(void))getWeatherDeltaTime)();
    getWindVector(&v.x);
    {
        f32 t = lbl_80564898 * scale;
        f32 vx = v.x * t;
        f32 vz = v.z * t;
        f32 vy = v.y * t - lbl_805648AC * scale;
        v.x = vx;
        v.z = vz;
        v.y = vy;
    }
    Mtx33MultVec_802A6470(arg1, &v.x, &v.x);
    {
        f32 t0 = arg2[0] * lbl_805648B0;
        f32 t2 = arg2[2] * lbl_805648B0;
        f32 t1 = arg2[1] * lbl_805648B0;
        v.x += t0;
        v.y += t1;
        v.z += t2;
    }
    out = *(V3 **)arg0;
    for (i = 0; i < *(s32 *)((u8 *)arg0 + 4); i++) {
        f32 x, y, z;
        V3 *in = (V3 *)((u8 *)(*(V3 **)arg0) + i * 0xC);
        u8 *rec = (u8 *)arg0 + (i % 8) * 0xC;
        z = in->z + v.z + *(f32 *)(rec + 0x64) * scale;
        x = in->x + v.x + *(f32 *)(rec + 0x5C) * scale;
        y = in->y + v.y + *(f32 *)(rec + 0x60) * scale;
        x += farg0 * z;
        p.z = z;
        p.y = y;
        p.x = x;
        if (z > *(f32 *)((u8 *)arg0 + 0x24) && z < *(f32 *)((u8 *)arg0 + 0x28)) {
            f32 a = z * ratioX;
            if (x * x < a * a) {
                f32 b = z * ratioY;
                if (y * y < b * b) {
                    out->x = x;
                    out->y = y;
                    out->z = z;
                    out += 1;
                }
            }
        }
    }
    *(s32 *)((u8 *)arg0 + 4) = out - *(V3 **)arg0;
}

#pragma scheduling push
#pragma scheduling on
#pragma dont_inline on
void appendParticlePoint(void *arg0, f32 *arg1) {
    s32 i = *(s32 *)((u8 *)arg0 + 4);
    f32 *base = *(f32 **)arg0;
    f32 z;
    f32 y;
    f32 x;
    x = arg1[0];
    y = arg1[1];
    z = arg1[2];
    base[i * 3] = x;
    base += i * 3;
    base[1] = y;
    base[2] = z;
    *(s32 *)((u8 *)arg0 + 4) += 1;
}
#pragma push
#pragma processor 750
/* Fill the emitter's particle-point array: each point gets a depth in [min@+0x24, max@+0x28) and two lateral offsets in +/- spread*depth. */ void generateParticlePoints(void *emitter) {
    f32 values[3];
    f32 depth;
    f32 spreadDepth;
    f32 lateral0;
    f32 lateral1;

    /* Fill entries [count@+4, limit@+8) with random 3-float samples derived from ranges at +0x20/+0x24/+0x28. */
    *(s32 *)((u8 *)emitter + 4) = 0;
    while (*(s32 *)((u8 *)emitter + 4) < *(s32 *)((u8 *)emitter + 8)) {
        depth = randFloatBetween(*(f32 *)((u8 *)emitter + 0x24), *(f32 *)((u8 *)emitter + 0x28));
        spreadDepth = *(f32 *)((u8 *)emitter + 0x20) * depth;
        lateral0 = randFloatBetween(-spreadDepth, spreadDepth);
        lateral1 = randFloatBetween(-spreadDepth, spreadDepth);
        values[0] = lateral0;
        values[1] = lateral1;
        values[2] = depth;
        appendParticlePoint(emitter, values);
    }
}

extern float getDisplayAspectScale(void);
extern void appendParticlePoint(void *, float *);
extern double __fabs(double);
extern float lbl_80564850, lbl_80564858, lbl_8056485C;
void fn_802A6838(void *arg0) {
    unsigned char *p = (unsigned char *)arg0;
    float samples[2];
    float values[3];
    float divisor;
    float dt;
    float speed;
    float scale;
    float one;
    float curve;
    float product;
    double absX;
    double absY;
    float ax;
    float ay;
    float rx;
    float ry;
    float end;
    float start;
    float next;

    divisor = getDisplayAspectScale();
    dt = *(float *)(p + 0x20);
    speed = dt / divisor;
    scale = lbl_80564850;
    one = lbl_8056485C;
    while (*(int *)(p + 4) < *(int *)(p + 8)) {
        curve = randFloatBetween(lbl_80564858, lbl_8056485C);
        product = scale * curve;
        {
            float factor = scale - product;
            samples[1] = *(float *)(p + 0x54) * factor;
            samples[0] = *(float *)(p + 0x50) * factor;
        }
        absX = __fabs((double)samples[0]);
        absY = __fabs((double)samples[1]);
        ay = one - (float)absY;
        ax = one - (float)absX;
        rx = randFloatBetween(-ax, ax);
        ry = randFloatBetween(-ay, ay);
        end = *(float *)(p + 0x28);
        start = *(float *)(p + 0x24);
        next = start + curve * (end - start);
        values[2] = next;
        values[1] = dt * next * (samples[1] + ry);
        values[0] = speed * next * (samples[0] + rx);
        appendParticlePoint(arg0, values);
    }
}

#pragma scheduling invalid_target
extern s32 operatorNewArray(s32, void *);
#pragma scheduling on
s32 fn_802A6944(s32 arg0, s32 arg1, s32 arg2) {
    s32 *object = (s32 *)arg0;

    object[0] = constructNewArray(
        ((s32 (*)(s32, void *, s32, s32))operatorNewArray)(arg1 * 0xC + 0x10, lbl_80349CAC, arg1, arg1 * 0xC),
        (void *)noopVec3ElementInit,
        0,
        0xC,
        arg1);
    object[2] = arg1;
    object[3] = RegisterTextureByName((void *)lbl_8055CBC0, 0);
    object[4] = arg2;
    initRainEmitter(object);
    return arg0;
}
/* Destroying-destructor for the rain system: release its texture ref, free its owned buffer, and optionally delete the object */ void *destroyRainSystem(void *self, s32 deleteFlag) {
    /* Destroying destructor: release the texture handle at +0xC, free the owned
     * buffer at +0 (allocated with a 0x10-byte header), and optionally delete the object. */
    s32 buffer;
    if (self != 0) {
        releaseTextureRef(((s32 *)self)[3]);
        buffer = *(s32 *)self;
        if (buffer != 0) freeNewArrayBlock(buffer - 0x10);
        if (deleteFlag > 0) fn_80128668(self);
    }
    return self;
}

extern f32 lbl_80564850;
extern f32 lbl_80564858;
extern f32 lbl_8056485C;
extern f32 kDefaultRangeMax;
s32 generateEffectSamples(void *, f32, f32, f32);
#pragma scheduling off
/* Initialize the rain system: write the random-sample config (spread=1.0, primary range [0.5, kDefaultRangeMax], zero defaults) then generate the rain particles. */ s32 initRainEmitter(s32 *rainSystem) {
    f32 zero = lbl_80564858;
    f32 unit = lbl_8056485C;
    f32 half = lbl_80564850;
    f32 rangeMax = kDefaultRangeMax;
    f32 *config = (f32 *)rainSystem;
    /* Set up an effect's random-sample config (scale, primary range and
     * defaults) and generate its entries. */
    config[5] = unit;
    config[6] = half;
    config[7] = rangeMax;
    config[8] = zero;
    config[9] = zero;
    config[10] = zero;
    config[14] = zero;
    config[15] = unit;
    config[16] = zero;
    return generateEffectSamples(rainSystem, rangeMax, half, unit);
}
#pragma scheduling on
extern f32 lbl_805648A4;
#pragma scheduling invalid_target
void fn_802A6A7C(void *arg0)
{
    f32 dx;
  struct Obj
  {
    u8 pad0[0x10];
    u32 model;
    u8 pad14[0xC];
    f32 pos[3];
    f32 vel[3];
    f32 axis[3];
  } *obj = (struct Obj *) arg0;
  f32 *m = (f32 *) getPlayerDrawListSlot(((struct Obj *) arg0)->model);
  f32 disp[3];
  f32 in[3];
  long pad;
  f32 dy;
  f32 dz;
  updateRainDepthRange(obj);
  {
    f32 x = lbl_80564858;
    f32 y = lbl_8056485C;
    in[0] = x; in[1] = y; in[2] = x;
    if ((obj->axis == (&in[0])) != 0)
    {
      f32 m1 = m[1];
      f32 m0 = (0, m[0]);
      f32 m3 = m[3];
      f32 m4 = m[4];
      f32 m6 = m[6];
      f32 m5 = m[5];
      f32 m7 = m[7];
      f32 m8 = m[8];
      f32 m2 = m[2];
      obj->axis[0] = (x * m2) + ((x * m0) + (y * m1));
      obj->axis[1] = (x * m5) + ((x * m3) + (y * m4));
      obj->axis[2] = ((0, x * m8)) + ((x * m6) + (y * m7));
    }
    else
    {
      obj->axis[0] = (in[2] * m[2]) + ((in[1] * m[1]) + (in[0] * m[0]));
      {
        f32 m3, m4;
        m4 = m[4];
        m3 = m[3];
        obj->axis[1] = (in[2] * m[5]) + ((in[0] * m3) + (in[1] * m4));
      }
      {
        f32 m6, m7;
        m7 = m[7];
        m6 = m[6];
        obj->axis[2] = (in[2] * m[8]) + ((in[0] * m6) + (in[1] * m7));
      }
    }
  }
  if (!checkPlayerEntryFlags(obj->model))
  {
    f32 s;
    dx = obj->pos[0] - m[9];
    disp[0] = dx;
    dy = obj->pos[1] - m[10];
    disp[1] = dy;
    dz = obj->pos[2] - m[11];
    disp[2] = dz;
    {
      f32 m1 = m[1];
      f32 m0 = m[0];
      f32 m4 = m[4];
      f32 m7 = m[7];
      f32 m3 = m[3];
      f32 m2 = m[2];
      f32 m5 = m[5];
      f32 m6 = m[6];
      f32 m8 = m[8];
      f32 o0 = (dz * m2) + ((dx * m0) + (dy * m1));
      f32 o1 = (dz * m5) + ((dx * m3) + (dy * m4));
      f32 o2 = (dz * m8) + ((dx * m6) + (dy * m7));
      disp[0] = o0; disp[1] = o1; disp[2] = o2;
    }
    s = lbl_805648A4;
    obj->vel[0] = obj->axis[0] + (disp[0] * s);
    obj->vel[1] = obj->axis[1] + (disp[1] * s);
    obj->vel[2] = obj->axis[2] + (disp[2] * s);
    s = lbl_805648B0 * (lbl_8056485C / ((f32) mslSqrt(PSVECDotProduct(obj->vel, obj->vel))));
    obj->vel[0] = obj->vel[0] * s;
    obj->vel[1] = obj->vel[1] * s;
    obj->vel[2] = obj->vel[2] * s;
    fn_802A6F70(obj, disp);
    generateFrustumEffectSamples(obj);
  }
  else
  {
    f32 ax0 = obj->axis[0];
    f32 s = lbl_805648B0;
    obj->vel[0] = ax0 * s;
    obj->vel[1] = obj->axis[1] * s;
    obj->vel[2] = obj->axis[2] * s;
    ((s32 (*)(void *))generateEffectSamples)(obj);
  }
  obj->pos[0] = m[9];
  do
  {
    obj->pos[1] = m[10];
  }
  while (0);
  obj->pos[2] = m[11];
}
extern float particleLog2Two;
extern float lbl_805648B4;
extern float setFloatStateStub(float);
extern int DrawList_getCurrentMatrix(void);
extern void DrawList_beginMode2Draw(int, int);
extern int beginPointBatch(int, void *, float, int);
extern void addBatchQuad(void *, float, float, float);
extern void endPointBatch(void);
extern void DrawList_RestoreNormalMode(void);
#pragma push
#pragma processor 750
/* Draw the rain weather effect: with at least one drop, apply the system's mode-2
 * draw record, emit one point-sprite quad per drop into a point batch centered on
 * the system's vec, then flush the batch and restore the normal draw mode. */
void drawRainParticles(void *system) {
    RainSystem *rain = (RainSystem *)system;
    f32 savedLodBias;
    if (rain->count >= 1) {
        savedLodBias = setFloatStateStub(particleLog2Two);
        DrawList_beginMode2Draw(rain->texHandle, DrawList_getCurrentMatrix());
        if (beginPointBatch(rain->count, rain->vec, lbl_805648B4, 0xFF) != 0) {
            s32 offset;
            s32 i;
            i = 0;
            offset = 0;
            while (i < rain->count) {
                f32 *position = (f32 *)((char *)rain->pts + offset);
                addBatchQuad(position, position[0], position[1], position[2]);
                offset += 0xC;
                i++;
            }
            endPointBatch();
        }
        DrawList_RestoreNormalMode();
        setFloatStateStub(savedLodBias);
    }
}

extern float lbl_80564850, lbl_8056485C, lbl_80564860, lbl_80564890, lbl_805648B4, lbl_805648B8, lbl_805648BC;
#pragma push
#pragma optimization_level 4
#pragma processor 750
/** Fill a rain drop's camera-derived depth fields: +0x14 spread = tan(fov/2),
 *  +0x18 depthMin = near plane + 1 (nearest drop), +0x1C depthMax = the larger
 *  root of a quadratic in the per-player near/far planes, viewport right edge and
 *  fov, so the drops generated around the player stay inside the frustum. */
void updateRainDepthRange(void *rain) {
    f32 viewLeft;
    f32 viewTop;
    s32 viewRight;
    f32 viewBottom;
    f32 halfFov;
    f32 nearPlane;
    f32 farPlane;
    f32 nearFarSum;
    f32 tanHalfFov;
    f32 quadB;
    f32 quadC;
    f32 discriminant;
    RainDepthObj *drop = (RainDepthObj *)rain;
    s32 *playerId = &drop->playerId;
    f32 bSquared;

    halfFov = getPlayerProgress(*playerId) * 0.5f;
    nearPlane = getPlayerNearPlane(*playerId);
    farPlane = getPlayerFarPlane(*playerId);
    getPlayerViewportRect(&viewLeft, &viewTop, &viewRight, &viewBottom, *playerId);

    tanHalfFov = (f32)__ieee754_tan(halfFov);
    drop->tanHalfFov = tanHalfFov;

    /* quadratic a*x^2 + b*x + c whose larger root is the far drop depth */
    quadB = (-0.5f * (nearFarSum = farPlane + nearPlane)) - ((2.0f * farPlane) * nearPlane);
    quadC = (nearPlane * (farPlane / 8.0f)) -
        ((0.015f * ((f32)viewRight * (4.0f * nearPlane))) * (farPlane - nearPlane) / (2.0f * tanHalfFov));
    drop->dropNear = 1.0f + nearPlane;
    bSquared = quadB * quadB;
    discriminant = bSquared - ((4.0f * nearFarSum) * quadC);
    drop->dropFar =
        (f32)(((-quadB) + (f32)mslSqrt(discriminant)) / (2.0f * nearFarSum));
}
#pragma pop
extern f32 getWeatherDeltaTime(void);
extern f32 getDisplayAspectScale(void);
extern f32 lbl_805648B0;
extern f32 lbl_805648C0;
#pragma push
#pragma processor 750
void fn_802A6F70(void *arg0, void *arg1) {
    V3A70E4 offsetVec;
    V3A70E4 pointVec;
    f32 divisor;
    f32 dt;
    f32 speed;
    f32 scale;
    f32 xVelocity;
    f32 yVelocity;
    f32 zVelocity;
    f32 xBase;
    f32 yBase;
    f32 zBase;
    f32 radiusBase;
    u8 *out;
    s32 offset;
    s32 count;
    divisor = getDisplayAspectScale();
    dt = *(f32 *)((u8 *)arg0 + 0x14);
    speed = dt / divisor;
    scale = lbl_805648C0 * getWeatherDeltaTime();
    offsetVec.x = *(f32 *)((u8 *)arg1 + 0) + *(f32 *)((u8 *)arg0 + 0x38) * scale;
    offsetVec.y = *(f32 *)((u8 *)arg1 + 4) + *(f32 *)((u8 *)arg0 + 0x3C) * scale;
    offsetVec.z = *(f32 *)((u8 *)arg1 + 8) + *(f32 *)((u8 *)arg0 + 0x40) * scale;
    out = *(u8 **)arg0;
    radiusBase = lbl_805648B0;
    for (count = 0, offset = 0; count < *(s32 *)((u8 *)arg0 + 4); count++) {
        V3A70E4 *pointBase = (V3A70E4 *)(*(u8 **)arg0 + offset);
        pointVec.x = pointBase->x + offsetVec.x;
        pointVec.y = pointBase->y + offsetVec.y;
        pointVec.z = pointBase->z + offsetVec.z;
        if (pointVec.z > *(f32 *)((u8 *)arg0 + 0x18) &&
            pointVec.z < *(f32 *)((u8 *)arg0 + 0x1C) &&
            pointVec.x * pointVec.x < (radiusBase + pointVec.z * speed) *
                (radiusBase + pointVec.z * speed) &&
            pointVec.y * pointVec.y < (radiusBase + pointVec.z * dt) *
                (radiusBase + pointVec.z * dt)) {
            *(f32 *)(out + 0) = pointVec.x;
            *(f32 *)(out + 4) = pointVec.y;
            *(f32 *)(out + 8) = pointVec.z;
            out += 0xC;
        }
        offset += 0xC;
    }
    *(s32 *)((u8 *)arg0 + 4) =
        ((s32)(out - *(u8 **)arg0)) / 12;
}
#pragma pop
/* Fill the object's entries while count (+4) < limit (+8): each gets a primary value in [range@+0x18, +0x1C], two lateral offsets in +/- spread(+0x14)*primary, and a count back. */ s32 generateEffectSamples(void *object, f32 unused1, f32 unused2, f32 unused3) {
    /* Fill object entries while count (+4) < limit (+8): pick a random primary
       value in [field18, field1C] via randFloatBetween, scale by +0x14, then build a
       3-float vector {rand(-scaled,scaled), rand(-scaled,scaled), primary} and
       pass it to appendSampleVector; returns final count (+4). arg1/arg2/arg3 unused. */
    f32 values[3];
    f32 primary;
    f32 spreadPrimary;
    f32 lateral0;
    f32 lateral1;
    *(s32 *)((u8 *)object + 4) = 0;
    while (*(s32 *)((u8 *)object + 4) < *(s32 *)((u8 *)object + 8)) {
        primary = randFloatBetween(*(f32 *)((u8 *)object + 0x18), *(f32 *)((u8 *)object + 0x1C));
        spreadPrimary = *(f32 *)((u8 *)object + 0x14) * primary;
        lateral0 = randFloatBetween(-spreadPrimary, spreadPrimary);
        lateral1 = randFloatBetween(-spreadPrimary, spreadPrimary);
        values[0] = lateral0;
        values[1] = lateral1;
        values[2] = primary;
        appendSampleVector(object, values);
    }
    return *(s32 *)((u8 *)object + 4);
}

extern f32 lbl_80564850, lbl_80564858, lbl_8056485C, lbl_805648C4;
f32 getDisplayAspectScale(void);
void appendSampleVector(void *, f32 *);
#pragma scheduling invalid_target
/* Refill a weather effect's sample buffer up to its limit (+0x08): while count
 * (+0x04) < limit, append one {x, y, depth} vector per drop. The depth is lerped
 * over the effect's depth range (+0x18..+0x1C), and the lateral terms are the
 * depth times the effect's tan(fov/2) (+0x14, divided by the display aspect for
 * x) times a random fraction. Which profile shapes the spread depends on the
 * effect's vertical velocity (+0x34): a falling or level effect stays inside an
 * oval around the +0x38/+0x3C offset direction, a rising one bends the depth
 * distribution. */
void generateFrustumEffectSamples(void *effect)
{
  volatile u8 *bytes = (volatile u8 *) effect;
  f32 aspectScale;
  f32 tanHalfFov;
  f32 velZ;
  f32 horizScale;
  f32 halfSpread;
  f32 one;
  f32 curve;
  f32 halfScaled;
  f32 dirFactor;
  f32 dirX;
  f32 dirY;
  f32 limitX;
  f32 dirYRaw;
  f32 absY;
  f32 limitY;
  volatile f32 savedY;
  volatile f32 savedX;
  f32 randX;
  f32 randY;
  f32 depthMax;
  f32 depth;
  f32 scaled;
  aspectScale = getDisplayAspectScale();
  tanHalfFov = *((volatile f32 *) (bytes + 0x14));
  velZ = *((volatile f32 *) (bytes + 0x34));
  horizScale = tanHalfFov / aspectScale;
  if (velZ >= EFFECT_MIN_FALL_VELOCITY)
  {
    halfSpread = lbl_80564850;
    one = lbl_8056485C;
    while (((*((volatile s32 *) (bytes + 4))) ^ 0) < (*((volatile s32 *) (bytes + 8))))
    {
      f32 t = randFloatBetween(lbl_80564858, lbl_8056485C);
      scaled = halfSpread * t;
      halfScaled = scaled;
      dirFactor = halfSpread - halfScaled;
      dirX = (*((volatile f32 *) (bytes + 0x38))) * dirFactor;
      dirYRaw = *((volatile f32 *) (bytes + 0x3C));
      dirY = dirYRaw * dirFactor;
      {
        double dx = __fabs((double) dirX);
        double dy = __fabs((double) dirY);
        savedX = dirX;
        savedY = dirY;
        limitX = (f32) dx;
        absY = (f32) dy;
      }
      limitX = one - limitX;
      limitY = one - absY;
      randX = randFloatBetween(-limitX, limitX);
      randY = randFloatBetween(-limitY, limitY);
      depthMax = (depthMax = *((volatile f32 *) (bytes + 0x1C)));
      {
        volatile f32 *new_var = (volatile f32 *) (bytes + 0x18);
        f32 depthMin = *new_var;
        f32 vec[3];
        depth = depthMin + (t * (depthMax - depthMin));
        vec[2] = depth;
        vec[1] = (tanHalfFov * depth) * (savedY + randY);
        vec[0] = (horizScale * depth) * (savedX + randX);
        appendSampleVector(effect, vec);
      }
    }

  }
  else
  {
    while ((*((volatile s32 *) (bytes + 4))) < (*((volatile s32 *) (bytes + 8))))
    {
      curve = randFloatBetween(lbl_80564858, lbl_8056485C);
      {
        f32 curveField = *((volatile f32 *) (bytes + 0x34));
        f32 curveSquared = curve * curve;
        f32 curveStrength = -curveField;
        f32 depthMin;
        f32 depthMaxLocal;
        f32 bend = (curveSquared - curve) * curveStrength;
        f32 depthOffset;
        f32 vec[3];
        f32 depthLocal;
        depthMaxLocal = *((f32 *) ((u8 *) effect + 0x1C));
        depthMin = *((f32 *) ((u8 *) effect + 0x18));
        depthOffset = (curve + bend) * (depthMaxLocal - depthMin);
        depthLocal = depthMin + depthOffset;
        randX = randFloatBetween(-depthLocal, depthLocal);
        randY = randFloatBetween(-depthLocal, depthLocal);
        vec[2] = depthLocal;
        vec[0] = horizScale * randX;
        vec[1] = tanHalfFov * randY;
        appendSampleVector(effect, vec);
      }
    }

  }
}
#pragma scheduling on
extern char lbl_80349CB8[];
extern char lbl_80349CC8[];
extern char lbl_8055CBF8, lbl_8055CBFC, lbl_8055CC04, lbl_8055CC0C, lbl_8055CC10, lbl_8055CC14, lbl_8055CC18, lbl_8055CC20, lbl_8055CC28;
extern double mslLog2(float);
extern s32 snapPointToGround(void *);
#pragma push
#pragma processor gekko
#pragma scheduling on
#pragma dont_inline reset
#pragma cplusplus on
extern "C" s32 initMistItemFromObject(s32 arg0, void *arg1) {
#pragma scheduling 603
    struct Vec3 {
        float x, y, z;
    };
    struct Dummy {
        virtual const char *v0();
        virtual void v1();
        virtual void v2();
        virtual void *v3(const char *);
        virtual void v4();
        virtual s32 v5(const char *);
        virtual void v6();
        virtual float v7(const char *);
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual Vec3 get(const char *);
    };
    Dummy *obj = (Dummy *)arg1;
    s32 count = obj->v5(&lbl_8055CBF8);
    s32 size = count * 0xC;
    *(s32 *)(arg0 + 4) = count;
    {
        s32 buffer = ((s32 (*)(s32, void *, s32))operatorNewArray)(size + 0x10, lbl_80349CB8, size);
        *(s32 *)arg0 = constructNewArray(buffer, (void *)noopVec3ElementInit, 0, 0xC, count);
    }
    *(f32 *)(arg0 + 8) = obj->v7(&lbl_8055CBFC);
    {
        const Vec3 &v = obj->get(&lbl_8055CC04);
        *(f32 *)(arg0 + 0xC) = v.x;
        *(f32 *)(arg0 + 0x10) = v.y;
        *(f32 *)(arg0 + 0x14) = v.z;
    }
    *(f32 *)(arg0 + 0x18) = obj->v7(&lbl_8055CC0C);
    *(f32 *)(arg0 + 0x1C) = obj->v7(&lbl_8055CC10);
    {
        const Vec3 &v = obj->get(&lbl_8055CC14);
        *(f32 *)(arg0 + 0x20) = v.x;
        *(f32 *)(arg0 + 0x24) = v.y;
        *(f32 *)(arg0 + 0x28) = v.z;
    }
    s32 tex = RegisterTextureByName(obj->v3(&lbl_8055CC18), 0);
    f32 inv = 0.5f;
    inv /= *(f32 *)(arg0 + 8);
    *(s32 *)(arg0 + 0x2C) = tex;
    *(f32 *)(arg0 + 0x30) = (f32)mslLog2(inv);
    {
        const Vec3 &c = obj->get(&lbl_8055CC20);
        s32 t0, t1, t2;
        u8 r, g, b;
        t0 = (s32)c.z;
        t0 = t0 > 0 ? t0 : 0;
        r = t0 < 0xFF ? t0 : 0xFF;
        t1 = (s32)c.y;
        t1 = t1 > 0 ? t1 : 0;
        g = t1 < 0xFF ? t1 : 0xFF;
        t2 = (s32)c.x;
        t2 = t2 > 0 ? t2 : 0;
        b = t2 < 0xFF ? t2 : 0xFF;
        *(s32 *)(arg0 + 0x34) = r | ((g << 8) | ((b << 16) | 0xFF000000));
    }
    *(f32 *)(arg0 + 0x38) = obj->v7(&lbl_8055CC28);
    if (snapPointToGround((void *)(arg0 + 0xC)) == 0) {
        Abend_Panic(lbl_80349CC8, obj->v0());
    }
    return arg0;
}
#pragma pop

#pragma scheduling on
extern float randFloatBetween(float, float);
extern void appendSampleVector(void *, float *);
extern s32 releaseTextureRef(s32);
extern s32 freeNewArrayBlock(s32);
extern s32 fn_80128668(void *);
/* Destructor-like cleanup: release texture ref at +0x2C, free array block at *obj-0x10 if set, and free object if doDelete > 0. */
/* Destroying-destructor for a mist item: release its texture ref, free its owned buffer, and optionally delete the object */ void *destroyMistItem(void *self, s32 deleteFlag) {
    s32 buffer;
    if (self != 0) {
        releaseTextureRef(*(s32 *)((u8 *)self + 0x2C));
        buffer = *(s32 *)self;
        if (buffer != 0) freeNewArrayBlock(buffer - 0x10);
        if (deleteFlag > 0) fn_80128668(self);
    }
    return self;
}

extern f32 lbl_80564858, lbl_805648C8;
#pragma push
#pragma scheduling 603
/* Scatter all particles of one weather effect: randomize each point's position
 * inside the system's box (x/z within 0.7 * radius of the center, y from the
 * center up by unk1C) and reset the effect's timer at +0x3C. */
void scatterWeatherParticles(s32 system)
{
  Obj802A775C *obj = (Obj802A775C *) system;
  f32 amplitude = 0.7f;
  s32 offset = 0;
  s32 i = 0;
  while (i < obj->count)
  {
    f32 angle;
    f32 y;
    f32 z;
    f32 x;
    u32 addr;
    f32 rx;
    angle = obj->radius;
    z = obj->posZ + randFloatBetween(amplitude * (-angle), amplitude * angle);
    y = obj->posY + randFloatBetween(0.0f, obj->unk1C);
    rx = randFloatBetween(amplitude * (-obj->radius), amplitude * obj->radius);
    x = obj->posX + rx;
    addr = (u32) obj->points + offset;
    i++;
    offset += 0xC;
    *(f32 *) (addr + 0) = x;
    *(f32 *) (addr + 4) = y;
    *(f32 *) (addr + 8) = z;
  }

  obj->unk3C = 0.0f;
}
extern f32 PSVECSquareDistance(const void *, const void *);
extern double mslSqrt(double);
extern void *getPlayerDrawListSlot(s32);
extern f32 lbl_805648CC;
extern f32 lbl_805648D0;
extern f32 lbl_805648D4;
#pragma optimization_level 4
/* Animate one registered mist item: while the camera is outside the item's
 * radius (+0x18) every particle drifts along the item's direction (+0x2C..+0x34)
 * by the frame delta, respawning particles that leave the radius at a random
 * point on the disc; then fade the item in/out by the camera distance, recolor it
 * when the new alpha differs from the stored one and store the alpha (+0x3C). */
void updateMistItemFog(void *mistItem)
{
  Obj802A775C *obj = (Obj802A775C *) mistItem;
  s32 offset;
  s32 i;
  Vec2_802A775C sp10;
  Vec2_802A775C sp8;
  f32 sp18[3];
  float dirZSquared;
  f32 fade;
  f32 distSq;
  f32 one;
  Obj802A775C *item;
  void *cam;
  f32 radiusSquared;
  cam = ((u8 *) getPlayerDrawListSlot(0)) + 0x24;
  distSq = PSVECSquareDistance(cam, &obj->posX);
  radiusSquared = obj->radius * obj->radius;
  if (distSq > radiusSquared)
  {
    f32 t;
    f32 xx;
    f32 z;
    f32 y;
    f32 x;
    f32 tx;
    f32 ty;
    f32 zz;
    f32 tz;
    f32 sum;
    f32 len;
    f32 inv;
    f32 negRadius;
    f32 ratio;
    f32 x_tmp;
    f32 z_tmp;
    t = getWeatherDeltaTime();
    x = obj->dirX;
    z = obj->dirZ;
    y = obj->dirY;
    xx = x * x;
    sp10.x = x;
    tx = x * t;
    ty = y * t;
    zz = (dirZSquared = z * z);
    sp10.z = z;
    tz = z * t;
    sum = xx + zz;
    sp18[0] = tx;
    sp18[1] = ty;
    sp18[2] = tz;
    len = (f32) mslSqrt(sum);
    one = lbl_8056485C;
    negRadius = -obj->radius;
    ratio = one / len;
    inv = negRadius * ratio;
    i = 0;
    sp10.x *= inv;
    offset = 0;
    sp10.z *= inv;
    sp8.d = sp10.d;
    x_tmp = sp8.x;
    z_tmp = sp8.z;
    sp8.x = z_tmp;
    sp8.z = -x_tmp;
    while (i < obj->count)
    {
      f32 *pt = (f32 *) (((u8 *) obj->points) + offset);
      if (PSVECSquareDistance(pt, &obj->posX) < (obj->radius * obj->radius))
      {
        pt[0] = pt[0] + sp18[0];
        pt[1] = pt[1] + sp18[1];
        pt[2] = pt[2] + sp18[2];
      }
      else
      {
        f32 posX;
        f32 sr;
        f32 posY;
        f32 r;
        f32 sp8_z;
        f32 ptz;
        f32 rr;
        f32 f28;
        f32 ry;
        f32 ptx;
        f32 pty;
        r = randFloatBetween(lbl_805648CC, lbl_805648D0);
        sp8_z = sp8.z;
        rr = r * r;
        f28 = (one * 1.0f) - rr;
        ptz = (0, (obj->posZ + (sp8_z * r)) + (sp10.z * f28));
        if (1)
        {
        }
        ry = randFloatBetween(lbl_80564858, obj->unk1C);
        sr = sp8.x * r;
        posX = obj->posX;
        rr = posX + sr;
        ;
        posY = obj->posY;
        pty = posY + ry;
        pt[0] = rr + (sp10.x * f28);
        pt[1] = pty;
        pt[2] = ptz;
      }
      offset += 0xC;
      i++;
    }

    fade = lbl_80564858;
  }
  else
  {
    fade = obj->unk38 * (lbl_8056485C - (((f32) mslSqrt(distSq)) / obj->radius));
  }
  if (((u32)(*(f32 *)&s_floatEpsilon >= (f32) __fabs(fade))) != ((u32)(*(f32 *)&s_floatEpsilon >= (f32) __fabs(obj->unk3C))))
  {
    item = obj;
    setModelColor(item->unk34);
  }
  setViewScaleRange(lbl_80564850, lbl_805648D4, fade);
  obj->unk3C = fade;
}
s32 drawSnowQuadBillboards(s32 arg0)
{
  typedef struct SnowEmitter
  {
    u8 *points;       /* 0x00: particle positions, XYZ float triplets */
    s32 pointCount;   /* 0x04 */
    f32 scale;        /* 0x08 */
    f32 pos[3];       /* 0x0C: world position */
    f32 radius;       /* 0x18 */
    u8 unk1C[4];      /* 0x1C */
    f32 spread;       /* 0x20 */
    f32 depthMin;     /* 0x24 */
    f32 depthMax;     /* 0x28 */
    s32 drawState;    /* 0x2C */
    f32 rate;         /* 0x30 */
  } SnowEmitter;
  SnowEmitter *emitter = (SnowEmitter *) arg0;
  f32 pointScaleFactor;
  f32 savedRate;
  f32 alphaFalloff;
  f32 cameraDistance;
  f32 radius;
  f32 radiusScale;
  f32 fadeDistance;
  f32 scaledAlpha;
  f32 radiusSquared;
  s32 alphaRaw;
  s32 clampedAlpha;
  s32 alpha;
  s32 pointOffset;
  s32 pointIndex;
  /* Fade a snow emitter's billboards out with camera distance and draw one alpha-faded quad per particle point. */
  cameraDistance = PSQUATMultiply(((u8 *) DrawList_getCurrentMatrix()) + 0x24, emitter->pos);
  radiusScale = lbl_80564850;
  alpha = 0xFF;
  radius = emitter->radius;
  fadeDistance = cameraDistance - (radiusScale * radius);
  scaledAlpha = lbl_805648D8 * (lbl_80564854 * fadeDistance);
  alphaRaw = (s32) scaledAlpha;
  clampedAlpha = alphaRaw & (((-alphaRaw) & (~alphaRaw)) >> 31);
  if (clampedAlpha < 0xFF)
  {
    alpha = clampedAlpha;
  }
  if (alpha > 0)
  {
    do
    {
      savedRate = setFloatStateStub(emitter->rate);
    }
    while (0);
    DrawList_ResetAndBeginMode2(emitter->drawState);
    if (beginParticleMeshPass(emitter->pointCount) != 0)
    {
      radius = emitter->radius;
      radiusSquared = radius * radius;
      alphaFalloff = ((f32) alpha) / radiusSquared;
      pointIndex = 0;
      pointOffset = 0;
      goto check;
      loop:
      {
        u8 *point = emitter->points + pointOffset;
        f32 pointDistSq = PSVECSquareDistance(point, emitter->pos);
        f32 pointScale = 0.5f * emitter->scale;
        f32 pointX = *((f32 *) (point + 0));
        f32 pointY = *((f32 *) (point + 4));
        f32 pointZ = *((f32 *) (point + 8));
        alphaRaw = (s32) (((f32) alpha) - ((0, alphaFalloff * pointDistSq)));
        clampedAlpha = alphaRaw & (((-alphaRaw) & (~alphaRaw)) >> 31);
        if (clampedAlpha < alpha)
        {
          alphaRaw = clampedAlpha;
        }
        else
        {
          alphaRaw = alpha;
        }
        drawBillboardParticle((void *) ((alphaRaw << 24) | 0x00FFFFFF), pointIndex, pointScale, pointX, pointY, pointZ);
        pointOffset += 0xC;
        pointIndex++;
      }

      check:
      if (pointIndex < emitter->pointCount)
      {
        goto loop;
      }

      endParticleDraw();
    }
    DrawList_RestoreNormalMode();
    setFloatStateStub(savedRate);
  }
  gxDisableFog();
}
#pragma scheduling on
extern f32 lbl_80564850, lbl_80564854, lbl_80564858, lbl_8056485C;
extern s32 sScreenWidth, sScreenHeight;
extern s32 DrawList_setupMode3(s32);
extern void DrawList_endOverlayPass(void);
extern void drawTexturedScreenQuad(s32, s32, f32, f32, u32, f32, f32, f32, f32);
extern void gxDisableFog(void);
extern void drawWeatherOverlay();
extern void *getPlayerFrameData(void);
#pragma cplusplus on
struct Obj802A5878 {
    virtual void *v0();
    virtual void *v1();
    virtual const char *name();
    virtual Obj802A5878 *child(s32);
};
#pragma cplusplus reset

/* Append a three-float value; read the entire input before writing its slot. */
#pragma push
#pragma optimization_level 4
#pragma scheduling 603
#pragma cplusplus on
extern "C" void appendSampleVector(void *object, float *input) {
    s32 idx = ((s32 *)object)[1];
    V3A70E4 *data = *(V3A70E4 **)object;
    float z;
    float y;
    float x;
    x = input[0];
    y = input[1];
    z = input[2];
    data[idx].x = x;
    data = data + idx;
    data->y = y;
    data->z = z;
    ((s32 *)object)[1]++;
}
#pragma cplusplus off
#pragma pop

#pragma cplusplus reset
