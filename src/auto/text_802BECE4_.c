// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8034AE40[];
extern int lbl_8055FAFC;
extern void *lbl_8055FB00;
extern float lbl_80564DA8;
extern void *operatorNew(int, const char *);
extern int createRenderTargetTexture(int, int, int, int);
extern char lbl_8055CF84[4];
extern int GetRacerCount(void);
extern double atan(double), __ieee754_tan(float);
extern void DrawTreeVolumeCpuLights_802BDD8C(float);
extern void fn_802BFE48(void *, void *, float), copyWordBlock(void *, const void *), noopViewFovAdjustHook(void);
extern void vec3Copy(void *, void *), noopMatrixElementInit(void *);
extern void updateSunLightEffectsThunk(void), DrawModelInstance(int), DrawList_loadMatrix(void *), DrawList_saveViewport(void *, int, int, int, int), DrawList_restoreViewport(void *, int), HomeMenu_applySavedFade(int), DrawList_copyCurrentMatrix(void *), DrawList_beginMode2Draw(int, float *), DrawList_RestoreNormalMode(void), DrawList_SubmitTriangles(void *, int, unsigned short *, int), selectViewTexture(int, int), DrawList_saveProjection(void *, float, float, float), DrawList_restoreProjection(void *, int), Texture_BindRenderTarget(int);
extern float lbl_80564DAC, lbl_80564DB0, lbl_80564DB4, lbl_80564DB8, lbl_80564DBC, lbl_80564DC0, lbl_80564DC4, lbl_80564DC8;
extern void fn_80128668(void *);
extern int createWaterEnvMap(void);
extern int RegisterTextureByName(void *, int);
extern char gWaterQuadVTable[];
extern float lbl_8055FB04, lbl_80564DF0;
extern void loadWaterSettings(void);
extern int getSceneEntryCount(void);
extern int createWaterQuad(void);
extern int isResourceRegistered();
extern int mrModelCreateFromPath(int, int, int);
extern void Abend_Log(const char *, ...);
extern char lbl_8034AD78[];
extern int sGenSurfModPath;
extern void GetPlayerCarIndex(int);
extern void *getCarRecord(void);
extern float sOnePointZero, sWaveRateBase, sWaveHeightCenter, sWaveHeightSpan;
extern float lbl_80564D90, sWaveRateRange;
extern void releaseTextureRef(int);
extern char lbl_8034AE20[];
typedef unsigned int u32;
extern int sscanf(const char *, const char *, ...);
extern float s_waterSurfaceY;
extern float sWaterSurfaceHeight;
extern int sWaterColorShallow, sWaterColorDeep, sWaterColorFog, sWaterColorSurface;
extern float sWaveRateBase;
extern char lbl_8034ACA0[];
#pragma small_data on
extern char lbl_8055CF80;
__declspec(section ".sdata") extern char argbHexFormat[];
#pragma small_data off
extern void *getValueFile(void *, int, int);
extern int releaseValueFile(void *);
#pragma dont_inline parseColorOrDefault
extern int parseColorOrDefault(const char *, int);
extern float sNormMinMag;
extern float sOnePointZero;
extern float PSVECMag(void *);
extern char argbColorFormat[];
extern unsigned char lbl_8055CF71;
extern int getCurrentPlayerIndex(void);
extern void fn_802BF160(void);
extern int setViewRangeEnabled(int);
extern void MRModel_ReleaseModel();
extern void *s_waterQuadTable[];
extern unsigned char lbl_8055CF70;
extern int sWaterQuadCount;
extern int sGenSurfModel;
#pragma scheduling invalid_target
#pragma dont_inline on
/* Parses a comma-separated ARGB color string ("a,r,g,b") or a 0x-prefixed hex
   color into a packed integer; returns defaultValue when neither matches. */
int parseColorOrDefault(const char *str, int defaultValue) {
    int alpha, red, green, blue;
    int value = defaultValue;
    blue = green = red = alpha = 0;
    if (sscanf(str, argbColorFormat, &alpha, &red, &green, &blue) == 4) {
        value = ((alpha & 0xff) << 24) | ((red & 0xff) << 16) |
                ((green & 0xff) << 8) | (blue & 0xff);
    } else {
        sscanf(str, argbHexFormat, &value);
    }
    return value;
}
#pragma dont_inline reset
#pragma scheduling on
/* Normalize a 3D vector to unit length, clamping the magnitude to sNormMinMag to avoid dividing by zero. */ void normalizeVector(float *vec) {
    /* Normalize a 3D vector to unit length, clamping very small magnitudes to avoid division by zero. */
    float mag = PSVECMag(vec);
    float scale;
    mag = sNormMinMag > mag ? sNormMinMag : mag;
    scale = sOnePointZero / mag;
    vec[0] *= scale;
    vec[1] *= scale;
    vec[2] *= scale;
}

#pragma scheduling invalid_target
#pragma cplusplus on
/* Load the water settings from the water value file's default style: surface height (default 0.7) plus the shallow/deep/fog/surface colours (ARGB defaults if the style is missing), log them, and publish the height as s_waterSurfaceY. */ extern "C" void loadWaterSettings(void) {
    class Resource {
    public:
        virtual void *getStyle(const char *);
        virtual void unused1();
        virtual int hasStyle(const char *);
        virtual void unused3();
        virtual const char *setProperty(const char *, const char *);
        virtual void unused5();
        virtual void unused6();
        virtual void unused7();
        virtual float setScale(const char *, float);
    };
    char *strings = lbl_8034ACA0;
    Resource *style;
    Resource *resource;
    sWaterSurfaceHeight = 0.7f;
    sWaterColorShallow = 0xE0005030;
    sWaterColorDeep = 0xE0FFFFFF;
    sWaterColorFog = 0x202040;
    sWaterColorSurface = 0xE0001040;
    resource = (Resource *)((void *(*)(char *))getValueFile)(strings + 0x2C);
    if (resource != 0) {
        if (resource->hasStyle(strings + 0x38) != 0)
            style = (Resource *)resource->getStyle(strings + 0x38);
        else
            style = 0;
        if (style != 0) {
            sWaterSurfaceHeight = style->setScale(strings + 0x44, sWaterSurfaceHeight);
            sWaterColorShallow = parseColorOrDefault(style->setProperty(strings + 0x54, (const char *)&lbl_8055CF80), sWaterColorShallow);
            sWaterColorDeep = parseColorOrDefault(style->setProperty(strings + 0x68, (const char *)&lbl_8055CF80), sWaterColorDeep);
            sWaterColorFog = parseColorOrDefault(style->setProperty(strings + 0x78, (const char *)&lbl_8055CF80), sWaterColorFog);
            sWaterColorSurface = parseColorOrDefault(style->setProperty(strings + 0x90, (const char *)&lbl_8055CF80), sWaterColorSurface);
            Abend_Log(strings + 0xA4, sWaterColorShallow, sWaterColorDeep, sWaterColorFog, sWaterColorSurface);
        }
        releaseValueFile(resource);
    }
    s_waterSurfaceY = sWaterSurfaceHeight;
}
#pragma scheduling on
#pragma cplusplus reset

#pragma dont_inline on
float getWaterWaveRate(void) {
    float heightFraction;
    float limit;
    float result;
    GetPlayerCarIndex(-1);
    heightFraction = (*(float *)((char *)*(void **)((char *)getCarRecord() + 8) + 0x64) - sWaveHeightCenter) / sWaveHeightSpan;
    limit = sOnePointZero;
    limit = limit < heightFraction ? limit : heightFraction;
    limit = limit > lbl_80564D90 ? limit : lbl_80564D90;
    result = limit * sWaveRateRange;
    return sWaveRateBase + result;
}
#pragma dont_inline reset

extern u32 waveAlphaCurve[];
float sampleAlphaCurve(float x, int reserved) {
    /* Samples the 7-point (angle, alpha) table waveAlphaCurve at x: takes the first segment whose
       upper x exceeds x, clamps its fraction to [0,1] and linearly interpolates alpha; past the
       last point the last point's alpha is returned. */
    struct CurvePoint { float x, y; } curve[7];
    register u32 *tableSrc = waveAlphaCurve;
    register u32 *curveDst = (u32 *)curve;
    register struct CurvePoint *upper;
    register int index;
    float prevX, nextX, dx, prevY, nextY, span;
    register float fraction, rawFraction;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst++ = *tableSrc++;
    *curveDst = *tableSrc;
    upper = curve + 1;
    index = 1;
    for (; index <= 6; ++upper, ++index) {
        if (upper->x > x) {
            fraction = sOnePointZero;
            nextX = curve[index].x;
            prevX = curve[index - 1].x;
            nextY = curve[index].y;
            dx = x - prevX;
            prevY = curve[index - 1].y;
            span = nextX - prevX;
            rawFraction = dx / span;
            fraction = (fraction < rawFraction) ? fraction : rawFraction;
            fraction = (fraction > lbl_80564D90) ? fraction : lbl_80564D90;
            return prevY + fraction * (nextY - prevY);
        }
    }
    return curve[6].y;
}

extern unsigned int lbl_802FABD8[], lbl_802FAC00[];
extern float lbl_8055FAF8, lbl_80564D98, sOnePointZero, lbl_80564D90, lbl_80564DA8, lbl_80564DAC;
extern double lbl_80564DA0;
extern float getWaterWaveRate(void);
extern float readFrameTime(void);
extern double fmodThunk(double, double);
extern double cos(double);
extern void scaleClipPlanes(float);
extern void gxSetTexCoordMtxFlag(void);
extern float sampleAlphaCurve(float, int);
extern void DrawList_setAlpha(float);
extern void gxLoadTexMtx(void *, int);
extern void DrawModelInstance(int);
extern void DrawList_resetAlpha(void);
extern void gxClearTexCoordMtxFlag(void);
extern void DrawList_reapplyProjection(void);
#pragma scheduling invalid_target
#pragma processor 750
void fn_802BF160(void)
{
  unsigned int scratch[17];
  register unsigned int *table;
  register volatile float *point;
  register unsigned int *src;
  register unsigned int i;
  register float f27;
  register float f28;
  register float f29;
  register float f30;
  register float f31;
  register float f2;
  register float f0;
  register float f1;
  register float f5;
  register float f4;
  register unsigned int m7;
  register unsigned int m3;
  register unsigned int m5;
  register unsigned int m0;
  register unsigned int m1;
  register unsigned int m2;
  register unsigned int m4;
  register unsigned int m6;
  float elapsed;
  float rate;
  if (sGenSurfModel == (-1))
  {
    return;
  }
  elapsed = getWaterWaveRate();
  rate = readFrameTime();
  lbl_8055FAF8 += elapsed * rate;
  src = lbl_802FABD8;
  scratch[8] = *(src++); scratch[9] = *(src++); scratch[10] = *(src++);
  scratch[11] = *(src++); scratch[12] = *(src++); scratch[13] = *(src++);
  scratch[14] = *(src++); scratch[15] = *(src++); scratch[16] = *src;
  scaleClipPlanes(lbl_80564D98);
  gxSetTexCoordMtxFlag();
  f31 = sOnePointZero;
  f30 = lbl_80564DA8;
  point = (volatile float *) (scratch + 8);
  table = lbl_802FAC00;
  f29 = lbl_80564DAC;
  f28 = lbl_80564D90;
  i = 0;
  do
  {
    register float f3;
    f1 = (f1 = lbl_8055FAF8) + (f0 = point[2]);
    f27 = (float) fmodThunk((double) f1, lbl_80564DA0);
    f1 = f27;
    f2 = (float) cos((double) f1);
    f0 = point[0];
    f1 = f31 - f0;
    f0 = f2 - f30;
    f2 = f0 * f29;
    if (f31 < f2)
    {
      f2 = f31;
    }
    f2 = (f2 > f28) ? (f2) : (f28);
    f3 = point[0];
    f0 = f1 - f28;
    f5 = f31 / f3;
    f2 = f2 * f0;
    f0 = -f5;
    m3 = table[3];
    f1 = f27;
    m5 = table[5];
    m7 = table[7];
    m0 = table[0];
    m1 = table[1];
    m2 = table[2];
    m4 = table[4];
    m6 = table[6];
    f4 = f28 + f2;
    scratch[3] = m3;
    f2 = point[1];
    scratch[5] = m5;
    f3 = f4 + f3;
    f4 = f0 * f4;
    scratch[7] = m7;
    f0 = f31 - f3;
    scratch[0] = m0;
    scratch[1] = m1;
    f0 = f5 * f0;
    scratch[2] = m2;
    f0 = f31 + f0;
    scratch[4] = m4;
    f0 = f0 - f4;
    scratch[6] = m6;
    ((volatile float *) scratch)[3] = f2;
    ((volatile float *) scratch)[5] = f0;
    ((volatile float *) scratch)[7] = f4;
    DrawList_setAlpha(sampleAlphaCurve(f27, (int) m6));
    gxLoadTexMtx(0, (int) scratch);
    DrawModelInstance(sGenSurfModel);
    ++i;
    point += 3;
  }
  while (i < 3);
  DrawList_resetAlpha();
  gxClearTexCoordMtxFlag();
  DrawList_reapplyProjection();
}
/* Fallback water init: loads water env config, allocates one water_quad per scene entry, logs "water: system is active", and caches the gen_surf.mod model handle (-1 if unavailable). */ void initWaterSystem(void) {
    // Initializes the water system: resets state, populates per-instance handles, logs activation, and caches an asset handle.
    int i;
    loadWaterSettings();
    sWaterQuadCount = getSceneEntryCount();
    for (i = 0; i < sWaterQuadCount; i++) {
        s_waterQuadTable[i] = (void *)createWaterQuad();
        if (i == 0 && s_waterQuadTable[i] != 0) {
            Abend_Log(lbl_8034AD78);
        }
    }
    if (isResourceRegistered(sGenSurfModPath) != 0) {
        sGenSurfModel = mrModelCreateFromPath(sGenSurfModPath, 0, 0);
    } else {
        sGenSurfModel = -1;
    }
}

#pragma cplusplus on
extern "C" void shutdownWaterSystem(void) {
    /* Destroy every active water quad instance (deleting-destructor call), clear the
     * instance table and count, and release the cached gen_surf model handle if loaded. */
    class WaterQuad {
    public:
        virtual void destroy(int);
    };
    int instanceIndex;
    void *quad;
    int modelHandle;
    for (instanceIndex = 0; instanceIndex < sWaterQuadCount; instanceIndex++) {
        quad = s_waterQuadTable[instanceIndex];
        if (quad != 0) {
            if (quad != 0) {
                ((WaterQuad *)quad)->destroy(1);
            }
            s_waterQuadTable[instanceIndex] = 0;
        }
    }
    modelHandle = sGenSurfModel;
    sWaterQuadCount = 0;
    if (modelHandle != -1) {
        MRModel_ReleaseModel(modelHandle);
        sGenSurfModel = -1;
    }
}
#pragma cplusplus reset
/* Free the object through the ring heap when deleteFlag is set, then return it. */ int releaseObjectIfDeleting(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

/* Return nonzero when the water/splash quad instance table pointer is set, i.e. the splash system is active. */ int isSplashSystemActive(void) {
    /* Return nonzero when the water/splash effect instance table is present (the splash system is active). */
    return (int)(unsigned int)s_waterQuadTable != 0;
}

#pragma cplusplus on
extern "C" void updateWaterEffect(void) {
    /* Per-frame water effect: with the water-quad update flag set, run the
     * current player's water-quad update (vtable +0x10) with the view range
     * temporarily disabled, then draw the water surface (fn_802BF160). */
    class WaterQuad {
    public:
        virtual void destroy(int);
        virtual void onChildTick();
        virtual void onUpdate();
    };
    int playerIndex = getCurrentPlayerIndex();
    if (s_waterQuadTable[playerIndex] != 0 && lbl_8055CF70 != 0) {
        int viewRangeState = setViewRangeEnabled(0);
        WaterQuad *quad = (WaterQuad *)s_waterQuadTable[playerIndex];
        quad->onUpdate();
        setViewRangeEnabled(viewRangeState);
    }
    fn_802BF160();
}
#pragma cplusplus reset
/* Returns the water surface height (world Y), the "gen_surf" scale loaded at
   startup (default 0.7) that callers compare against to test submersion. */
/* Returns the water surface height (world Y), the "gen_surf" scale loaded at startup (default 0.7). */ float getWaterSurfaceY(void) { return s_waterSurfaceY; }

#pragma cplusplus on
/* Forward (param, value) to the current player's water surface, whose virtual slot 1
 * (+0xC) renders the shared reflection environment map for that surface. */
extern "C" void renderWaterReflection(int param, float value) {
    class WaterSurface {
    public:
        virtual void destroy(int shouldFree);
        virtual void renderReflection(int, float);
    };
    int playerIndex = getCurrentPlayerIndex();
    WaterSurface *quad = (WaterSurface *)s_waterQuadTable[playerIndex];
    if (quad != 0) {
        quad->renderReflection(param, value);
    }
}

extern float lbl_80564DA8;
extern float lbl_80564DB0;
#pragma scheduling invalid_target
extern "C" void fn_802BF600(void *arg0, char *dst, const char *src)
{
    extern float sWaterSurfaceHeight;
    do {
    int t4 = *(const int *)(src + 0x04);
    int t10 = *(const int *)(src + 0x10);
    int t1c = *(const int *)(src + 0x1C);
    int t28 = *(const int *)(src + 0x28);
    *(int *)(dst + 0x04) = t4;
    *(int *)(dst + 0x10) = t10;
    *(int *)(dst + 0x1C) = t1c;
    *(int *)(dst + 0x28) = t28;
    float f4 = *(float *)(dst + 0x04);
    float f10 = *(float *)(dst + 0x10);
    float f1c = *(float *)(dst + 0x1C);
    float f28 = *(float *)(dst + 0x28);
    float s4 = f4 * -1.0f;
    float s10 = f10 * -1.0f;
    float s1c = f1c * -1.0f;
    float s28 = f28 * -1.0f;
    int i2c = *(const int *)(src + 0x2C);
    int i24 = *(const int *)(src + 0x24);
    int i20 = *(const int *)(src + 0x20);
    int i18 = *(const int *)(src + 0x18);
    int i14 = *(const int *)(src + 0x14);
    int ic = *(const int *)(src + 0x0C);
    int i8 = *(const int *)(src + 0x08);
    int i0 = *(const int *)(src + 0x00);
    *(int *)(dst + 0x00) = i0;
    *(int *)(dst + 0x08) = i8;
    *(int *)(dst + 0x0C) = ic;
    *(int *)(dst + 0x14) = i14;
    *(int *)(dst + 0x18) = i18;
    *(int *)(dst + 0x20) = i20;
    *(int *)(dst + 0x24) = i24;
    *(int *)(dst + 0x2C) = i2c;
    *(float *)(dst + 0x04) = s4;
    *(float *)(dst + 0x10) = s10;
    *(float *)(dst + 0x1C) = s1c;
    *(float *)(dst + 0x28) = s28;
    } while (0);
    *(float *)(dst + 0x28) += 2.0f * sWaterSurfaceHeight;
}
#pragma scheduling reset
extern "C" void *initWaterEnvMap(void *);
#pragma dont_inline on
/* Allocates a WaterEnvMap (0x18 bytes) and runs initWaterEnvMap on it; when the
 * object reports isInitialized() == 0 it is destroyed and NULL is returned. */
extern "C" int createWaterEnvMap(void) {
    class WaterEnvMapObj {
    public:
        virtual ~WaterEnvMapObj();
        virtual int f0();
        virtual int f1();
        virtual int isInitialized();
    };
    extern void *operatorNew(int, const char *);
    extern const char lbl_8034AD90[];
    WaterEnvMapObj *envMap = (WaterEnvMapObj *)operatorNew(0x18, lbl_8034AD90);
    if (envMap != 0) {
        envMap = (WaterEnvMapObj *)initWaterEnvMap(envMap);
    }
    if (envMap != 0) {
        if (envMap->isInitialized() == 0) {
            delete envMap;
            envMap = 0;
        }
    }
    return (int)envMap;
}
#pragma dont_inline reset
#pragma scheduling on
#pragma cplusplus reset
extern void *operatorNew(int, const char*);
extern const char lbl_8034AD90[];
extern void* s_waterQuadTable[];
extern float lbl_80564DA8, lbl_80564DB0, sWaterSurfaceHeight;
/* Deleting destructor (vtable slot 0) of a water-surface object that owns no resources: free it through the ring heap when deleting, then return it. */ int releaseWaterObjectIfDeleting(int object, int shouldDelete) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && shouldDelete > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

/* One cube face of the environment map: its model matrix. */
struct EnvFace {
    float mtx[12];
};
/* A corner of the quad drawn into a face. */
struct EnvVertex {
    float position[3];
    int color;
    float uv[2];
};
/* The cube-face table every water object shares (0x1B8 bytes, lbl_8055FB00,
   reference count lbl_8055FAFC). */
struct EnvFaces {
    int targets[6];           /* 0x00 one 256x256 render target per face */
    int sunTexture;           /* 0x18 "env_sun.tex" */
    struct EnvFace faces[6];  /* 0x1C */
    struct EnvVertex quad[4]; /* 0x13C */
    unsigned short indices[6]; /* 0x19C */
    unsigned char facesCleared; /* 0x1A8 */
};
/* The water environment-map object itself (0x18 bytes). */
struct WaterEnvMap {
    void *vtable;           /* 0x00 lbl_8034AE40 */
    struct EnvFaces *faces; /* 0x04 shared cube-face table */
    int target;             /* 0x08 this surface's own 256x256 target */
    int worldModel;         /* 0x0C "worldmodel.mod" instance */
    int envModel;           /* 0x10 "wenv_mod.mod" instance */
    float fovFactor;        /* 0x14 field-of-view widening factor */
};
#define sEnvFaces       lbl_8055FB00 /* the one shared EnvFaces, built on first use */
#define sEnvFacesRef    lbl_8055FAFC /* its reference count */

#pragma push
#pragma use_lmw_stmw off
/* WaterEnvMap constructor (createWaterEnvMap allocates the 0x18 bytes): make this
 * water surface's own 256x256 render target, load the "worldmodel.mod" and
 * "wenv_mod.mod" instances it draws, and, for the first water object only,
 * build the shared EnvFaces table (lbl_8055FB00, reference count
 * lbl_8055FAFC) -- six 256x256 cube-face render targets with identity model
 * matrices except the rotations each face needs, the "env_sun.tex" sun
 * billboard texture, a unit quad with colour and texture corners, and its
 * index list -- then hand the table to the object. */
void *initWaterEnvMap(void *self) {
    char *fileNames = lbl_8034ACA0; /* the file names this object loads */
    register float one, neg, zero;
    float zeroConst;
    float oneConst;
    char *table;
    register void *sunPath;
    register int i;
    register int *targetPtr;
    register char *mtxPtr;
    register char *tailPtr;
    void *worldPath;
    void *envPath;

    ((struct WaterEnvMap *)self)->vtable = lbl_8034AE40;
    ((struct WaterEnvMap *)self)->target = createRenderTargetTexture(0x100, 0x100, 0, 0);
    worldPath = fileNames + 0xFC; /* "worldmodel.mod" */
    if (isResourceRegistered(worldPath) != 0) {
        ((struct WaterEnvMap *)self)->worldModel = mrModelCreateFromPath((int)worldPath, 0, 0);
    } else {
        ((struct WaterEnvMap *)self)->worldModel = -1;
    }
    envPath = fileNames + 0x10C; /* "wenv_mod.mod" */
    if (isResourceRegistered(envPath) != 0) {
        ((struct WaterEnvMap *)self)->envModel = mrModelCreateFromPath((int)envPath, 0, 0);
    } else {
        ((struct WaterEnvMap *)self)->envModel = -1;
    }
    if (sEnvFacesRef == 0) {
        table = (char *)operatorNew(0x1B8, lbl_8055CF84); /* "skybox" heap */
        if (table != 0) {
            sunPath = fileNames + 0x11C; /* "env_sun.tex" */
            if (isResourceRegistered(sunPath) != 0) {
                ((struct EnvFaces *)table)->sunTexture = RegisterTextureByName(sunPath, 0);
            } else {
                ((struct EnvFaces *)table)->sunTexture = -2;
            }
            oneConst = sOnePointZero;  /* 1.0f */
            targetPtr = (int *)table;
            zeroConst = lbl_80564D90; /* 0.0f */
            tailPtr = table;
            mtxPtr = table + 0x1C;
            i = 0;
            do { /* one render target and identity model matrix per cube face */
                *targetPtr = createRenderTargetTexture(0x100, 0x100, 0, 0x60);
                i += 1;
                (*(float *)((char *)(mtxPtr) + (0))) = oneConst;
                targetPtr += 1;
                (*(float *)((char *)(mtxPtr) + (4))) = zeroConst;
                (*(float *)((char *)(mtxPtr) + (8))) = zeroConst;
                (*(float *)((char *)(mtxPtr) + (0xC))) = zeroConst;
                (*(float *)((char *)(mtxPtr) + (0x10))) = oneConst;
                (*(float *)((char *)(mtxPtr) + (0x14))) = zeroConst;
                (*(float *)((char *)(mtxPtr) + (0x18))) = zeroConst;
                (*(float *)((char *)(mtxPtr) + (0x1C))) = zeroConst;
                (*(float *)((char *)(mtxPtr) + (0x20))) = oneConst;
                mtxPtr += 0x30;
                (*(float *)((char *)(tailPtr) + (0x40))) = zeroConst;
                (*(float *)((char *)(tailPtr) + (0x44))) = zeroConst;
                (*(float *)((char *)(tailPtr) + (0x48))) = zeroConst;
                tailPtr += 0x30;
            } while (i < 6);
            zero = 0.0f; neg = -1.0f; one = 1.0f;
            /* the rotations that turn the camera towards each cube face */
            ((struct EnvFaces *)table)->faces[1].mtx[6] = zero;
            ((struct EnvFaces *)table)->faces[1].mtx[7] = zero;
            ((struct EnvFaces *)table)->faces[1].mtx[8] = neg;
            ((struct EnvFaces *)table)->faces[1].mtx[0] = neg;
            ((struct EnvFaces *)table)->faces[1].mtx[1] = zero;
            ((struct EnvFaces *)table)->faces[1].mtx[2] = zero;
            ((struct EnvFaces *)table)->faces[2].mtx[0] = zero;
            ((struct EnvFaces *)table)->faces[2].mtx[1] = zero;
            ((struct EnvFaces *)table)->faces[2].mtx[2] = neg;
            ((struct EnvFaces *)table)->faces[2].mtx[6] = one;
            ((struct EnvFaces *)table)->faces[2].mtx[7] = zero;
            ((struct EnvFaces *)table)->faces[2].mtx[8] = zero;
            ((struct EnvFaces *)table)->faces[3].mtx[0] = zero;
            ((struct EnvFaces *)table)->faces[3].mtx[1] = zero;
            ((struct EnvFaces *)table)->faces[3].mtx[2] = one;
            ((struct EnvFaces *)table)->faces[3].mtx[6] = neg;
            ((struct EnvFaces *)table)->faces[3].mtx[7] = zero;
            ((struct EnvFaces *)table)->faces[3].mtx[8] = zero;
            ((struct EnvFaces *)table)->faces[4].mtx[3] = zero;
            ((struct EnvFaces *)table)->faces[4].mtx[4] = zero;
            ((struct EnvFaces *)table)->faces[4].mtx[5] = neg;
            ((struct EnvFaces *)table)->faces[4].mtx[6] = zero;
            ((struct EnvFaces *)table)->faces[4].mtx[7] = one;
            ((struct EnvFaces *)table)->faces[4].mtx[8] = zero;
            ((struct EnvFaces *)table)->faces[5].mtx[3] = zero;
            ((struct EnvFaces *)table)->faces[5].mtx[4] = zero;
            ((struct EnvFaces *)table)->faces[5].mtx[5] = one;
            ((struct EnvFaces *)table)->faces[5].mtx[6] = zero;
            ((struct EnvFaces *)table)->faces[5].mtx[7] = neg;
            ((struct EnvFaces *)table)->faces[5].mtx[8] = zero;
            /* the unit quad (with texture corners) drawn into each face */
            ((struct EnvFaces *)table)->quad[0].position[0] = neg;
            ((struct EnvFaces *)table)->quad[0].position[1] = one;
            ((struct EnvFaces *)table)->quad[0].position[2] = one;
            ((struct EnvFaces *)table)->quad[0].color = -1;
            ((struct EnvFaces *)table)->quad[0].uv[0] = zero;
            ((struct EnvFaces *)table)->quad[0].uv[1] = zero;
            ((struct EnvFaces *)table)->quad[1].position[0] = one;
            ((struct EnvFaces *)table)->quad[1].position[1] = one;
            ((struct EnvFaces *)table)->quad[1].position[2] = one;
            ((struct EnvFaces *)table)->quad[1].color = -1;
            ((struct EnvFaces *)table)->quad[1].uv[0] = one;
            ((struct EnvFaces *)table)->quad[1].uv[1] = zero;
            ((struct EnvFaces *)table)->quad[2].position[0] = neg;
            ((struct EnvFaces *)table)->quad[2].position[1] = neg;
            ((struct EnvFaces *)table)->quad[2].position[2] = one;
            ((struct EnvFaces *)table)->quad[2].color = -1;
            ((struct EnvFaces *)table)->quad[2].uv[0] = zero;
            ((struct EnvFaces *)table)->quad[2].uv[1] = one;
            ((struct EnvFaces *)table)->quad[3].position[0] = one;
            ((struct EnvFaces *)table)->quad[3].position[1] = neg;
            ((struct EnvFaces *)table)->quad[3].position[2] = one;
            ((struct EnvFaces *)table)->quad[3].color = -1;
            ((struct EnvFaces *)table)->quad[3].uv[0] = one;
            ((struct EnvFaces *)table)->quad[3].uv[1] = one;
            ((struct EnvFaces *)table)->indices[0] = 0;
            ((struct EnvFaces *)table)->indices[1] = 1;
            ((struct EnvFaces *)table)->indices[2] = 2;
            ((struct EnvFaces *)table)->indices[3] = 1;
            ((struct EnvFaces *)table)->indices[4] = 2;
            ((struct EnvFaces *)table)->indices[5] = 3;
            ((struct EnvFaces *)table)->facesCleared = 0;
        }
        sEnvFaces = table;
    }
    sEnvFacesRef += 1;
    ((struct WaterEnvMap *)self)->faces = (struct EnvFaces *)sEnvFaces;
    ((struct WaterEnvMap *)self)->fovFactor = 1.0f;
    return self;
}
#pragma pop

extern void freeTextureSlot(void *);
extern int lbl_8055FAFC;
extern void *lbl_8055FB00;
extern char lbl_8034AE40[];
#pragma cplusplus on
#pragma use_lmw_stmw off
/* Destroy one water surface: release its own render target and model instances,
 * drop its reference on the shared cube-face table (destroying the table when the
 * last water object goes away), and free the object when shouldDelete says so. */
extern "C" void *WaterEnvMap_Destroy(void *object, int shouldDelete) {
    struct SharedTable {
        void *items[6];
        int value;
        void cleanup() {
            void **cur = items;
            int i = 0;
            do { /* one render target per cube face */
                freeTextureSlot(*cur);
                cur++;
                i++;
            } while (i < 6);
            if (value != -2) { /* the shared "env_sun.tex" slot */
                releaseTextureRef(value);
            }
            fn_80128668(this);
        }
    };
    int target;
    int handle;

    if (object != 0) {
        target = *(int *)((char *)object + 8);
        *(char **)object = lbl_8034AE40;
        if (target != -2) {
            freeTextureSlot((void *)target);
            *(int *)((char *)object + 8) = -2;
        }
        handle = *(int *)((char *)object + 0xC); /* "worldmodel.mod" instance */
        if (handle != -1) {
            MRModel_ReleaseModel(handle);
            *(int *)((char *)object + 0xC) = -1;
        }
        handle = *(int *)((char *)object + 0x10); /* "wenv_mod.mod" instance */
        if (handle != -1) {
            MRModel_ReleaseModel(handle);
            *(int *)((char *)object + 0x10) = -1;
        }
        if (*(int *)((char *)object + 4) != 0) {
            if (--sEnvFacesRef == 0) {
                SharedTable *table = (SharedTable *)sEnvFaces;
                if (table != 0) {
                    table->cleanup();
                }
                sEnvFaces = 0;
            }
            *(int *)((char *)object + 4) = 0;
        }
        if (shouldDelete > 0) {
            fn_80128668(object);
        }
    }
    return object;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* WaterEnvMap's virtual render method (vtable lbl_8034AE40, slot 1): draws the
 * environment that every water surface reflects.  The six 256x256 render
 * targets shared by all water objects (lbl_8055FB00) hold one cube face each
 * and are cleared the first time through; the camera is then mirrored in the
 * water plane, its field of view widened for split-screen, and a quad is
 * rendered into each face from the camera position, followed by the sun
 * billboard and the world and water-environment models. */
/* Render the water reflection environment into its six shared cube faces each frame. */ extern "C" void WaterEnvMap_Render(void *arg0, float *worldMtx, float angle) {
#define kOne sOnePointZero       /* 1.0f */
#define kZero lbl_80564D90      /* 0.0f */
#define kWideFovFactor lbl_80564DB4 /* 1.5f, two-player split screen */
#define kHalf lbl_80564DAC      /* 0.5f */
#define kTwo lbl_80564DB0       /* 2.0f */
#define kFaceFar lbl_80564DB8   /* 2000.0f */
#define kFaceFov lbl_80564DBC   /* pi/2 */
#define kViewFar lbl_80564DC0   /* 3000.0f */
#define kSunNear lbl_80564DC4   /* 0.1f */
#define kSplashRadius lbl_80564DC8 /* 300.0f */
    /* View-matrix builder, vtable slot 5 (fn_802BF600): mirrors the world matrix
       in the water plane. */
    class ViewBuilder {
    public:
        virtual void unused0();
        virtual void unused1();
        virtual void unused2();
        virtual void unused3();
        virtual void unused4();
        virtual void buildView(float *out, float *world, float *up);
    };
    float savedView[3], savedViewport[4], up[3], savedViewport0[4], savedView0[3], savedViewSun[3], sunFov;
    float viewMtx[12], savedMtx[12], savedMtx0[12], faceMtx[12];
    struct WaterEnvMap *self = (struct WaterEnvMap *)arg0;
    struct EnvFaces *faces;
    float fovAngle;
    self->fovFactor = GetRacerCount() == 2 ? kWideFovFactor : kOne;
    faces = self->faces;
    if (!faces->facesCleared) {
        int faceIndex;
        struct EnvFace *face = faces->faces;
        int *target = faces->targets;
        for (faceIndex = 0; faceIndex < 6; faceIndex++, target++, face++) {
            Texture_BindRenderTarget(*target); selectViewTexture(*target, 0);
            DrawList_saveProjection(savedView0, kOne, kFaceFar, kFaceFov);
            DrawList_saveViewport(savedViewport0, 0, 0, 0x100, 0x100);
            DrawList_copyCurrentMatrix(savedMtx0); DrawList_loadMatrix(face); HomeMenu_applySavedFade(3); updateSunLightEffectsThunk();
            selectViewTexture(-2, 0); DrawList_loadMatrix(savedMtx0); DrawList_restoreViewport(savedViewport0, -1); DrawList_restoreProjection(savedView0, -1);
        }
        faces->facesCleared = 1;
    }
    Texture_BindRenderTarget(self->target); selectViewTexture(self->target, 1);
    up[0] = kZero; up[1] = kOne; up[2] = kZero;
    ((ViewBuilder *)arg0)->buildView(viewMtx, worldMtx, up);
    fovAngle = kTwo * (float)atan(self->fovFactor * (float)__ieee754_tan(kHalf * angle));
    DrawList_saveProjection(savedView, kOne, kViewFar, fovAngle);
    DrawList_saveViewport(savedViewport, 0, 0, 0x100, 0x100);
    DrawList_copyCurrentMatrix(savedMtx); DrawList_loadMatrix(viewMtx); HomeMenu_applySavedFade(2);
    if (self->faces) {
        int *target;
        struct EnvFace *face;
        struct EnvFaces *faceTable;
        struct { int count; } counter;
        int &i = counter.count;
        sunFov = fovAngle; faceTable = self->faces;
        ((void (*)(float *))noopViewFovAdjustHook)(&sunFov);
        DrawList_saveProjection(savedViewSun, kSunNear, kTwo, sunFov);
        target = faceTable->targets; face = faceTable->faces;
        for (i = 0; i < 6; i++, face++, target++) {
            noopMatrixElementInit(faceMtx); copyWordBlock(faceMtx, face);
            vec3Copy(faceMtx + 9, viewMtx + 9);
            DrawList_beginMode2Draw(*target, faceMtx);
            DrawList_SubmitTriangles(&faceTable->quad[0], 4, faceTable->indices, 6); DrawList_RestoreNormalMode();
        }
        fn_802BFE48(faceTable, viewMtx, kOne); DrawList_restoreProjection(savedViewSun, -1);
    }
    DrawModelInstance(self->worldModel);
    if (GetRacerCount() == 1) DrawTreeVolumeCpuLights_802BDD8C(kSplashRadius);
    if (self->envModel != -1) DrawModelInstance(self->envModel);
    selectViewTexture(-2, 0); DrawList_loadMatrix(savedMtx); DrawList_restoreViewport(savedViewport, -1); DrawList_restoreProjection(savedView, -1);
#undef kOne
#undef kZero
#undef kWideFovFactor
#undef kHalf
#undef kTwo
#undef kFaceFar
#undef kFaceFov
#undef kViewFar
#undef kSunNear
#undef kSplashRadius
}
#pragma pop

#pragma cplusplus reset
extern float lbl_80564DCC, lbl_80564DD0, lbl_80564DD4;
extern const unsigned short lbl_802FAC20[6];
extern void buildEulerRotationMatrix(void *, float *);
extern void mat33Mul(float *, void *, float *);
extern void DrawList_beginMode2Draw(int, float *);
extern void DrawList_SubmitTriangles(void *, int, unsigned short *, int);
extern void DrawList_RestoreNormalMode(void);
#pragma push
#pragma scheduling 603
void fn_802BFE48(void *arg0, void *arg1, float arg2) {
    if (*(int *)((char *)arg0 + 0x18) != -2) {
        struct V { float x, y, z; int color; float u, v; } v[4];
        float matbuf[12];
        float rot[9];
        struct Idx { unsigned short a[6]; } idx;
        float vec[3];
        float x = lbl_80564DCC * arg2;
        float *mat = matbuf;
        register int i;
        struct V *p;
        float m11;
        idx = *(const struct Idx *)lbl_802FAC20;
        for (p = v, i = 0; i < 4; i++, p++) {
            p->x = (i & 1) ? x : -x;
            p->y = (i & 2) ? x : -x;
            p->z = lbl_80564DD0 * arg2;
            p->u = (i & 1) ? sOnePointZero : lbl_80564D90;
            p->v = (i & 2) ? sOnePointZero : lbl_80564D90;
            p->color = -1;
        }
        mat[9] = (((float *)arg1)[9]);
        m11 = ((float *)arg1)[11];
        mat[10] = (((float *)arg1)[10]);
        mat[11] = m11;
        mat[0] = sOnePointZero; mat[1] = lbl_80564D90; mat[2] = lbl_80564D90; mat[3] = lbl_80564D90;
        mat[4] = sOnePointZero; mat[5] = lbl_80564D90; mat[6] = lbl_80564D90; mat[7] = lbl_80564D90;
        mat[8] = sOnePointZero;
        vec[0] = lbl_80564DD4; vec[1] = lbl_80564D90; vec[2] = lbl_80564D90;
        buildEulerRotationMatrix(rot, vec);
        mat33Mul(mat, rot, mat);
        DrawList_beginMode2Draw(*(int *)((char *)arg0 + 0x18), mat);
        DrawList_SubmitTriangles(v, 4, idx.a, 6);
        DrawList_RestoreNormalMode();
    }
}
#pragma pop
#pragma scheduling 603
/* Copy a 36-byte block (9 32-bit words) from src to dst as a struct assignment. */ void copyWordBlock(void *dst, const void *src) {
    /* Copy a 36-byte block (9 32-bit words) from src to dst. */
    struct Copy {
        u32 words[9];
    };
    *(struct Copy *)dst = *(const struct Copy *)src;
}

/* Empty no-op hook: WaterEnvMap_Render passes the sun's view-FOV pointer (float*)
 * here, but this build leaves the value untouched. */
void noopViewFovAdjustHook(void) {}

extern void *operatorNew(int, const char *);
extern void *initWaterQuad(void *);
extern char lbl_8034ADC8[];
#pragma cplusplus on
/* Allocates a water-quad object (0x2C60 bytes) and constructs it; if the quad
 * comes back in state 0 it is marked for deletion (SetFlag(1)) and NULL is returned. */
extern "C" int createWaterQuad(void) {
    class WaterQuad {
    public:
        virtual void SetFlag(int);
        virtual void fn_0x4();
        virtual void fn_0x8();
        virtual int GetState();
    };
    extern void *operatorNew(int, const char *);
    extern void *initWaterQuad(void *);
    extern char lbl_8034ADC8[];
    WaterQuad *quad = (WaterQuad *)operatorNew(0x2c60, lbl_8034ADC8);
    if (quad != 0) {
        quad = (WaterQuad *)initWaterQuad(quad);
    }
    if (quad != 0) {
        if (quad->GetState() == 0) {
            if (quad != 0) {
                quad->SetFlag(1);
            }
            quad = 0;
        }
    }
    return (int)quad;
}
#pragma cplusplus reset
void *initWaterQuad(void *arg0)
{
  char *resourceB;
  char *resourceA;
  float initial = lbl_80564DF0;
  short *out;
  int row;
  void *vtable = gWaterQuadVTable;

  *((unsigned char *) (((char *) arg0) + 0x2C5C)) = 0;
  *((void **) arg0) = vtable;
  resourceA = lbl_8034ACA0 + 0x134;
  *((int *) (((char *) arg0) + 0x2C50)) = -2;
  resourceB = lbl_8034ACA0 + 0x144;
  *((int *) (((char *) arg0) + 0x2C54)) = -2;
  *((int *) (((char *) arg0) + 0x2C58)) = 0;
  lbl_8055FB04 = initial;
  if (isResourceRegistered(lbl_8034ACA0 + 0x154) == 0)
  {
    return arg0;
  }
  if (isResourceRegistered(resourceA) != 0)
  {
    *((int *) (((char *) arg0) + 0x2C50)) = fn_802CAC28(resourceA, 0);
  }
  *((int *) (((char *) arg0) + 0x2C58)) = createWaterEnvMap();
  if (isResourceRegistered(resourceB) != 0)
  {
    *((int *) (((char *) arg0) + 0x2C54)) = fn_802CAC28(resourceB, 0);
  }

  out = (short *) (((char *) arg0) + 4);
  row = 0;
  do
  {
    int nextRow = (row + 1) << 4;
    int b0 = nextRow;
    int col = 0;
    int count;
    for (count = 0; count < 3; count++)
    {
      int a = col + (row * 16);
      int b = col + nextRow;
      out[0] = a;
      out[1] = a + 1;
      out[2] = b0;
      out[3] = b0;
      out[4] = a + 1;
      out[5] = b + 1;
      out[6] = a + 1;
      out[7] = a + 2;
      out[8] = b + 1;
      out[9] = b + 1;
      out[10] = a + 2;
      out[11] = b + 2;
      out[12] = a + 2;
      out[13] = a + 3;
      out[14] = b + 2;
      out[15] = b + 2;
      out[16] = a + 3;
      out[17] = b + 3;
      out[18] = a + 3;
      out[19] = a + 4;
      out[20] = b + 3;
      out[21] = b + 3;
      out[22] = a + 4;
      out[23] = b + 4;
      out[24] = a + 4;
      out[25] = a + 5;
      out[26] = b + 4;
      out[27] = b + 4;
      out[28] = a + 5;
      out[29] = b + 5;
      b0 += 5;
      col += 5;
      out += 30;
    }
    row++;
  }
  while (row < 63);
  *((unsigned char *) (((char *) arg0) + 0x2C5C)) = 1;
  return arg0;
}

extern char gWaterQuadVTable[];
#pragma cplusplus on
extern "C" void *destroyWaterQuad(void *self, int shouldFree) {
    /* WaterQuad destructor (vtable slot 0): reset the vtable, release the two owned
     * texture refs at +0x2C50/+0x2C54 (-2 = none), destroying-destructor the child
     * effect at +0x2C58, and optionally free the object itself. */
    class Child {
    public:
        virtual void destroy(int);
    };
    int textureRef;
    void *child;
    if (self != 0) {
        textureRef = *(int *)((char *)self + 0x2c50);
        *(void **)self = gWaterQuadVTable;
        if (textureRef != -2) releaseTextureRef(textureRef);
        textureRef = *(int *)((char *)self + 0x2c54);
        if (textureRef != -2) releaseTextureRef(textureRef);
        child = *(void **)((char *)self + 0x2c58);
        if (child != 0) {
            if (child != 0)
                ((Child *)child)->destroy(1);
        }
        if (shouldFree > 0) fn_80128668(self);
    }
    return self;
}
#pragma cplusplus off
#pragma cplusplus on
/* If the WaterQuad has a child effect and the global trigger flag is set, call the child's slot-0xC update method. */ extern "C" void updateWaterQuadChildEffect(void *waterQuad) {
    class Child {
    public:
        virtual void v0();
        virtual void v1();
    };
    /* If a child is attached and the global trigger flag is set, invoke the
     * child's vtable slot-0xC method. */
    void *child = *(void **)((char *)waterQuad + 0x2c58);
    if (child == 0)
        return;
    if (lbl_8055CF71 == 0)
        return;
    ((Child *)child)->v1();
}
#pragma cplusplus off

#pragma push
#pragma peephole off
/* Repack a packed 32-bit color word's component bytes (byte rotate used by the
   pixel-format conversion routines in this file). */
/* Repacks a 32-bit color word's component bytes (byte shuffle used by the pixel-format conversion routines in this file). */ int repackColorBytes(unsigned int color) {
    unsigned int middle = __rlwinm(color, 8, 8, 23);
    unsigned int outer = (color << 8) & 0xFF0000FF;
    return middle | outer;
}

extern float lbl_80564DF4, lbl_80564E00, lbl_80564E04, lbl_80564E08;
extern double lbl_80564DF8;
extern int cpulightAllocVertexBuffer(int, float);
extern void DrawList_getViewParams(float *, float *, float *, float *, float);
extern double mslSqrt(double, double);
extern unsigned int getViewportX(void);
extern unsigned int getViewportY(void);
extern unsigned int getViewportHeight(void);
extern unsigned int getViewportWidth(void);
extern void normalizeVector(float *);
extern int lerpPackedColor(int, int, float);
extern void fn_802C8E70(void *, float *, float, float, float, float);
extern void PSVECCrossProduct(float *, float *, float *);
extern float lbl_80564E0C, lbl_80564E10, lbl_80564E14, lbl_80564E18;
extern void enableCpuLighting(float, float, float);
extern float getGameTimeSeconds(int, int, int, int, int, int, int);
extern int lbl_802FAC30[], lbl_802FAC50[];
extern float lbl_8055CF74, lbl_80564DD8;
extern double lbl_80564DE0;
extern float lbl_80564E1C, lbl_80564E20, lbl_80564E24, lbl_80564E28, lbl_80564D78;
extern void DrawList_ResetAndBeginMode2(int), disableCpuLighting(void);
extern int CpuLight_BeginIndirectPass(int, int, int, int, float, float);
extern void CpuLight_DrawIndexedTriangles(void *, int, void *, int), CpuLight_EndIndirectPass(void);
extern void fn_802C03F0(void *arg0);
extern void fn_802D3D94(int, void *);
extern void fn_802C03F0(void *arg0)
{
  float s[0x83];
  float f0;
  float f1;
  float f2;
  float f3;
  float f4;
  float f5;
  float f6;
  float f7;
  float f8;
  float f14;
  float f15;
  float f16;
  float f17;
  float f21;
  float f22;
  float f23;
  float f24;
  float f25;
  float f26;
  float f27;
  float f28;
  float f29;
  float f31;
  double d200;
  double dZero;
  void **vo;
  int r28;
  int r27;
  char r29;
  unsigned char *verts;
  float t8;
  float t6;
  float t4;
  float t5_2;
  float t2_2;
  float t3_2;
  float t1_4;
  float t30;
  float v1;
  float t4_3;
  float t3_3;
  float t2_3;
  float t1_5;
  float t0;
  float t0_2;
  float t0_3;
  float t0_4;
  int r0;
  unsigned char *r25;
  int vr;
  int i;
  int r26;
  unsigned short idx[6];
  float *q;

  DrawList_copyCurrentMatrix(&s[84]);
  f14 = s[94] - s_waterSurfaceY;
  DrawList_getViewParams(&s[5], &s[3], &s[4], &s[2], s[94]);
  s[126] = f14 * s[91];
  s[127] = s[3];
  f14 = lbl_80564DF4 * s[4];
  f1 = (float) mslSqrt(lbl_80564DF8, lbl_80564DF4);
  s[5] *= f1;
  verts = (unsigned char *) ((int) cpulightAllocVertexBuffer(0x6000, f1));
  f29 = (float) getViewportX();
  f28 = (float) getViewportY();
  f15 = (float) getViewportHeight();
  f16 = (float) getViewportWidth();
  f1 = ((float (*)(void *)) ((void **) (vo = *((void ***) (((char *) arg0) + 0x2C58)))[0])[6])(vo);
  f27 = lbl_80564E00 / (f16 * f1);
  if (((float) fabs(s[91])) < lbl_80564E04)
  {
    s[60] = s[90]; s[61] = s[91]; s[62] = s[92];
  }
  else
  {
    s[60] = s[87]; s[61] = s[88]; s[62] = s[89];
  }
  s[61] = lbl_80564D90;
  f1 = PSVECMag(&s[60]);
  f2 = lbl_80564E08;
  if (f2 > f1)
  {
    f2 = f1;
  }
  f5 = sOnePointZero / f2;
  s[15] = lbl_80564D90;
  s[16] = sOnePointZero;
  s[62] = s[62] * f5;
  s[61] = s[61] * f5;
  s[60] = s[60] * f5;
  s[17] = lbl_80564D90;
  PSVECCrossProduct(&s[60], &s[15], &s[57]);
  f21 = lbl_80564E00;
  f24 = lbl_80564E14;
  f17 = lbl_80564E10;
  f22 = lbl_80564DAC;
  f26 = lbl_80564E18;
  f31 = lbl_80564E0C;
  f14 = sOnePointZero;
  f23 = f22 * (f21 - f16);
  f25 = f22 * (f24 - f15);
  d200 = (double) (f14 - s[127]);
  dZero = (double) lbl_80564D90;
  r28 = 0; r27 = 0;
  do
  {
    s[55] = s[94];
    s[55] = s_waterSurfaceY;
    s[54] = s[93];
    s[56] = s[95];
    if (r27 == 0x3F)
    {
      s[55] = s[94];
    }
    t8 = (s[127] + (((((float) r27) / f31) * (((float) r27) / f31)) * ((float) d200))) + s[126];
    t6 = s[54] + (s[60] * t8);
    t5_2 = s[55] + (s[61] * t8);
    t4 = s[56] + (s[62] * t8);
    t2_2 = t5_2 - s[94];
    t3_2 = t6 - s[93];
    t1_4 = t4 - s[95];
    s[54] = t6;
    s[55] = t5_2;
    s[56] = t4;
    s[51] = (t1_4 * s[86]) + ((t3_2 * s[84]) + (t2_2 * s[85]));
    s[52] = (t1_4 * s[89]) + ((t3_2 * s[87]) + (t2_2 * s[88]));
    t30 = (t1_4 * s[92]) + ((t3_2 * s[90]) + (t2_2 * s[91]));
    s[53] = t30;
    s[48] = t3_2;
    s[49] = t2_2;
    s[50] = t1_4;
    normalizeVector(&s[48]);
    v1 = sOnePointZero - (-s[49]);
    if (sOnePointZero < v1)
    {
      v1 = sOnePointZero;
    }
    if (v1 > dZero)
    {
      v1 = (float) dZero;
    }
    r29 = repackColorBytes(lerpPackedColor(sWaterColorShallow, sWaterColorDeep, v1 * v1)) & 0xFF;
    r26 = 0;
    do
    {
      r25 = verts + (r0 = (r26 + r28) * 0x18);
      t4_3 = (((lbl_80564DB0 * ((float) r26)) / f17) - f14) * t30;
      t3_3 = s[5] * t4_3;
      t2_3 = s[54] + (s[57] * t3_3);
      t1_5 = s[55] + (s[58] * t3_3);
      t0 = s[56] + (s[59] * t3_3);
      *((float *) (verts + r0)) = t2_3;
      *((float *) (r25 + 4)) = t1_5;
      *((float *) (r25 + 8)) = t0;
      s[45] = t2_3; s[46] = t1_5; s[47] = t0;
      *((int *) (r25 + 0xC)) = r29;
      fn_802C8E70(r25, &s[42], t1_5, t2_3, t3_3, t4_3);
      r26++;
      t0_2 = ((s[42] - f29) + f23) / f21;
      *((float *) (r25 + 0x10)) = t0_2;
      t0_3 = f22 + ((t0_2 - f22) * f27);
      *((float *) (r25 + 0x10)) = t0_3;
      t0_4 = f22 + (f26 * ((((s[43] - f28) + f25) / f24) - f22) * f27);
      *((float *) (r25 + 0x14)) = t0_4;
    }
    while (r26 < 0x10);
    r27++;
    r28 += 0x10;
  }
  while (r27 < 0x40);
  s[39] = s[93];
  s[7] = lbl_80564D90;
  s[11] = s[95];
  enableCpuLighting(s[93], s[95], lbl_80564D90);
  for (i = 0; i < 8; i++)
  {
    ((int *) s)[64 + i] = lbl_802FAC30[i];
  }
  s[67] = (float) fmodThunk(lbl_80564DD8 * getGameTimeSeconds(lbl_802FAC30[6], lbl_802FAC30[5], lbl_802FAC30[4], lbl_802FAC30[3], lbl_802FAC30[2], lbl_802FAC30[1], lbl_802FAC30[0]), lbl_80564DE0);
  ((void (*)(int, void *)) gxLoadTexMtx)(2, &s[64]);
  f1 = lbl_80564E1C * s[94];
  if (f1 <= sOnePointZero)
  {
    f1 = sOnePointZero;
  }
  r25 = (unsigned char *) ((int) lerpPackedColor(0, sWaterColorFog, sOnePointZero / f1));
  vo = *((void ***) (((char *) arg0) + 0x2C58));
  ((void (*)(void **)) ((void **) vo[0])[4])(vo);
  DrawList_ResetAndBeginMode2(-1);
  vo = *((void ***) (((char *) arg0) + 0x2C58));
  vr = ((int (*)(void **)) ((void **) vo[0])[4])(vo);
  CpuLight_BeginIndirectPass(vr, *((int *) (((char *) arg0) + 0x2C54)), *((int *) (((char *) arg0) + 0x2C50)), (int) r25, lbl_8055CF74, sOnePointZero / (lbl_80564E20 * lbl_80564D78));
  CpuLight_DrawIndexedTriangles(verts, 0x400, ((char *) arg0) + 4, 0x1626);
  CpuLight_EndIndirectPass();
  DrawList_RestoreNormalMode();
  disableCpuLighting();
  DrawList_copyCurrentMatrix(&s[72]);
  ((void (*)(float *, float *, float *, float *)) DrawList_getViewParams)(&s[0], &s[1], &s[0], &s[0]);
  f8 = sNormMinMag;
  s[1] = s[1] + f8;
  s[36] = s[81] + (s[78] * s[1]);
  s[37] = s[82] + (s[79] * s[1]);
  s[38] = s[83] + (s[80] * s[1]);
  if (f8 <= s[76])
  {
    f8 = s[76];
  }
  s[31] = s[79];
  f8 = (s_waterSurfaceY - s[37]) / f8;
  f7 = s[75] * f8;
  f6 = s[36] + f7;
  f5 = s[76] * f8;
  f4 = s[37] + f5;
  f3 = s[77] * f8;
  f2 = s[38] + f3;
  s[33] = f6;
  s[34] = f4;
  s[35] = f2;
  s[30] = s[78];
  s[32] = s[80];
  s[31] = lbl_80564D90;
  s[12] = lbl_80564D90;
  s[13] = sOnePointZero;
  s[14] = lbl_80564D90;
  PSVECCrossProduct(&s[12], &s[30], &s[27]);
  for (i = 0; i < 6; i++)
  {
    idx[i] = ((unsigned short *) lbl_802FAC50)[i];
  }
  s[24] = s[33] + (s[27] * lbl_80564E24);
  s[25] = s[34] + (s[28] * lbl_80564E24);
  s[26] = s[35] + (s[29] * lbl_80564E24);
  s[23] = s[35] + (s[29] * lbl_80564E28);
  s[21] = s[33] + (s[27] * lbl_80564E28);
  s[22] = s[34] + (s[28] * lbl_80564E28);
  q = &s[96];
  i = 0;
  do
  {
    q[0] = (i & 1) ? s[21] : s[24];
    q[1] = (i & 1) ? s[22] : s[25];
    q[2] = (i & 1) ? s[23] : s[26];
    q[0] += s[75] * ((i & 2) ? lbl_80564E24 : lbl_80564D90);
    q[1] += s[76] * ((i & 2) ? lbl_80564E24 : lbl_80564D90);
    q[2] += s[77] * ((i & 2) ? lbl_80564E24 : lbl_80564D90);
    q[5] = lbl_80564D90;
    q[4] = lbl_80564D90;
    *((int *) (&q[3])) = sWaterColorSurface;
    i++;
    q += 6;
  }
  while (i < 4);
  DrawList_ResetAndBeginMode2(-1);
  DrawList_SubmitTriangles(&s[96], 4, idx, 6);
  DrawList_RestoreNormalMode();
}

#pragma pop
/* Getter: returns the 32-bit field at offset 0x8 of the given object (one of the
 * tiny accessors of this module, alongside getFloatField14's float field at 0x14). */
/* Get the int word at +0x8 of a texture-ref object (its second handle/id, alongside the texture reference at +0x4). */ int getFieldAt8(void *object) { return *(int *)((char *)object + 8); }

/* Getter: returns the float field at offset 0x14 of the given object. */
/* Returns the float field at offset 0x14 of the given object. */ float getFloatField14(void *object) { return *(float *)((char *)object + 0x14); }

/* Stub predicate: always reports "available" (returns 1) so callers proceed unconditionally. */
int alwaysAvailableStub(void) { return 1; }

/* Destructor-like cleanup: installs lbl_8034AE20 vtable, releases the ref-counted/owned handle at offset +4 when valid, and optionally frees the object. */
/* Deleting-destructor: restore the class vtable, release the owned texture reference at +4 (sentinel -2 = none), and free the object when shouldDelete. */ void *destroyTextureRefObject(void *object, int shouldDelete) {
    int textureRef;
#define VTable_8034AE20 lbl_8034AE20
#define ReleaseHandle releaseTextureRef
#define FreeObject fn_80128668

    if (object != 0) {
        textureRef = *(int *)((char *)object + 4);
        *(char **)object = VTable_8034AE20;
        if (textureRef != -2) {
            ReleaseHandle(textureRef);
        }
        if (shouldDelete > 0) {
            FreeObject(object);
        }
    }
    return object;
#undef VTable_8034AE20
#undef ReleaseHandle
#undef FreeObject
}

/* Empty vtable slot (+0xC) of the texture-ref handle class (vtable lbl_8034AE20,
 * between destroyTextureRefObject and getTextureRef): no behaviour in this build. */
void textureRefSlotCStub(void) {}

/* Getter: returns the owned handle stored at offset +4 of the given object. */
/* Getter method of the texture-ref object class: returns the owned texture handle stored at offset +4. */ int getTextureRef(void *object) {
    return *(int *)((char *)object + 4);
}

/* Constant getter: returns 1.0f (the original keeps it as a .sdata2 float, sOnePointZero). */
/* Constant getter: returns 1.0f (the original keeps it as a .sdata2 float, sOnePointZero). */ float getOnePointZero(void) {
    return 1.0f;
}

/* Reports the enabled flag (always 1) so callers treat this object as active. */ unsigned int getEnabledFlag(void) {
#define ENABLED_FLAG 1
    /* Constant-valued getter: reports the enabled flag so callers treat this object as active. */
    unsigned int enabled = ENABLED_FLAG;
    return enabled;
}

/* Return the WaterQuad object's initialization-state byte (0 = setup incomplete, 1 = initialized). */
/* Return the object's initialization-state byte at offset 0x2C5C (0 = setup incomplete, 1 = initialized). */ unsigned char getInitState(void *object) {
    return *((unsigned char *)object + 0x2C5C);
}

extern int getSceneEntryCount(void);
extern int createWaterQuad(void);
extern int isResourceRegistered();
extern int mrModelCreateFromPath(int, int, int);
extern void Abend_Log(const char *, ...);
extern char lbl_8034AD78[];
extern int sGenSurfModPath;
extern void GetPlayerCarIndex(int);
extern void *getCarRecord(void);
extern float sOnePointZero, sWaveRateBase, sWaveHeightCenter, sWaveHeightSpan;
extern float lbl_80564D90, sWaveRateRange;
