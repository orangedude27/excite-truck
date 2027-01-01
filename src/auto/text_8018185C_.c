#pragma cplusplus on
extern "C" {
float gCarTable[8];
float normalTruckParams[10];
float sDirtyTruckParams[8];
float alternateTruckParams[16];
}
#pragma cplusplus reset
extern const float lbl_80561CA0, lbl_80561CA4, lbl_80561CA8;
typedef struct { char pad[0xec]; signed char flag; } FlagStruct_8A654;
extern void fn_8017D160(void *, unsigned char *, unsigned char *, int *, int *, float);
extern float lbl_80561F54, lbl_80561F58, lbl_80561F5C, lbl_80561F60;
extern float lbl_80561F64, lbl_80561F68, lbl_80561F6C;
extern float lbl_80561D28, lbl_80561D34;
extern float lbl_80561E60, lbl_80561EE4;
extern const float lbl_80561CB0, lbl_80561CB4, lbl_80561CB8, lbl_80561CBC;
static inline void MultVecSR_inl(const float *m, const float *src, float *dst) {
    float x, y, z;
    if (src == dst) {
        x = src[0] * m[0] + src[1] * m[3] + src[2] * m[6];
        y = src[0] * m[1] + src[1] * m[4] + src[2] * m[7];
        z = src[0] * m[2] + src[1] * m[5] + src[2] * m[8];
        dst[0] = x; dst[1] = y; dst[2] = z;
    } else {
        dst[0] = src[0] * m[0] + src[1] * m[3] + src[2] * m[6];
        dst[1] = src[0] * m[1] + src[1] * m[4] + src[2] * m[7];
        dst[2] = src[0] * m[2] + src[1] * m[5] + src[2] * m[8];
    }
}
typedef struct V3 { float x, y, z; } V3;
typedef struct W3 { int a, b, c; } W3;
typedef struct M9 { V3 r[3]; } M9;
static inline void MultVecT_inl(const float *m, const float *src, float *dst) {
    float x, y, z;
    if (dst == src) {
        x = src[2] * m[2] + (src[0] * m[0] + src[1] * m[1]);
        y = src[2] * m[5] + (src[0] * m[3] + src[1] * m[4]);
        z = src[2] * m[8] + (src[0] * m[6] + src[1] * m[7]);
        dst[0] = x; dst[1] = y; dst[2] = z;
    } else {
        dst[0] = src[1] * m[1] + src[0] * m[0] + src[2] * m[2];
        dst[1] = src[1] * m[4] + src[0] * m[3] + src[2] * m[5];
        dst[2] = src[1] * m[7] + src[0] * m[6] + src[2] * m[8];
    }
}
// Code of main that had no source file yet: decomp.wtf gave it this one.
extern void getCCRecordBase();
// split_file divides it into the game's real files (file_status shows its range).
extern signed char sSharedVectorInitFlag;
#pragma cplusplus on
extern "C" bool lbl_8055A3B5;
#pragma cplusplus reset
extern int lbl_8055A3A4, lbl_8055A3A8, lbl_8055E4F0;
extern float lbl_8055E4D8, lbl_8055E4E8;
extern float lbl_80561CAC, lbl_80561CD0, lbl_80561CD4, lbl_80561CD8, lbl_80561CDC;
extern float lbl_80561CE0, lbl_80561CE4, lbl_80561CE8, lbl_80561CEC, lbl_80561CF0;
extern float lbl_80561CF4, lbl_80561CF8, lbl_80561CFC, lbl_80561D00, lbl_80561D04;
extern float lbl_80561D08, lbl_80561D0C, lbl_80561D10, lbl_80561D14, lbl_80561D18;
extern float lbl_80561D1C, lbl_80561D20, lbl_80561D24, lbl_80561D28, lbl_80561D2C;
extern float lbl_80561D30, lbl_80561D34;
extern float animLerpFraction, lbl_80561CCC, lbl_80561D9C, lbl_80561EF8;
extern int gFrameCount;
extern unsigned char lbl_8055E4F5;
extern double mslSqrt(float);
extern void fn_8018DA5C(void *, void *);
extern void fn_8018A9F0(void *, void *);
extern char lbl_803322B0[];
extern float lbl_80561CD4, lbl_80561CE0, lbl_80561CE4, lbl_80561CE8;
extern float lbl_80561CEC, lbl_80561CF0, lbl_80561CF4, lbl_80561CF8, lbl_80561CFC;
extern float lbl_80561D04, lbl_80561D08, lbl_80561D0C, lbl_80561D10, lbl_80561D14;
extern float lbl_80561D18, lbl_80561D1C, lbl_80561D20, lbl_80561D24, lbl_80561D28;
extern float lbl_80561D2C, lbl_80561D30;
extern int *getWeatherState(void);
extern int isE3DemoOptionSet(void);
extern void addFloatSliderRow(int, int, float, float, float);
extern int isDifficultySettingOn(void *);
extern char sSharedDefaultVector[];
extern float lbl_80561CDC;
extern float lbl_80561DE0;
extern float sWaveAmplitudeZ;
__declspec(section ".data") extern float s_floatEpsilon;
extern void *getRaceStateBlock(void);
extern int applyForceAtPointWrapper();
extern float sCurrentGameTime;
extern float lbl_80561D2C;
extern int createParticleSim(int, int);
extern int createParticleSimFromParams();
extern void *loadCarMesh(void *);
extern int destroyTexPatternAnimation(int);
extern void releaseCarMeshResource();
extern void *getRaceStateBlock(void);
extern void initializeVehiclePools(int, signed char);
extern void resetEffectRegistry(void);
extern void initTruckTuningParams(void);
extern void initTailHookNoop(void);
extern void addToggleRow(void *, void *);
extern unsigned char lbl_8055A3B6;
extern int gCarCount;
extern int lbl_8055E4D4;
extern unsigned char gLfoModeFlag;
extern unsigned char lbl_8055E4F6;
extern float lbl_80561CD8;
extern float lbl_80561D34;
extern char lbl_80332478[];
extern int lbl_8055A3AC;
extern int isDeitySlotFinished(int);
extern float gInvulnSoundTimers;
extern void CarStateCopyOut(int, void *);
extern void fn_8018F2C0(void *, void *);
extern void resetCarToDefaultAppearance(void *);
extern void noopStub(void *);
extern void fn_8017B2D0(void *, float, float, float, float);
extern void initVehicleMassRecords(int, void *, float);
extern void fillCarEntry();
extern void initCarEngineSound();
extern void Abend_Log(const char *, ...);
extern int carEntryArray, gCarStateRecords;
extern float lbl_80561CD0, lbl_80561D54, lbl_80561D58;
extern char lbl_803325E8[];

void resetHookNoop(void);
void __AXDSPInitCallback_801AFC38(void);
void destroyVehiclePools(void);
extern float gCarTable[];
extern float normalTruckParams[];
extern float sDirtyTruckParams[];
extern float alternateTruckParams[];
extern unsigned char gLfoModeFlag;
extern const float engineSoundRpmDivisor;
extern const float engineSoundCurveDivisor;
extern void computeEngineSoundCurve(void *, const float *);
extern void clearPhobImpulseState(void *);
extern void fn_8018A750(void *, int);
extern void Deity_launchPathFollowByIndex(int, int, int);
extern void fn_801BE400(int, float *, float);
extern void resetCarEngineSoundState(int, int);
extern void getGroundHeightAtAlias(void *, float, float);
extern void resetCameraFollowState(void *, int, int);
extern void applyWaveAnimationOffsets();
extern double fmodThunk(float, double); /* fmod: frame-time phase wrapped by a wave period */
extern double sWavePeriodZ, sWavePeriodY, sWavePeriodX; /* fmod divisors ~0.2, 0.14, 0.16 (z,y,x wave periods) */
extern float sWaveAmplitudeY, sWaveCenterY, sWaveAmplitudeX, sWaveCenterX, sPositionWaveScale; /* amplitudes 1954.35/1681.65, centres 0.07/0.08, position scale -227.25 */
typedef struct Mtx3x4Words { int value[12]; } Mtx3x4Words;
typedef struct PhysParamB {
    int w0, w1, w2, w3, w4, w5, w6, w7;
    int w8, w9, w10, w11, w12, w13, w14, w15;
    short unk40;
    short unk42;
    int unk44, unk48, unk4C;
} PhysParamB;
typedef struct PhysParamA {
    int unk00;
    unsigned char b0, b1, b2, b3, b4, b5, b6, b7;
    unsigned char b8, b9, b10, b11, b12, b13, b14, b15;
    unsigned char b16, b17, b18, b19, b20, b21, b22, b23;
    unsigned char b24, b25, b26, b27, b28, b29, b30, b31;
    unsigned char b32, b33, b34, b35, b36, b37, b38, b39;
    unsigned char b40, b41, b42, b43, b44, b45, b46, b47;
    unsigned char b48, b49, b50, b51, b52, b53, b54, b55;
    unsigned char b56, b57, b58, b59, b60, b61, b62, b63;
    unsigned char n0, n1, n2, n3, n4, n5, n6, n7;
    unsigned char n8, n9, n10, n11, n12, n13, n14, n15;
    unsigned char n16, n17, n18, n19, n20, n21, n22, n23;
    unsigned char n24, n25, n26, n27, n28, n29, n30, n31;
    int unk64, unk68, unk6C;
    unsigned char unk70;
    int unk74;
} PhysParamA;
typedef struct PhysRecord {
    unsigned char pad[0x18];
    float value;
    unsigned char pad2[8];
} PhysRecord;
typedef struct {
    unsigned char b[0x90];
} PhysBlob;
typedef struct {
    PhysRecord rec[4];
} PhysRecBlock;
typedef struct PhysStateScalars {
    float m0, m1, m2, m3, m4, m5, m6, m7;
    float m8, m9, m10, m11, m12, m13, m14, m15;
    float m16, m17, m18, m19, m20, m21, m22, m23;
    float m24, m25, m26, m27, m28, m29, m30, m31;
    PhysRecord rec[4];
    float g0, g1, g2, g3, g4, g5, g6;
    int t0, t1, t2;
} PhysStateScalars;
typedef struct PhysState {
    float m[32];
    PhysRecord rec[4];
    float g[7];
    int tail[3];
} PhysState;
#pragma cplusplus on
struct BA54Obj {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void *method6(float, float);
};
/* Collision shape group built by buildVehicleCollisionGroup (vtable sCollisionGroupVtable, tag 'GRUP'). */
struct CollisionGroupObj {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void unused5();
    virtual void unused6();
    virtual void unused7();
    virtual void unused8();
    virtual void unused9();
    virtual void unused10();
    virtual void unused11();
    virtual void unused12();
    virtual void unused13();
    virtual void method14(int);
    virtual void method15(int);
};
struct BA54CallObj {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void *method4();
};
#pragma cplusplus reset
#pragma scheduling invalid_target
void computeEngineSoundCurve(void *arg0, const float *arg1)
{
  float *out = (float *) arg0;
  register float slope1;
  float x;
  float y;
  float delta;
  float out10;
  float denom;
  float first;
  float second;
  float x2;
  float y2;
  float t;
  float temp;
  float temp2;
  float temp3;
  float temp4;
  float temp5;
  float temp6;
  temp4 = arg1[1];
  temp2 = temp4;
  out[6] = 1.35152f * arg1[5];
  x = temp2;
  out[7] = x;
  out[10] = arg1[3];
  x = (x > 1e-05f) ? (x) : (1e-05f);
  temp5 = arg1[3];
  temp3 = temp5;
  delta = out[7] - temp3;
  temp = 5252.0f * arg1[0];
  y = 1.35152f * (temp / x);
  first = 1.35152f * arg1[2];
  out[9] = 0.0f;
  denom = delta * delta;
  denom = (denom > 1e-05f) ? (denom) : (1e-05f);
  slope1 = (y - first) / denom;
  temp6 = first + (slope1 * (temp3 * temp3));
  out[0] = slope1;
  out[1] = out[6] + (((-2.0f) * slope1) * temp3);
  out[2] = temp6;
  out[8] = y / 8000.0f;
  out10 = out[10];
  x2 = arg1[4] - out10;
  y2 = x2 * x2;
  second = 1.35152f * (0.3f * arg1[2]);
  t = 1.35152f * arg1[2];
  y2 = (y2 > 0.0001f) ? (y2) : (0.0001f);
  second = (second - t) / y2;
  out[4] = out[6] + (((-2.0f) * second) * out10);
  out[3] = second;
  out[5] = t + (second * ((0, out10 * out10)));
}
#pragma scheduling on

/* Build the 6-float input bundle for computeEngineSoundCurve from one car's tuning
 * fields (the gCarTable entry's +0x32c block): two RPM-style values scaled by
 * "fieldScale" and normalized by the 746.0 / 1.35725 constants, two values scaled
 * by factorA/factorB and two raw values, then fit the engine-sound curve into dst.
 * `source` is the car object the tuning fields point into; this helper never reads it
 * directly (the caller, fillCarEntry, passes it only for the field pointers it derived). */
void buildCarEngineSoundCurve(void *dst, float * __restrict fields, void *source, float fieldScale, float factorA, float factorB) {
    float values[6];
    values[0] = (fields[0x54 / 4] * fieldScale) / engineSoundRpmDivisor;
    values[2] = (fields[0x50 / 4] * fieldScale) / engineSoundCurveDivisor;
    values[1] = fields[0x5C / 4] * factorB;
    values[3] = fields[0x58 / 4] * factorA;
    values[4] = fields[0x68 / 4];
    values[5] = fields[0x60 / 4];
    computeEngineSoundCurve(dst, values);
}
/* Return the truck's value at +0x2D8 scaled by tuning coefficient [6] from the dirty
 * parameter table (sDirtyTruckParams) when the truck's dirty flag (+0x259D) is set,
 * otherwise from the normal table (normalTruckParams). */
float getDirtyScaledTruckValue(void *truck) {
    float factor;
    if (*((unsigned char *)truck + 0x259d) != 0) factor = sDirtyTruckParams[6];
    else factor = normalTruckParams[6];
    return *((float *)((unsigned char *)truck + 0x2d8)) * factor;
}

/* Return the truck's field +0x2D0 plus a tuning offset chosen by state: the dirty-table
 * value sDirtyTruckParams[7] when the truck's dirty flag (+0x259D) is set, otherwise the
 * LFO-mode value alternateTruckParams[13] when gLfoModeFlag is set, otherwise
 * normalTruckParams[7]. Callers scale the result by a fixed tuning coefficient. */
float getLfoAwareTruckOffset(void *truck) {
    float tuningOffset;
    if (*((unsigned char *)truck + 0x259D) != 0) {
        tuningOffset = sDirtyTruckParams[7];
    } else if (gLfoModeFlag != 0) {
        tuningOffset = alternateTruckParams[13];
    } else {
        tuningOffset = normalTruckParams[7];
    }
    return *((float *)((unsigned char *)truck + 0x2D0)) + tuningOffset;
}
/* Return a truck tuning value from the alternate parameter table when the LFO mode flag is set, otherwise from the normal table. */
float getLfoAwareTruckTuningValue(void) {
    if (gLfoModeFlag) return alternateTruckParams[14];
    return normalTruckParams[2];
}

/* Return a truck tuning value from the alternate parameter table when the LFO mode flag is set, otherwise from the normal table. */
/* Return the truck speed tuning coefficient (alternateTruckParams[15] or normalTruckParams[3]) chosen by the LFO mode flag. */ float getLfoAwareTruckSpeedScale(void) {
#define alternateParams alternateTruckParams
#define normalParams    normalTruckParams
    if (gLfoModeFlag) return alternateParams[15];
    return normalParams[3];
#undef normalParams
#undef alternateParams
}

#pragma dont_inline getDirtyTruckBaseScale
/* Return truck tuning parameter [3] from the shared "dirty"/interpolated
 * parameter table sDirtyTruckParams; updateTruckDirtySpeed uses it as the base scale when
 * blending an object's value at +0x258C. */
/* Return truck tuning parameter [3] from the shared "dirty"/interpolated parameter table sDirtyTruckParams; updateTruckDirtySpeed uses it as the base scale when blending an object's value at +0x258C. */ float getDirtyTruckBaseScale(void) { return sDirtyTruckParams[3]; }

static inline void init_tuning_blocks_80181AFC(float *p, float *q, float *r) {
    p[0] = lbl_80561CD4;
    p[1] = lbl_80561CD8;
    p[2] = lbl_80561CDC;
    p[3] = lbl_80561CD0;
    p[6] = lbl_80561CD8;
    p[7] = lbl_80561CE0;
    p[8] = lbl_80561CE4;
    p[4] = lbl_80561CE8;
    p[5] = lbl_80561CE8;
    q[0] = lbl_80561CEC;
    q[1] = lbl_80561CD0;
    q[2] = lbl_80561CD8;
    q[3] = lbl_80561CD0;
    q[6] = lbl_80561CF0;
    q[7] = lbl_80561CE0;
    q[4] = lbl_80561CE8;
    r[0] = lbl_80561CF4;
    r[1] = lbl_80561CD8;
}

#pragma push
#pragma processor 750
#pragma scheduling 603
#pragma pool_strings off
#pragma readonly_strings off
#pragma cplusplus on
extern "C" void initTruckTuningParams(void)
{
    int isE3;
    float turboBurn;

    if (lbl_8055A3B5) {
        normalTruckParams[0] = lbl_80561CD4;
        normalTruckParams[1] = lbl_80561CD8;
        normalTruckParams[2] = lbl_80561CDC;
        normalTruckParams[3] = lbl_80561CD0;
        normalTruckParams[6] = lbl_80561CD8;
        normalTruckParams[7] = lbl_80561CE0;
        normalTruckParams[8] = lbl_80561CE4;
        normalTruckParams[4] = lbl_80561CE8;
        normalTruckParams[5] = lbl_80561CE8;
        sDirtyTruckParams[0] = lbl_80561CEC;
        sDirtyTruckParams[1] = lbl_80561CD0;
        sDirtyTruckParams[2] = lbl_80561CD8;
        sDirtyTruckParams[3] = lbl_80561CD0;
        sDirtyTruckParams[6] = lbl_80561CF0;
        sDirtyTruckParams[7] = lbl_80561CE0;
        sDirtyTruckParams[4] = lbl_80561CE8;
        (&lbl_8055E4E8)[0] = lbl_80561CF4;
        (&lbl_8055E4E8)[1] = lbl_80561CD8;
    }

    addFloatSliderRow((int)"Bad landing bounce time", (int)&lbl_8055E4F0, lbl_80561CAC, lbl_80561CF8, lbl_80561CFC);
    addFloatSliderRow((int)"Offroad speed factor", (int)&lbl_8055A3A4, lbl_80561D00, lbl_80561CD0, lbl_80561D00);
    addFloatSliderRow((int)"Water speed factor", (int)&lbl_8055A3A8, lbl_80561D00, lbl_80561CD0, lbl_80561D00);

    isE3 = isE3DemoOptionSet();
    turboBurn = lbl_80561D08 * (isE3 ? lbl_80561D04 : lbl_80561CD0);

    if (lbl_8055A3B5) {
        alternateTruckParams[0] = lbl_80561D0C * (isE3 ? lbl_80561CF0 : lbl_80561CD0);
        alternateTruckParams[1] = lbl_80561D00 * (isE3 ? lbl_80561CF0 : lbl_80561CD0);
        alternateTruckParams[2] = lbl_80561CD8;
        alternateTruckParams[3] = turboBurn;
        alternateTruckParams[4] = lbl_80561CD0;
        alternateTruckParams[5] = lbl_80561D10;
        alternateTruckParams[6] = lbl_80561D04;
        alternateTruckParams[7] = lbl_80561CAC;
        alternateTruckParams[8] = lbl_80561D14;
        alternateTruckParams[10] = lbl_80561CDC;
        alternateTruckParams[9] = lbl_80561CD0;
        alternateTruckParams[11] = lbl_80561D18;
        alternateTruckParams[12] = lbl_80561CD0;
        alternateTruckParams[14] = lbl_80561CD0;
        alternateTruckParams[15] = lbl_80561CDC;
        alternateTruckParams[13] = lbl_80561D1C;
        lbl_8055E4D8 = lbl_80561D20;
    }

    if (*((int *)((char *)getRaceStateBlock() + 4)) & 0x100000) {
        addFloatSliderRow((int)"OK-Landing Min Air-time Required", (int)&normalTruckParams[1], lbl_80561CAC, lbl_80561CF0, lbl_80561D00);
        addFloatSliderRow((int)"OK-Landing Max Speed", (int)&normalTruckParams[7], lbl_80561D24, lbl_80561D28, lbl_80561CF8);
        addFloatSliderRow((int)"OK-Landing Boost Strength", (int)&normalTruckParams[6], lbl_80561CFC, lbl_80561CEC, lbl_80561CFC);
        addFloatSliderRow((int)"OK-Landing Boost Time =", (int)&normalTruckParams[3], lbl_80561CAC, lbl_80561D2C, lbl_80561CFC);
        addFloatSliderRow((int)"OK-Landing Boost Time += (Air-time X", (int)&normalTruckParams[2], lbl_80561CAC, lbl_80561D2C, lbl_80561CFC);
        addFloatSliderRow((int)"OK Landing Max Boost Time", (int)&normalTruckParams[0], lbl_80561CD0, lbl_80561D30, lbl_80561CD0);
    }

    if (*((int *)((char *)getRaceStateBlock() + 4)) & 0x80000) {
        addFloatSliderRow((int)"TEMP fade rate (ground)", (int)&alternateTruckParams[0], lbl_80561CAC, lbl_80561CD8, lbl_80561D0C);
        addFloatSliderRow((int)"TEMP fade rate (air)", (int)&alternateTruckParams[1], lbl_80561CAC, lbl_80561CD8, lbl_80561D0C);
        addFloatSliderRow((int)"TEMP burn rate", (int)&alternateTruckParams[3], lbl_80561CAC, lbl_80561CD8, lbl_80561D0C);
        addFloatSliderRow((int)"Boost strength", (int)&alternateTruckParams[5], lbl_80561CFC, lbl_80561CEC, lbl_80561CFC);
        addFloatSliderRow((int)"Overheat time", (int)&alternateTruckParams[8], lbl_80561CAC, lbl_80561D34, lbl_80561CFC);
        addFloatSliderRow((int)"Overheat braking", (int)&alternateTruckParams[10], lbl_80561CAC, lbl_80561CD0, lbl_80561D00);
        addFloatSliderRow((int)"Overheat throttle", (int)&alternateTruckParams[9], lbl_80561CAC, lbl_80561CD0, lbl_80561D00);
        addFloatSliderRow((int)"Overheat target speed", (int)&alternateTruckParams[11], lbl_80561CAC, lbl_80561CE0, lbl_80561CF8);
        addFloatSliderRow((int)"Nonboost slowdown", (int)&alternateTruckParams[12], lbl_80561CAC, lbl_80561D34, lbl_80561CFC);
    }

    if (isDifficultySettingOn((void *)"unlimited_turbo")) {
        alternateTruckParams[3] = lbl_80561CAC;
    } else {
        alternateTruckParams[3] = turboBurn;
    }

    lbl_8055A3B5 = 0;
}
#pragma opt_propagation reset
#pragma pop
extern float lbl_80561D38;
extern float lbl_80561D3C;
extern float lbl_80561D0C;
extern float lbl_80561CFC;
extern float randFloatInRange(int, float, float);
extern float getCarStateFadeLevel(int);
extern void carStateFadeColors(int, float);
#pragma push
#pragma processor 750
#pragma dont_inline on
/* Clamps an object's value to a random threshold when it exceeds two sampled bounds, reducing it by the second threshold. */
/* Fades the car's palette colors by the overshoot when its state value at +0x294 exceeds both a random high and a random low threshold. */ void updateCarColorFade(int carState) {
    float highThresholdMin = 0.6f;
    float highThresholdMax = 0.85f;
    float stateValue;
    float highThreshold;
    float lowThreshold;
    highThreshold = randFloatInRange(4, highThresholdMin, highThresholdMax);
    lowThreshold = randFloatInRange(4, lbl_80561D0C, lbl_80561CFC);
    stateValue = getCarStateFadeLevel(carState);
    if ((stateValue > highThreshold) && (stateValue > lowThreshold))
        carStateFadeColors(carState, stateValue - lowThreshold);
}
/* Car-system init: clear the car count, store the AXFX LFO mode, initialize the vehicle pools and car tables, then reset the related flags. */ void initVehicleAndAudioState(void) {
    /* Reset vehicle/audio state, read AXFX LFO config mode, and initialize related subsystems. */
    unsigned int lfoConfig = *(unsigned int *)((unsigned char *)getRaceStateBlock() + 4);
    unsigned int lfoMode = (lfoConfig >> 19) & 1;

    gCarCount = 0;
    gLfoModeFlag = (unsigned char)lfoMode;
    ((void (*)(int, unsigned int))initializeVehiclePools)(8, lfoMode);
    resetEffectRegistry();
    lbl_8055E4D4 = 1;
    initTruckTuningParams();

    if (lbl_8055A3B6 != 0) {
        *(float *)&gInvulnSoundTimers = lbl_80561D34;
        *((float *)&gInvulnSoundTimers + 1) = lbl_80561CD8;
    }

    lbl_8055A3B6 = 0;
    addToggleRow(&lbl_80332478, &lbl_8055A3AC);
    lbl_8055E4F6 = 0;
    initTailHookNoop();
}
#pragma pop
/* Global-teardown step: run the (currently empty) reset hook, clear the
 * DSP-init flag, and free the physics allocation pools. */
/* Global-teardown step: run the (currently empty) reset hook, clear the DSP-init flag, and free the physics allocation pools. */ void teardownAudioAndPhysics(void) {
    resetHookNoop();
    __AXDSPInitCallback_801AFC38();
    destroyVehiclePools();
}

/* Create a carelmgr and a second one from its result (two allocations with vtables installed). */ void createCarelemgrPair(void* alarm) {
    /* Alarm callback: allocate the two "carelmgr" objects and install their vtables. */
    createCarelemgrSecond(createCarelmgr(alarm));
}

extern int fn_80128668(void);
extern void updateNodeTransform(int, int, int, int, int, int, int);
extern void resetObjectFully(void *);
extern void resetVehicleState(void *);
extern int getRequestedPhysicsMode(void);
extern void updateCarColorFade(int);
extern void packCarColorState();
extern void CarStateCopyOut(int, void *);
extern void CarStateCopyIn(int, void *);
extern void constructPhob(void);
extern void initVehicleSlot(void *);
extern char sCarBaseVTable[];
extern int gCarCount;
/* Construct/init an object: initialize base state, install vtable, initialize per-instance data, and register it in the global instance list. */
/* Construct/init a car object: run base init, install the base vtable, clear its id field, initialize per-instance state, and register it in the global car list. */ void *constructCarBase(void *object) {
    unsigned char *objectBytes = (unsigned char *)object;
    constructPhob();
    *(int **)objectBytes = (int *)sCarBaseVTable;
    *(short *)(objectBytes + 0x2B4) = -1;
    initVehicleSlot(sCarBaseVTable);
    ((void **)gCarTable)[gCarCount++] = object;
    return object;
}

extern int getCarResource(char *);
extern void *findCarStateEntry(int);
extern int isAlternateModeEnabled(void);
extern void boundedSprintf(char *, long, char *, ...);
extern void *getValueFile(void *);
extern void releaseValueFile(void *);
extern void fn_80279F58(void *, void *);
extern void *getCarSetupTweakMatrix(void *);
extern void applyCarSetupTweaks(void *, void *);
extern void initPhobBody(void *, void *, float, float);
extern void registerVehicleInObjectTable(void *, int);
extern int initDeitySlotAtIndex(int, void *);
extern void amasterForwardAndScaleTuning(int, void *);
extern void getDriverVehicleTuning(void *, int);
extern void *getVehicleByNumber(int);
extern void beginListenerContexts(int);
extern int createEngineSoundCollection(void *, int);
extern int SquealSound_create(void *);
extern int CarSound_create(void *);
extern void fn_8018C5A0(void *, void *);
extern void loadCarRenderResources(void *, void *);
extern void noopCarBuildHook(void);
extern void buildVehicleCollisionGroup(void *);
extern float lbl_80561D40, lbl_80561D44, lbl_80561D48, lbl_80561D4C, lbl_80561D50;
extern float lbl_80561D5C, lbl_80561D60, lbl_80561D64;
extern char lbl_8055A3B8[], lbl_8055A3C0[], lbl_8055A3C8[];
extern char lbl_8055A3D0[], lbl_8055A3D8[], lbl_8055A3E0[];
extern unsigned char lbl_8055E4F7;
extern void *memcpy(void *, const void *, unsigned int);
/* Full per-vehicle initialization (car or truck): copies the setup block (arg1) into
 * the vehicle object (arg0), reads chassis/value-file tuning for the body and wheels,
 * builds the physics state (fn_80279F58 + applyCarSetupTweaks), initializes the Phob
 * body, registers the vehicle in the deity slot and object table, seeds the wheel/
 * suspension records, creates the engine/squeal/car sound collections and resets the
 * vehicle state.  Called from initCameraState and the race-build units. */
void initVehicleFromSetup(void *arg0, void *arg1) {
    unsigned char *a = (unsigned char *)arg0;
    register unsigned char *b = (unsigned char *)arg1;
    void *node;
    V3 in, out1, out2;
    char path[0x50];
    PhysStateScalars state;
    unsigned char c0, c1;
    void *cfg, *chassis, *obj;
    int w0, w1, v, i, isPcar, flag;
#define BCPY(OFF) c1 = *(unsigned char *)(b + OFF); c0 = *(unsigned char *)(b + OFF + 1); \
    *(unsigned char *)(a + OFF + 0x88) = (int)c1; *(unsigned char *)(a + OFF + 0x89) = c0;
    *(unsigned char *)(a + 0x2680) = 0;
    *(int *)(a + 0x59C) = *(int *)(b + 0xE4);
    *(int *)(a + 0x5A4) = *(int *)(b + 0xE8);
    v = *(int *)(b + 0xDC);
    *(int *)(a + 0x5A0) = v;
    if (!v) *(int *)(a + 0x5A0) = 0x0FF807FF;
    if (*(int *)((unsigned char *)getRaceStateBlock() + 4) & 0x400)
        *(int *)(a + 0x5A0) |= 0x80000000;
    *(int *)(a + 0x1EC) = *(int *)(b + 0xE0);
    *(int *)(a + 0x1F0) = *(int *)(b + 0x68);
    BCPY(0x6C) BCPY(0x6E) BCPY(0x70) BCPY(0x72) BCPY(0x74) BCPY(0x76)
    BCPY(0x78) BCPY(0x7A) BCPY(0x7C) BCPY(0x7E) BCPY(0x80) BCPY(0x82)
    BCPY(0x84) BCPY(0x86) BCPY(0x88) BCPY(0x8A) BCPY(0x8C) BCPY(0x8E)
    BCPY(0x90) BCPY(0x92) BCPY(0x94) BCPY(0x96) BCPY(0x98) BCPY(0x9A)
    BCPY(0x9C) BCPY(0x9E) BCPY(0xA0) BCPY(0xA2) BCPY(0xA4) BCPY(0xA6)
    BCPY(0xA8) BCPY(0xAA)
    BCPY(0xAC) BCPY(0xAE) BCPY(0xB0) BCPY(0xB2) BCPY(0xB4) BCPY(0xB6)
    BCPY(0xB8) BCPY(0xBA) BCPY(0xBC) BCPY(0xBE) BCPY(0xC0) BCPY(0xC2)
    BCPY(0xC4) BCPY(0xC6) BCPY(0xC8) BCPY(0xCA)
#undef BCPY
    *(int *)(a + 0x254) = *(int *)(b + 0xCC);
    *(int *)(a + 0x258) = *(int *)(b + 0xD0);
    *(int *)(a + 0x25C) = *(int *)(b + 0xD4);
    *(unsigned char *)(a + 0x260) = *(unsigned char *)(b + 0xD8);
    *(int *)(a + 0x264) = *(int *)(b + 0xDC);
    *(int *)(a + 0x26C) = getCarResource((char *)(a + 0x234));
    w1 = *(int *)(b + 0x18); w0 = *(int *)(b + 0x1C);
    *(int *)(a + 0x274) = (int)w1; *(int *)(a + 0x278) = w0;
    w1 = *(int *)(b + 0x20); w0 = *(int *)(b + 0x24);
    *(int *)(a + 0x27C) = w1; *(int *)(a + 0x280) = w0;
    w1 = *(int *)(b + 0x28); w0 = *(int *)(b + 0x2C);
    *(int *)(a + 0x284) = (unsigned)w1; *(int *)(a + 0x288) = w0;
    w1 = *(int *)(b + 0x30); w0 = *(int *)(b + 0x34);
    *(int *)(a + 0x28C) = w1; *(int *)(a + 0x290) = w0;
    w1 = *(int *)(b + 0x38); w0 = *(int *)(b + 0x3C);
    *(int *)(a + 0x294) = w1; *(int *)(a + 0x298) = w0;
    w1 = *(int *)(b + 0x40); w0 = *(int *)(b + 0x44);
    *(int *)(a + 0x29C) = w1; *(int *)(a + 0x2A0) = w0;
    w1 = *(int *)(b + 0x48); w0 = *(int *)(b + 0x4C);
    *(int *)(a + 0x2A4) = w1; *(int *)(a + 0x2A8) = w0;
    *(int *)(a + 0x2AC) = *(int *)(b + 0x50);
    *(int *)(a + 0x2B0) = *(int *)(b + 0x54);
    *(int *)(a + 0x2B8) = *(int *)(b + 0x5C);
    *(short *)(a + 0x2B4) = *(short *)(b + 0x58);
    *(int *)(a + 0x2C0) = *(int *)(b + 0x64);
    *(int *)(a + 0x2BC) = *(int *)(b + 0x60);
    *(int *)(a + 0x328) = (int)findCarStateEntry(*(int *)(a + 0x25C));
    if (isAlternateModeEnabled() == 0) *(int *)(a + 0x328) = 0;
    boundedSprintf(path, 0x50, lbl_803322B0 + 0x1D8, (char *)(a + 0x234));
    cfg = getValueFile(path);
    chassis = ((void *(*)(void *, char *))(*(void ***)cfg)[2])(cfg, lbl_8055A3B8);
    *(float *)(a + 0x5B4) = ((float (*)(void *, char *, float))(*(void ***)chassis)[10])(chassis, lbl_803322B0 + 0x1EC, lbl_80561CAC);
    *(float *)(a + 0x5B8) = ((float (*)(void *, char *, float))(*(void ***)chassis)[10])(chassis, lbl_803322B0 + 0x200, lbl_80561CAC);
    ((void (*)(V3 *, void *, char *))(*(void ***)chassis)[13])(&out2, chassis, lbl_803322B0 + 0x214);
    *(float *)(a + 0x5C8) = out2.y;
    *(float *)(a + 0x5C4) = out2.x;
    *(float *)(a + 0x5CC) = out2.z;
    *(float *)(a + 0x5D4) = out2.y + lbl_80561D44;
    *(float *)(a + 0x5D0) = out2.x * lbl_80561D40;
    in.y = *(float *)(a + 0x5D4);
    *(float *)(a + 0x5D8) = out2.z;
    in.x = *(float *)(a + 0x5D0);
    in.z = *(float *)(a + 0x5D8);
    ((void (*)(V3 *, void *, char *, V3 *))(*(void ***)chassis)[14])(&out1, chassis, lbl_803322B0 + 0x220, &in);
    *(float *)(a + 0x5D0) = out1.x;
    *(float *)(a + 0x5D4) = out1.y;
    *(float *)(a + 0x5C8) = *(float *)(a + 0x5C8) * lbl_80561D48;
    *(float *)(a + 0x5C4) = *(float *)(a + 0x5C4) * lbl_80561D48;
    *(float *)(a + 0x5CC) = *(float *)(a + 0x5CC) * lbl_80561D48;
    *(float *)(a + 0x5D0) = out1.x * lbl_80561D48;
    *(float *)(a + 0x5D4) = out1.y * lbl_80561D48;
    *(float *)(a + 0x5D8) = out1.z * lbl_80561D48;
    *(float *)(a + 0x5C0) = lbl_80561D4C * ((float (*)(void *, char *, float))(*(void ***)chassis)[9])(chassis, lbl_803322B0 + 0x234, out1.y * lbl_80561D48);
    if (((int (*)(void *, char *))(*(void ***)chassis)[3])(chassis, lbl_803322B0 + 0x258) != 0)
        flag = ((int (*)(void *, char *, char *))(*(void ***)chassis)[21])(chassis, lbl_803322B0 + 0x258, lbl_803322B0 + 0x240);
    else flag = 1;
    *(int *)(a + 0x5E8) = flag;
    getDriverVehicleTuning(a + 0x2C4, *(int *)(a + 0x25C));
    amasterForwardAndScaleTuning(*(int *)(b + 0xE0), a + 0x2C4);
    obj = getVehicleByNumber(*(int *)(a + 0x25C));
    *(unsigned char *)(a + 0x25C0) = (*(unsigned int *)((unsigned char *)obj + 0xA0) >> 2) & 1;
    fn_80279F58((void *)&state, cfg);
    applyCarSetupTweaks((void *)&state, getCarSetupTweakMatrix(a + 0x234));
    state.m0 = state.m0 * *(float *)(a + 0x2EC);
    state.g0 = state.g0 * (lbl_80561CDC * (*(float *)(a + 0x2F4) + *(float *)(a + 0x2F8)));
    state.g1 = state.g1 * *(float *)(a + 0x2FC);
    for (i = 0; i < 4; i++) {
        *(float *)(a + 0x23E8 + i * 0x74) = *(float *)(b + 0x10C + i * 4);
        obj = ((void *(*)(void *, char *))(*(void ***)cfg)[2])(cfg, (i == 0 || (int)i == 1) ? lbl_8055A3C0 : lbl_8055A3C8);
        *(float *)(a + 0x23EC + i * 0x74) = lbl_80561D48 * ((float (*)(void *, char *, float))(*(void ***)obj)[10])(obj, lbl_803322B0 + 0x268, lbl_80561D50) - *(float *)(a + 0x23E8 + (unsigned)i * 0x74);
        state.rec[i].value = *(float *)(a + 0x23E8 + i * 0x74);
    }
    *(float *)(b + 0x8) = state.m0 / lbl_80561D54;
    *(float *)(b + 0xC) = state.m1 / lbl_80561D58;
    *(float *)(b + 0x10) = state.m2 / lbl_80561D58;
    *(float *)(b + 0x14) = state.m3 / lbl_80561D58;
    initPhobBody(a, b, lbl_80561D58, state.m0);
    *(int *)(a + 0x270) = initDeitySlotAtIndex(*(int *)(a + 0x1EC), a);
    registerVehicleInObjectTable(a, *(int *)(a + 0x1EC));
    *(float *)(a + 0x5AC) = -(lbl_80561D48 * ((float (*)(void *, char *, float))(*(void ***)chassis)[10])(chassis, lbl_8055A3D0, lbl_80561CAC));
    *(float *)(a + 0x5B0) = state.g6;
    *(float *)(a + 0x5A8) = lbl_80561D5C;
    if ((unsigned int)(*(int *)((unsigned char *)getRaceStateBlock() + 4) - 0x180000) != 0x201)
        *(float *)(a + 0x5A8) = lbl_80561D60 * (*(float *)(a + 0x2C8) + ((float (*)(void *, char *, float))(*(void ***)chassis)[10])(chassis, lbl_803322B0 + 0x278, *(float *)(a + 0x5A8)));
    else if (lbl_8055E4F7 == 0) {
        lbl_8055E4F7 = 1;
        Abend_Log(lbl_8055A3D8, lbl_803322B0 + 0x288);
    }
    *(float *)(a + 0x5DC) = ((float (*)(void *, char *, float))(*(void ***)chassis)[10])(chassis, lbl_803322B0 + 0x2B4, lbl_80561CAC);
    *(float *)(a + 0x5E0) = ((float (*)(void *, char *, float))(*(void ***)chassis)[10])(chassis, lbl_803322B0 + 0x2C4, *(float *)(a + 0x5DC));
    *(float *)(a + 0x30) = *(float *)&state.t0;
    *(float *)(a + 0x38) = *(float *)&state.t2;
    *(signed char *)(a + 0x26E0) = ((signed char (*)(void *, char *, int))(*(void ***)chassis)[12])(chassis, lbl_8055A3E0, 0);
    *(float *)(a + 0x34) = *(float *)&state.t1;
    noopStub(a);
    if (*(int *)(a + 0x10) == 0x41434152) state.m11 = lbl_80561D64;
    *(float *)(a + 0x32C) = state.m0; *(float *)(a + 0x330) = state.m1;
    *(float *)(a + 0x334) = state.m2; *(float *)(a + 0x338) = state.m3;
    *(float *)(a + 0x33C) = state.m4; *(float *)(a + 0x340) = state.m5;
    *(float *)(a + 0x344) = state.m6; *(float *)(a + 0x348) = state.m7;
    *(float *)(a + 0x34C) = state.m8; *(float *)(a + 0x350) = state.m9;
    *(float *)(a + 0x354) = state.m10; *(float *)(a + 0x358) = state.m11;
    *(float *)(a + 0x35C) = state.m12; *(float *)(a + 0x360) = state.m13;
    *(float *)(a + 0x364) = state.m14; *(float *)(a + 0x368) = state.m15;
    *(float *)(a + 0x36C) = state.m16; *(float *)(a + 0x370) = state.m17;
    *(float *)(a + 0x374) = state.m18; *(float *)(a + 0x378) = state.m19;
    *(float *)(a + 0x37C) = state.m20; *(float *)(a + 0x380) = state.m21;
    *(float *)(a + 0x384) = state.m22; *(float *)(a + 0x388) = state.m23;
    *(float *)(a + 0x38C) = state.m24; *(float *)(a + 0x390) = state.m25;
    *(float *)(a + 0x394) = state.m26; *(float *)(a + 0x398) = state.m27;
    *(float *)(a + 0x39C) = state.m28; *(float *)(a + 0x3A0) = state.m29;
    *(float *)(a + 0x3A4) = state.m30; *(float *)(a + 0x3A8) = state.m31;
    *(float *)(a + 0x43C) = state.g0; *(float *)(a + 0x440) = state.g1;
    *(PhysRecBlock *)(a + 0x3AC) = *(PhysRecBlock *)state.rec;
    *(float *)(a + 0x444) = state.g2; *(float *)(a + 0x448) = state.g3;
    *(float *)(a + 0x454) = state.g6;
    *(float *)(a + 0x44C) = state.g4; *(float *)(a + 0x450) = state.g5;
    *(int *)(a + 0x458) = state.t0; *(int *)(a + 0x45C) = state.t1; *(int *)(a + 0x460) = state.t2;
    i = 0;
    loop_goto_1:
    if ((unsigned)i < 0x20)
    {
        *(float *)(a + 0x464 + i * 4) = *(float *)(a + 0x32C + i * 4);
        i++;
        goto loop_goto_1;
    }
    *(PhysRecBlock *)(a + 0x4E4) = *(PhysRecBlock *)(a + 0x3AC);
    for (i = 0; i < 7; i++) *(float *)(a + 0x574 + i * 4) = *(float *)(a + 0x43C + i * 4);
    *(int *)(a + 0x590) = *(int *)(a + 0x458); *(int *)(a + 0x594) = *(int *)(a + 0x45C); *(int *)(a + 0x598) = *(int *)(a + 0x460);
    ((void (*)(int, void *, int, int, float, float, float, float, float, float))initVehicleMassRecords)(*(int *)(a + 0x1EC), a + 0x32C, *(int *)(a + 0x45C), *(int *)(a + 0x458), *(float *)(a + 0x450), *(float *)(a + 0x44C), *(float *)(a + 0x448), *(float *)(a + 0x444), *(float *)(a + 0x440), *(float *)(a + 0x43C));
    node = 0;
    getCCRecordBase(*(int *)(a + 0x1EC), &node);
    *(float *)(a + 0x2450) = ((float *)node)[4]; *(float *)(a + 0x2454) = ((float *)node)[5]; *(float *)(a + 0x2458) = ((float *)node)[6];
    *(float *)(a + 0x23DC) = ((float *)node)[0]; *(float *)(a + 0x23E0) = ((float *)node)[1]; *(float *)(a + 0x23E4) = ((float *)node)[2];
    *(float *)(a + 0x24C4) = ((float *)node)[8]; *(float *)(a + 0x24C8) = ((float *)node)[9]; *(float *)(a + 0x24CC) = ((float *)node)[10];
    *(float *)(a + 0x2538) = ((float *)node)[12]; *(float *)(a + 0x253C) = ((float *)node)[13]; *(float *)(a + 0x2540) = ((float *)node)[14];
    ((void (*)(void *, void *))noopCarBuildHook)(a, b);
    fn_8018C5A0(a, b);
    ((void (*)(void *, void *))buildVehicleCollisionGroup)(a, b);
    loadCarRenderResources(a, b);
    isPcar = *(int *)(b) == 0x50434152;
    *(int *)(a + 0x257C) = createEngineSoundCollection(a, *(int *)(b));
    if ((unsigned)isPcar) *(int *)(a + 0x2580) = SquealSound_create(a); else *(int *)(a + 0x2580) = 0;
    *(int *)(a + 0x2584) = CarSound_create(a);
    beginListenerContexts(*(int *)(a + 0x1EC));
    releaseValueFile(cfg);
    flag = 0;
    if (isPcar && isDifficultySettingOn(lbl_803322B0 + 0x2D8) != 0) flag = 1;
    *(signed char *)(a + 0x25C8) = flag;
    if ((unsigned int)(*(int *)((unsigned char *)getRaceStateBlock() + 4) - 0x180000) == 0x304)
        *(signed char *)(a + 0x25C8) = 1;
    resetVehicleState(a);
}

extern void *operatorNew(int, const char *);
extern void MRModel_GetBoundingBox(void *, float *, float *, float *, float *, float *, float *);
extern void *createModelHandle(void *, const char *, int);
extern float *getModelHandlePosition(void *);
extern void destroyModelHandle(void *);
extern void *fn_801AE180(void);
extern void *initCollisionGroup(void *, void *, void *);
extern void fn_801A0258(void *, V3 *, V3 *, float, float, float, float, float);
extern void *initBoxShapeFromBounds(void *, void *, V3 *, void *, float, float, float, float, float);
extern void setGroupPrimaryShape(void *, void *);
extern void appendMeasuredChild(void *, void *);
extern char lbl_803325A0[], lbl_8055A3E8[], lbl_8055A3F0[];
extern float lbl_80561D40, lbl_80561D68, lbl_80561D6C, lbl_80561D70, lbl_80561D74, lbl_80561D78;
extern float lbl_80561D7C, lbl_80561D80, lbl_80561D84, lbl_80561D88, lbl_80561D8C;
extern char lbl_803325A0[], lbl_8055A3E8[8], lbl_8055A3F0[8];
#pragma push
#pragma processor 750
#pragma cplusplus on
/* Builds the vehicle's collision geometry: measures the model's bounding box, seeds
 * two push nodes from the rear-most handle, creates the collision group, adds the
 * per-corner box shapes and the primary box shape, and tags it PCAR (1) or truck (6). */
extern "C" void buildVehicleCollisionGroup(void *arg0) {
    struct PushNode { void *next; float values[9]; };
    struct Truck {
        char pad0[0x10];
        unsigned int tag;
        char pad14[0x1C];
        V3 pos;
        char frame[0x94];
        void *pushNodes;
        char padD4[0x114];
        unsigned char unk1E8;
        char pad1E9[7];
        int unk1F0;
        char pad1F4[0x74];
        CollisionGroupObj *group;
        char pad26C[0x330];
        void *model;
        char pad5A0[0x1C];
        float rearZ;
    };
#define self ((Truck *)arg0)
    float minX = 0.0f, maxX = 0.0f, minY = 0.0f;
    float maxY = 0.0f, minZ = 0.0f, maxZ = 0.0f;
    V3 pos;
    V3 sizeB, sizeA, sizeC;
    V3 center;
    V3 nodeA, nodeB;
    V3 d0, d1, d2, d3, d4, d5, d6, d7, d8, d9, d10, d11;
    V3 q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11;
    float mass = lbl_80561D68;
    float f30 = lbl_80561CB8;
    float f29 = lbl_80561D6C;
    float f28 = 0.5f / f29;
    void *handle;
    float *v;
    PushNode *node;
    void *obj;
    void *obj2;
    float z27, y26, x25, x24, y23, hy, hz, z20, y19, x18, z17, y16, x15, z14;
    float x, y, z, m, half, zero, off;

    MRModel_GetBoundingBox(self->model, &minX, &maxX, &minY, &maxY, &minZ, &maxZ);
    handle = createModelHandle(self->model, lbl_8055A3E8, -1);
    if (handle != 0) {
        v = getModelHandlePosition(handle);
        nodeA.z = v[2];
        nodeA.x = v[0];
        nodeA.y = 0.1016f + (maxY + self->pos.y);
        node = (PushNode *)fn_801AE180();
        node->values[0] = nodeA.x;
        node->values[1] = nodeA.y;
        node->values[2] = nodeA.z;
        node->values[3] = 2.0f * mass;
        node->values[4] = 0.5f;
        node->values[6] = 0.0f; node->values[7] = 0.0f; node->values[8] = 0.0f;
        node->values[5] = 0.0f;
        node->next = self->pushNodes; self->pushNodes = node;
        nodeB.z = v[2];
        nodeB.y = 0.1016f + (maxY + self->pos.y);
        nodeB.x = -v[0];
        node = (PushNode *)fn_801AE180();
        node->values[0] = nodeB.x;
        node->values[1] = nodeB.y;
        node->values[2] = nodeB.z;
        node->values[3] = 2.0f * mass;
        node->values[4] = 0.5f;
        node->values[6] = 0.0f; node->values[7] = 0.0f; node->values[8] = 0.0f;
        node->values[5] = 0.0f;
        node->next = self->pushNodes; self->pushNodes = node;
        destroyModelHandle(handle);
    }
    minY = minY > lbl_80561D40 ? minY : lbl_80561D40;
    pos = self->pos;
    minX += pos.x;
    maxX += pos.x;
    minY += pos.y;
    maxY += pos.y;
    minZ += pos.z;
    maxZ += pos.z;
    if (self->unk1F0 == 0x54 && !(*(int *)((char *)getRaceStateBlock() + 4) & 0x1000)) {
        maxZ -= lbl_80561D74;
    }
    self->rearZ = maxZ;
    obj = operatorNew(0x184, lbl_803325A0);
    if (obj != 0) {
        obj = initCollisionGroup(obj, self->frame, self);
    }
    self->group = (CollisionGroupObj *)obj;

    sizeB.x = 0.7f; sizeB.y = 0.1f; sizeB.z = 1.0f;
    sizeA.x = 0.7f; sizeA.y = 0.1f; sizeA.z = 1.0f;
    sizeC.x = 0.7f; sizeC.y = 0.1f; sizeC.z = 1.0f;

    x25 = maxX - 0.45f;
    y26 = 0.45f + minY;
    z27 = maxZ - 0.45f;
    hy = 0.5f * (maxY - minY);
    x24 = 0.8f * x25;
    y23 = 0.36f + minY;
    hz = 0.5f * (minZ + maxZ);
    z20 = 0.5f * (z27 + hz);
    x18 = maxX - hy;
    y19 = minY + hy;
    x15 = maxX - lbl_80561D88;
    y16 = lbl_80561D88 + minY;
    z17 = lbl_80561D88 + minZ;
    z14 = 0.5f * (z17 + hz);

    q0.x = -x24; q0.y = lbl_80561D8C + y23; q0.z = z27;
    { __typeof__(self->pos.x) __load_first = self->pos.x; d0.x = q0.x - __load_first; } d0.y = q0.y - self->pos.y; d0.z = q0.z - self->pos.z;
    fn_801A0258(self->group, &d0, &sizeA, 0.36f, mass, f30, f29, f28);
    q1.x = 0.0f; q1.y = lbl_80561D8C + y23; q1.z = z27;
    d1.x = q1.x - self->pos.x; d1.y = q1.y - self->pos.y; d1.z = q1.z - self->pos.z;
    fn_801A0258(self->group, &d1, &sizeA, 0.36f, mass, f30, f29, f28);
    q2.x = x24; q2.y = lbl_80561D8C + y23; q2.z = z27;
    d2.x = q2.x - self->pos.x; d2.y = q2.y - self->pos.y; d2.z = q2.z - self->pos.z;
    fn_801A0258(self->group, &d2, &sizeA, 0.36f, mass, f30, f29, f28);
    q3.x = -x25; q3.y = lbl_80561D8C + y26; q3.z = z20;
    d3.x = q3.x - self->pos.x; d3.y = q3.y - self->pos.y; d3.z = q3.z - self->pos.z;
    fn_801A0258(self->group, &d3, &sizeA, 0.45f, mass, f30, f29, f28);
    q4.x = x25; q4.y = lbl_80561D8C + y26; q4.z = z20;
    d4.x = q4.x - self->pos.x; d4.y = q4.y - self->pos.y; d4.z = q4.z - self->pos.z;
    fn_801A0258(self->group, &d4, &sizeA, 0.45f, mass, f30, f29, f28);
    q5.x = 0.8f * -x18; q5.y = lbl_80561D8C + y19; q5.z = hz;
    d5.x = q5.x - self->pos.x; d5.y = q5.y - self->pos.y; d5.z = q5.z - self->pos.z;
    fn_801A0258(self->group, &d5, &sizeB, hy, mass, f30, f29, f28);
    q6.x = 0.8f * x18; q6.y = lbl_80561D8C + y19; q6.z = hz;
    d6.x = q6.x - self->pos.x; d6.y = q6.y - self->pos.y; d6.z = q6.z - self->pos.z;
    fn_801A0258(self->group, &d6, &sizeB, hy, mass, f30, f29, f28);
    q7.x = -x15; q7.y = lbl_80561D8C + y16; q7.z = z14;
    d7.x = q7.x - self->pos.x; d7.y = q7.y - self->pos.y; d7.z = q7.z - self->pos.z;
    fn_801A0258(self->group, &d7, &sizeC, lbl_80561D88, mass, f30, f29, f28);
    q8.x = x15; q8.y = lbl_80561D8C + y16; q8.z = z14;
    d8.x = q8.x - self->pos.x; d8.y = q8.y - self->pos.y; d8.z = q8.z - self->pos.z;
    fn_801A0258(self->group, &d8, &sizeC, lbl_80561D88, mass, f30, f29, f28);
    q9.x = -x15; q9.y = lbl_80561D8C + y16; q9.z = z17;
    d9.x = q9.x - self->pos.x; d9.y = q9.y - self->pos.y; d9.z = q9.z - self->pos.z;
    fn_801A0258(self->group, &d9, &sizeC, lbl_80561D88, mass, f30, f29, f28);
    q10.x = 0.0f; q10.y = lbl_80561D8C + y16; q10.z = z17;
    d10.x = q10.x - self->pos.x; d10.y = q10.y - self->pos.y; d10.z = q10.z - self->pos.z;
    fn_801A0258(self->group, &d10, &sizeC, lbl_80561D88, mass, f30, f29, f28);
    q11.x = x15; q11.y = lbl_80561D8C + y16; q11.z = z17;
    d11.x = q11.x - self->pos.x; d11.y = q11.y - self->pos.y; d11.z = q11.z - self->pos.z;
    fn_801A0258(self->group, &d11, &sizeC, lbl_80561D88, mass, f30, f29, f28);

    center.z = 0.5f * (maxZ + minZ);
    center.y = 0.5f * (maxY + minY);
    center.x = 0.5f * (maxX + minX);
    obj2 = operatorNew(0x74, lbl_8055A3F0);
    if (obj2 != 0) {
        obj2 = initBoxShapeFromBounds(obj2, self->frame, &center, self, lbl_80561CF8 * mass, f30,
                           0.5f * (maxX - minX), 0.5f * (maxY - minY),
                           0.5f * (maxZ - minZ));
    }
    setGroupPrimaryShape(self->group, obj2);
    appendMeasuredChild(self, self->group);
    self->unk1E8 = 1;
    self->group->method14(0x6D);
    if (self->tag == 'PCAR') {
        self->group->method15(1);
    } else {
        self->group->method15(6);
    }
#undef self
}
#pragma cplusplus reset
#pragma pop
/* Empty stub (no operation). */
/* Empty no-op hook in the car build sequence; called with (car object, car settings) from initVehicleFromSetup. */ void noopCarBuildHook(void) {

}

extern void endListenerContext(); /* tells every registered object that this one dies */
extern void releaseCarRenderResources(void *);
extern void fn_80179EE8(void *, int);
extern void releaseCarResource(int);
#pragma push
#pragma cplusplus on
/* Destructor of the car/game object whose vtable is sCarBaseVTable: the
   constructor constructCarBase installs that vtable and files the instance in the
   gCarTable[] list, of which gCarCount are alive.  Here the vtable goes
   back to this class, every registered listener is told the +0x1EC object is
   going away (endListenerContext), the three sub-objects owned at +0x257C..+0x2584
   are deleted through their own virtual destructors, the sound/effect objects
   releaseCarRenderResources knows are released, the shared node at +0x26C loses one
   reference, the instance count drops, the base-class destructor fn_80179EE8
   runs and the memory itself is freed (fn_80128668, operator delete) when
   deleteFlag is positive. */
/* Destructor of the car/game object: reset its vtable, notify listeners, delete owned sub-objects, release sound/effect objects, drop instance refs, run the base destructor and free memory when deleteFlag > 0. */ extern "C" void *destroyCarObject(void *object, int deleteFlag) {
    /* CodeWarrior keeps two destructor slots before the first declared virtual,
       so the one method below is fetched from vtable+8: the sub-object's
       deleting destructor, which the game always calls with the 1 flag. */
    class SubObject {
    public:
        virtual void deleteNow(int);
    };
    SubObject *child0;
    SubObject *child1;
    SubObject *child2;
    if (object != 0) {
        *(void **)object = (void *)sCarBaseVTable;
        endListenerContext(*(void **)((char *)object + 0x1EC));
        child0 = *(SubObject **)((char *)object + 0x257C);
        if (child0 != 0 && child0 != 0) {
            child0->deleteNow(1);
        }
        child1 = *(SubObject **)((char *)object + 0x2580);
        if (child1 != 0 && child1 != 0) {
            child1->deleteNow(1);
        }
        child2 = *(SubObject **)((char *)object + 0x2584);
        if (child2 != 0) {
            child2->deleteNow(1);
        }
        releaseCarRenderResources(object);
        releaseCarResource(*(int *)((char *)object + 0x26C));
        gCarCount--;
        if (object != 0) {
            fn_80179EE8(object, 0);
        }
        if (deleteFlag > 0) {
            ((void (*)(void *))fn_80128668)(object);
        }
    }
    return object;
}
#pragma cplusplus off
#pragma pop

/* Deleting destructor of a car sub-object that owns no data members: hands the object to the C++ deallocator (fn_80128668, MemFreeRing source 3) when deleteFlag is positive, then returns the object. */ int destroyCarSubObjectOnDelete(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668();
    return object;
}

/* Restore the 12 saved transform words from +0x274..+0x2A0 into the node's local
 * matrix at +0x3C..+0x68, then refresh the node transform and fully reset the
 * object and vehicle state (shared init path for cars and trailers). */
void resetCarToSavedPose(void *object) {
    int savedWord11, savedWord10, savedWord9, savedWord8, savedWord7, savedWord6, savedWord5, savedWord4, savedWord3, savedWord2, savedWord1, savedWord0;

    savedWord0 = *(volatile int *)((char *)object + 0x274);
    savedWord1 = *(volatile int *)((char *)object + 0x278);
    savedWord2 = *(volatile int *)((char *)object + 0x27C);
    savedWord3 = *(volatile int *)((char *)object + 0x280);
    savedWord4 = *(volatile int *)((char *)object + 0x284);
    savedWord5 = *(volatile int *)((char *)object + 0x288);
    savedWord6 = *(volatile int *)((char *)object + 0x28C);
    savedWord7 = *(volatile int *)((char *)object + 0x290);
    savedWord8 = *(volatile int *)((char *)object + 0x294);
    savedWord9 = *(volatile int *)((char *)object + 0x298);
    savedWord10 = *(volatile int *)((char *)object + 0x29C);
    savedWord11 = *(volatile int *)((char *)object + 0x2A0);
    *(int *)((char *)object + 0x3C) = savedWord0;
    *(int *)((char *)object + 0x40) = savedWord1;
    *(int *)((char *)object + 0x44) = savedWord2;
    *(int *)((char *)object + 0x48) = savedWord3;
    *(int *)((char *)object + 0x4C) = savedWord4;
    *(int *)((char *)object + 0x50) = savedWord5;
    *(int *)((char *)object + 0x54) = savedWord6;
    *(int *)((char *)object + 0x58) = savedWord7;
    *(int *)((char *)object + 0x5C) = savedWord8;
    *(int *)((char *)object + 0x60) = savedWord9;
    *(int *)((char *)object + 0x64) = savedWord10;
    *(int *)((char *)object + 0x68) = savedWord11;
    ((void (*)(void *))updateNodeTransform)(object);
    resetObjectFully(object);
    resetVehicleState(object);
}

extern float lbl_80561D90, lbl_80561D94, lbl_80561D98;
extern void updateVehicleScale(void *, float), clearTrailerCarPendingFlag(void *), setObjectGameState(void *, int);
extern int setVehicleSlotPendingFlag(int, int), isReplayPlayback(void);
extern void resetSceneLights(void *), dispatchStartPlacement(void *, int, int), clearPathUpdateFlag(void *);
extern void *getDeitySlotThunk(int);
extern void *memset(void *, int, unsigned long);
#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" void resetVehicleState(void *veh) {
    struct Obj18 {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void *v18();
    };
    struct SelfV54 {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void d16(); virtual void d17(); virtual void d18();
        virtual void v54(void *);
    };
    struct Obj28 {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void v28();
    };
    struct Obj10 {
        virtual void d0(); virtual void d1();
        virtual void v10();
    };
    struct TrailArrays {
        unsigned char pad00[0x5fc];
        V3 arrA[0xa2];
        V3 arrB[0xa2];
    };
    struct Slot80 {
        unsigned char pad00[0x0c];
        float f0c;
        float f10;
        unsigned char pad14[0x04];
        float q[6][4];
        char c78;
        unsigned char pad79[0x03];
        int i7c;
    };
    struct WheelSlot {
        float f00, f04, f08, f0c;
        float f10, f14, f18, f1c;
        char c20;
        unsigned char pad21[0x03];
        float f24, f28, f2c, f30, f34, f38;
        unsigned char pad3c[0x08];
        float f44, f48, f4c, f50, f54, f58, f5c, f60;
        int i64;
        float f68;
        char c6c;
        unsigned char pad6d[0x03];
        int i70;
    };

    int n;
    char *p = (char *)veh;
    /* Reset the vehicle's simulation state to defaults: zero physics/tuning fields,
     * clear the trail arrays, reset the wheel slots, then re-run start placement
     * and scene sync. Called from the vehicle-creation paths. */
    *(float *)(p + 0x5e4) = 0.0f;
    updateVehicleScale(p, 1.0f);
    *(float *)(p + 0x5ec) = 0.0f;
    *(float *)(p + 0x5f0) = 1.0f;
    *(float *)(p + 0x26e4) = 0.0f;
    *(float *)(p + 0x26e8) = 0.0f;
    *(float *)(p + 0x26ec) = 0.0f;
    *(float *)(p + 0x26f0) = 0.0f;
    *(float *)(p + 0x26f4) = 0.0f;
    *(float *)(p + 0x26f8) = 0.0f;
    *(float *)(p + 0x26fc) = 0.0f;
    clearTrailerCarPendingFlag(p);
    *(int *)(p + 0x24) = *(int *)(p + 0x28);
    setObjectGameState(p, 0);

    *(float *)(p + 0x25e8) = 0.0f;
    *(float *)(p + 0x25d8) = 0.0f;
    *(float *)(p + 0x25d4) = 0.0f;
    *(float *)(p + 0x25d0) = 0.0f;
    *(float *)(p + 0x25cc) = 0.0f;
    *(float *)(p + 0x25ec) = 0.0f;
    *(float *)(p + 0x25e4) = 0.0f;
    *(float *)(p + 0x25e0) = 0.0f;
    *(float *)(p + 0x25dc) = 0.0f;
    *(float *)(p + 0x25e8) = 1.0f;
    *(float *)(p + 0x25f8) = 0.0f;
    *(float *)(p + 0x25f4) = 0.0f;
    *(float *)(p + 0x25f0) = 0.0f;
    *(float *)(p + 0x25fc) = 0.0f;
    *(float *)(p + 0x2604) = 0.0f;
    *(float *)(p + 0x2600) = 0.0f;
    *(float *)(p + 0x2608) = 0.0f;
    *(char *)(p + 0x260c) = 0;
    *(char *)(p + 0x260d) = 0;
    *(char *)(p + 0x260e) = 0;
    *(float *)(p + 0x2614) = 0.0f;
    *(float *)(p + 0x2618) = 0.0f;
    *(float *)(p + 0x2594) = 0.0f;
    *(float *)(p + 0x2598) = 0.0f;
    *(float *)(p + 0x261c) = 0.0f;
    *(float *)(p + 0x2588) = 0.0f;
    *(float *)(p + 0x2590) = 0.0f;
    *(float *)(p + 0x258c) = -5.0f;
    *(char *)(p + 0x259c) = 0;
    *(char *)(p + 0x259d) = 0;
    *(float *)(p + 0x25bc) = 0.0f;
    *(float *)(p + 0x25c4) = 0.0f;
    *(float *)(p + 0x25a0) = 0.0f;
    *(float *)(p + 0x25a4) = 0.0f;
    *(float *)(p + 0x25a8) = 1.0f;
    *(float *)(p + 0x25ac) = 0.0f;
    *(int *)(p + 0x2620) = 0;
    *(float *)(p + 0x2654) = 0.0f;
    *(float *)(p + 0x2658) = 0.0f;
    *(float *)(p + 0x265c) = 0.0f;
    *(float *)(p + 0x2660) = 0.0f;
    *(float *)(p + 0x2664) = 0.0f;
    *(float *)(p + 0x2668) = 0.0f;
    *(float *)(p + 0x266c) = 0.0f;
    *(float *)(p + 0x2670) = 0.0f;
    *(float *)(p + 0x2674) = 0.0f;
    *(int *)(p + 0x2678) = 0;
    *(int *)(p + 0x267c) = 0;
    *(float *)(p + 0x2688) = 0.0f;
    *(int *)(p + 0x268c) = 0;
    *(float *)(p + 0x2690) = 0.0f;
    *(float *)(p + 0x2694) = 0.0f;
    *(float *)(p + 0x2698) = 0.0f;
    *(float *)(p + 0x269c) = 0.0f;
    *(float *)(p + 0x26a8) = 0.0f;
    memset(p + 0x26a0, 0, 8);
    *(int *)(p + 0x2648) = 0;
    *(char *)(p + 0x2624) = 0;
    *(char *)(p + 0x2625) = 0;
    *(int *)(p + 0x263c) = 0;
    *(int *)(p + 0x2638) = 0;
    *(float *)(p + 0x2628) = 0.0f;
    *(float *)(p + 0x262c) = 0.0f;
    *(float *)(p + 0x2630) = 0.0f;
    *(float *)(p + 0x2634) = 0.0f;
    *(int *)(p + 0x2644) = 0;
    *(char *)(p + 0x2640) = 0;
    *(float *)(p + 0x264c) = 0.0f;
    *(float *)(p + 0x2650) = 0.0f;
    *(char *)(p + 0x26ac) = 0;
    setVehicleSlotPendingFlag(*(int *)(p + 0x1ec), 0);
    *(int *)(p + 0x26b0) = -1;
    *(float *)(p + 0x26b4) = 0.0f;
    *(float *)(p + 0x26b8) = 0.0f;
    *(float *)(p + 0x26bc) = 0.0f;
    ((void (*)(int, void *))initVehicleMassRecords)(*(int *)(p + 0x1ec), p + 0x32c);

    TrailArrays *ca = (TrailArrays *)p;
    for (n = 0; n < 0xa2; n++) {
        memset(&ca->arrA[n], 0, sizeof(V3));
        ca->arrA[n].x = 0.0f;
        ca->arrA[n].y = 0.0f;
        ca->arrA[n].z = 0.0f;
        ca->arrB[n].x = 0.0f;
        ca->arrB[n].y = 0.0f;
        ca->arrB[n].z = 0.0f;
    }

    for (int i = 0; i < 18; i++) {
        Slot80 *s = (Slot80 *)(p + 0x152c) + i;
        s->f10 = 0.0f;
        s->f0c = 0.0f;
        s->i7c = 0;
        s->c78 = 0;
        for (int j = 0; j < 6; j++) {
            s->q[j][0] = 1.0f;
            s->q[j][1] = 0.0f;
            s->q[j][2] = 0.0f;
            s->q[j][3] = 0.0f;
        }
    }

    *(int *)(p + 0x1e3c) = 0;
    *(int *)(p + 0x1e40) = 0;

    for (int i = 0; i < 4; i++) {
        WheelSlot *s = (WheelSlot *)(p + 0x23ac) + i;
        s->f08 = 0.0f;
        s->f04 = 0.0f;
        s->f00 = 0.0f;
        s->f18 = 0.0f;
        s->f14 = 0.0f;
        s->f10 = 0.0f;
        s->f1c = 0.0f;
        s->f0c = 0.0f;
        s->c20 = 0;
        s->f24 = 0.0f;
        s->f28 = 0.0f;
        s->f2c = 0.0f;
        s->f30 = 0.0f;
        s->f34 = 0.0f;
        s->f38 = 0.0f;
        s->f44 = 0.0f;
        s->f48 = 0.0f;
        s->f4c = 0.0f;
        s->f50 = 0.0f;
        s->f54 = 0.0f;
        s->f58 = 0.0f;
        s->f5c = 1.0f;
        s->f60 = 0.0f;
        s->i64 = 0;
        s->f68 = 0.0f;
        s->c6c = 0;
        s->i70 = 0;
    }

    Obj18 *obj = (Obj18 *)getDeitySlotThunk(*(int *)(p + 0x1ec));
    void *v = obj->v18();
    *(int *)((char *)v + 0xc) = 0;
    dispatchStartPlacement(p + 0x274, *(int *)(p + 0x1ec), *(int *)(p + 0x1f0));
    ((SelfV54 *)p)->v54(p + 0x274);
    clearPathUpdateFlag(v);
    void *path;
    if (isReplayPlayback() == 0) {
        path = p + 0x1e44;
    } else {
        path = p + 0x20f8;
    }
    fn_8018F2C0(p, path);
    (*(Obj28 **)(p + 0x268))->v28();
    if (*getWeatherState() == 1) {
        resetSceneLights(p);
    }
    *(float *)(p + 0x26cc) = 1.0f;
    *(float *)(p + 0x26d0) = 1.0f;
    *(int *)(p + 0x26d4) = 0;
    *(float *)(p + 0x26d8) = -1000.0f;
    *(float *)(p + 0x26dc) = -1000.0f;
    *(float *)(p + 0x2684) = 9.81f;
    (*(Obj10 **)(p + 0x2584))->v10();
}
#pragma cplusplus reset
#pragma pop

/* Sync vehicle/replay state at 0x1E44 with the object at 0x328; when in mode 2 and not a PCAR record with flag 0x4 set, apply an adjustment and copy the state back. */
/* Per-tick car-state sync: pack the physics state into the +0x1E44 buffer and copy it into the carstate entry at +0x328; in post-race mode 2, for a non-PCAR record without flag 0x4, apply the color-fade adjustment and copy the entry back into the buffer. */ void syncCarStateEntry(void *self) {
    unsigned char *base = (unsigned char *)self;
    if (*(int *)(base + 0x328) != 0) {
        packCarColorState(base, base + 0x1E44);
        CarStateCopyIn(*(int *)(base + 0x328), base + 0x1E44);
        if (getRequestedPhysicsMode() == 2 && *(unsigned int *)(base + 0x10) != 0x50434152 && (*(unsigned char *)(base + 0x260) & 4) == 0) {
            updateCarColorFade(*(int *)(base + 0x328));
            CarStateCopyOut(*(int *)(base + 0x328), base + 0x1E44);
        }
    }
}

extern int isTipsOverlayShown(void);
extern void getCSRecordBase(int, int *);
extern float PSVECDotProduct(const void *, const void *);
extern float lbl_80561CAC, lbl_80561CD0, lbl_80561D9C;
extern float lbl_80561CAC, lbl_80561CD0, lbl_80561D9C, gInvulnSoundTimers;
extern void applySpinImpulse(void *, void *);
extern float lbl_80561DA0, lbl_80561CDC, lbl_80561CD8;
extern float lbl_80561DA4, lbl_80561DA8, lbl_80561CE4, lbl_80561D98, lbl_80561DAC;
extern void appendEventRecord(int, void *, int);
extern int randomInt(int, int);
extern float lbl_80561CCC, lbl_80561D40, lbl_80561DB0;
extern float lbl_80561D00, lbl_80561CF0, lbl_80561CF4, lbl_80561CF8;
extern float lbl_80561D44, lbl_80561DB4, lbl_80561D50, lbl_80561DB8;
extern void PSVECCrossProduct(void *, void *, void *);
extern float lbl_80561CCC, lbl_80561D40, lbl_80561DB0, lbl_80561DBC;
#pragma paired_single off
void fn_80183E7C(void *arg0) {
    unsigned char *self = (unsigned char *)arg0;
    unsigned char stack_space[0x2b0];
    int i;
    if (isTipsOverlayShown() != 0) {
        *(float *)(self + 0x25dc) = lbl_80561CAC;
        *(float *)(self + 0x25e0) = lbl_80561CAC;
        *(float *)(self + 0x25e4) = lbl_80561CD0;
        self[0x260d] = 0;
        if (self[0x25c0] != 0) {
            *(float *)(self + 0x25bc) = gInvulnSoundTimers;
            getCSRecordBase(*(int *)(self + 0x1ec), (int *)&stack_space[4]);
            for (i = 0; i < 2; i++) {
                unsigned char *src = (unsigned char *)*(int *)&stack_space[4] + i * 0x20;
                unsigned char *next = src + 0x10;
                unsigned char *dst = self + 0x23ac + i * 0xe8;
                *(float *)(dst + 0x4c) = *(float *)(src + 0x150);
                *(float *)(dst + 0x50) = *(float *)(src + 0x154);
                *(float *)(dst + 0x54) = *(float *)(src + 0x158);
                *(float *)(dst + 0x58) = *(float *)(src + 0x110);
                *(float *)(dst + 0x5c) = *(float *)(src + 0x114);
                *(float *)(dst + 0x60) = *(float *)(src + 0x118);
                *(float *)(dst + 0xc0) = *(float *)(next + 0x150);
                *(float *)(dst + 0xc4) = *(float *)(next + 0x154);
                *(float *)(dst + 0xc8) = *(float *)(next + 0x158);
                *(float *)(dst + 0xcc) = *(float *)(next + 0x110);
                *(float *)(dst + 0xd0) = *(float *)(next + 0x114);
                *(float *)(dst + 0xd4) = *(float *)(next + 0x118);
            }
        }
    }
    if (self[0x260d] != 0)
        *(float *)(self + 0x2598) += lbl_80561D9C;
    else
        *(float *)(self + 0x2598) = lbl_80561CAC;
    {
        float step = *(float *)(self + 0x2650) - lbl_80561D9C;
        if (step < lbl_80561CAC) step = lbl_80561CAC;
        *(float *)(self + 0x2650) = step;
        if (!(fabsf(step) <= s_floatEpsilon) && *(float *)(self + 0x25d4) < lbl_80561DA0) {
            if (step < lbl_80561CDC) step = lbl_80561CDC;
            *(float *)(self + 0x2650) = step;
            if (*(int *)(self + 0x2620) > 2) {
                float dot = PSVECDotProduct(self + 0x124, self + 0x48);
                if (fabsf(dot) < lbl_80561CD8) {
                    float t = (step - lbl_80561CAC) / lbl_80561CD0;
                    float q;
                    float amount;
                    float velocity;
                    float factor;
                    float vec[3];
                    if (t > lbl_80561CD0) t = lbl_80561CD0;
                    if (t < lbl_80561CAC) t = lbl_80561CAC;
                    q = (*(float *)(self + 0x25d4) - lbl_80561DA4) / lbl_80561DA8;
                    if (q < lbl_80561CD0) q = lbl_80561CD0;
                    if (q < lbl_80561CAC) q = lbl_80561CAC;
                    amount = lbl_80561CAC + t * lbl_80561CD0;
                    velocity = lbl_80561CE4 * *(float *)(self + 0xd4);
                    velocity = lbl_80561D98 * velocity;
                    velocity = lbl_80561DAC * velocity;
                    velocity = velocity * amount;
                    factor = (lbl_80561CAC + q * lbl_80561CD0) * velocity;
                    if (dot <= lbl_80561CAC) factor = -factor;
                    vec[0] = *(float *)(self + 0x48) * factor;
                    vec[1] = *(float *)(self + 0x4c) * factor;
                    vec[2] = *(float *)(self + 0x50) * factor;
                    applySpinImpulse(self, vec);
                }
            }
        }
    }
    if (*(float *)(self + 0x258c) <= lbl_80561CCC && self[0x259c] != 0) {
        unsigned char *args = &stack_space[0x218];
        int *vtable;
        *(int *)(args + 0) = *(int *)(self + 0x1ec);
        *(float *)(args + 4) = lbl_80561CD0;
        *(float *)(args + 8) = *(float *)(self + 0x25d0);
        *(int *)(args + 12) = -1;
        appendEventRecord(4, args, 0x10);
        if (*(float *)(self + 0x2608) - *(float *)(self + 0x25e0) > lbl_80561D40) {
            *(float *)(self + 0x2608) = lbl_80561CAC;
            if (randomInt(4, 0xa) < 3) {
                vtable = *(int **)*(void **)(self + 0x2584);
                ((void (*)(void *))vtable[7])(*(void **)(self + 0x2584));
            }
        }
        args = &stack_space[0x208];
        *(int *)(args + 0) = *(int *)(self + 0x1ec);
        *(float *)(args + 4) = lbl_80561CD0;
        *(float *)(args + 8) = *(float *)(self + 0x25d0);
        *(int *)(args + 12) = -1;
        appendEventRecord(4, args, 0x10);
        {
            float current = *(float *)(self + 0x2608);
            float target = *(float *)(self + 0x25e0);
            *(float *)(self + 0x2608) = target + lbl_80561DB0 * (current - target);
        }
    }
    {
        unsigned int flags = *(unsigned int *)((unsigned char *)getRaceStateBlock() + 4);
        int active;
        if ((flags & 0x20000) == 0)
            active = fabsf(*(float *)(self + 0x2690)) <= s_floatEpsilon;
        else
            active = fabsf(*(float *)(self + 0x2690) - lbl_80561CD0) <= s_floatEpsilon;
        if (!(fabsf(*(float *)(self + 0x2650)) <= s_floatEpsilon) && active) {
            if (*(unsigned int *)(self + 0x10) == 0x50434152) {
                void *obj = *(void **)(self + 0x270);
                int *vt = *(int **)obj;
                if (((int (*)(void *))vt[5])(obj) != 0) {
                    int state = *(int *)(self + 0x2620);
                    float speed = *(float *)(self + 0x4c);
                    if (state <= 2 && speed < lbl_80561DB4) {
                        if (state == 0) *(float *)(self + 0x2614) = lbl_80561CAC;
                        else if (fabsf(*(float *)(self + 0x2614)) <= s_floatEpsilon) {
                            if (speed < lbl_80561CAC) {
                                float next = *(float *)(self + 0x2614) + lbl_80561D9C;
                                if (*(float *)(self + 0x25d4) < lbl_80561D50) next += lbl_80561DB8;
                                *(float *)(self + 0x2614) = next;
                            } else *(float *)(self + 0x2614) = lbl_80561CAC;
                        } else *(float *)(self + 0x2614) = lbl_80561CAC;
                    }
                    if (*(float *)(self + 0x2614) >= lbl_80561D44 &&
                        *(float *)(self + 0x4c) > lbl_80561CDC)
                        *(float *)(self + 0x2614) = lbl_80561CAC;
                    if (fabsf(*(float *)(self + 0x58)) <= lbl_80561CAC &&
                        fabsf(*(float *)(self + 0x40)) < lbl_80561CCC) {
                        float factor = -*(float *)(self + 0x40) * lbl_80561D00;
                        float *v = (float *)&stack_space[0x20c];
                        float *out = (float *)&stack_space[0x200];
                        float dot, scale;
                        v[0] = *(float *)(self + 0x54) * factor;
                        v[1] = *(float *)(self + 0x58) * factor;
                        v[2] = *(float *)(self + 0x5c) * factor;
                        dot = PSVECDotProduct(self + 0x124, v);
                        scale = (dot - lbl_80561CF0) * lbl_80561CF8;
                        if (scale > lbl_80561CD0) scale = lbl_80561CD0;
                        if (scale < lbl_80561CAC) scale = lbl_80561CAC;
                        scale = lbl_80561CD0 - scale;
                        out[0] = v[0] * scale;
                        out[1] = v[1] * scale;
                        out[2] = v[2] * scale;
                        applySpinImpulse(self, out);
                    }
                }
            }
        }
    }
    {
        int state = *(int *)(self + 0x2620);
        if (state == 0) {
            *(int *)(self + 0x2648) = 7;
        } else if (state >= 3) {
            *(int *)(self + 0x2648) = 0;
            self[0x2624] = 0;
            self[0x2625] = 0;
        } else if (*(int *)(self + 0x2648) == 0) {
            *(int *)(self + 0x2648) = 1;
        }
        {
            int mode = *(int *)(self + 0x2648);
            if (mode >= 1 && mode <= 6) {
                float *vec = (float *)&stack_space[0x1e4];
                vec[0] = *(float *)(self + 0x124) * lbl_80561DBC;
                vec[1] = *(float *)(self + 0x128) * lbl_80561DBC;
                vec[2] = *(float *)(self + 0x12c) * lbl_80561DBC;
                if (!(fabsf(*(float *)(self + 0x2650)) <= s_floatEpsilon))
                    applySpinImpulse(self, vec);
                *(int *)(self + 0x2648) = mode + 1;
                {
                    float *a = (float *)&stack_space[0x1d8];
                    float *b = (float *)&stack_space[0x1cc];
                    float *c = (float *)&stack_space[0x1c0];
                    a[0] = *(float *)(self + 0x23f8) - *(float *)(self + 0x2554);
                    a[1] = *(float *)(self + 0x23fc) - *(float *)(self + 0x2558);
                    a[2] = *(float *)(self + 0x2400) - *(float *)(self + 0x255c);
                    b[0] = *(float *)(self + 0x246c) - *(float *)(self + 0x24e0);
                    b[1] = *(float *)(self + 0x2470) - *(float *)(self + 0x24e4);
                    b[2] = *(float *)(self + 0x2474) - *(float *)(self + 0x24e8);
                    PSVECCrossProduct(a, b, c);
                    {
                        float x = c[2] - *(float *)(self + 0x25ac);
                        float y = c[1] - *(float *)(self + 0x25a8);
                        float z = c[0];
                        *(float *)(self + 0x25a4) = x * lbl_80561D0C;
                        (void)y;
                        (void)z;
                    }
                }
            }
        }
    }
}
/* Default callback stub that always returns 0; sits next to the wave-animation wrapper applyWaveAnimationOffsetsAlias in the vehicle unit. */ int alwaysFalseIntStub(void) { return 0; }

/* Tail-call alias: forwards straight to applyWaveAnimationOffsets (compiles to a bare b). */ void applyWaveAnimationOffsetsAlias(void) {
    applyWaveAnimationOffsets();
}

extern void notifyAllHybridsThunk(void);
extern int isDebugModeEnabled(void);
extern void updateAllAIDriversThunk(void);
extern void fn_801C56AC(void);
extern void **getArenaMaster(void);
extern void getVehicleRecordArrays(void *, void *, void *, void *, void *);
extern void fn_80183E7C(void *);
extern void updateVehicleNodeForces(void *, void *);
extern void fn_8017C7C8(void *, float *, float *);
extern float PSVECDotProduct(const void *, const void *);
extern void PSVECNormalize(const void *, void *);
extern float PSVECMag(const void *);
extern void carPostUpdate(void);
extern int surfaceRecAt(int);
extern float getDirtyScaledTruckValue(void *);
extern float getLfoAwareTruckOffset(void *);
extern int getCarIndex(void *);
extern float lbl_80561CAC;
extern float lbl_80561CD0;
extern float lbl_80561CE4;
extern float lbl_80561D44;
extern float lbl_80561DD0;
extern float lbl_80561D00;
extern float lbl_80561DA0;
extern float lbl_80561CC0;
/* lbl_80561CB0: declared const at file scope. */
extern float lbl_80561E6C;
extern float lbl_80561E58;
extern float lbl_80561E90;
extern float lbl_80561E94;
extern float lbl_80561D98;
extern float lbl_80561D60;
extern float lbl_80561E88;
extern float lbl_80561E8C;
extern float lbl_80561E70;
extern float lbl_80561E74;
extern float lbl_80561E78;
extern float lbl_80561E7C;
extern float lbl_80561D04;
extern float lbl_80561EA4;
extern float lbl_80561EAC;
extern float lbl_80561EA8;
extern float lbl_80561EA0;
extern float lbl_80561DEC;
extern float lbl_80561EB0;
extern float lbl_80561DE4;
extern float lbl_80561EB8;
extern float lbl_80561EB4;
extern float lbl_80561EBC;
extern float lbl_80561EC0;
extern float lbl_80561EC4;
extern float lbl_80561EC8;
extern float lbl_80561ECC;
extern float lbl_80561ED0;
extern float lbl_80561D50;
extern float lbl_80561DA4;
extern float lbl_80561CCC;
extern float lbl_80561E60;
extern float lbl_80561E64;
extern float lbl_80561E68;
extern float lbl_80561E5C;
extern float lbl_80561E80;
extern float lbl_80561ED8;
extern float lbl_8055E4E8;
extern float lbl_80561DC0;
#pragma scheduling invalid_target
void updateVehiclePhysics(void) {
    struct Frame {
        char pad0[0x70];
        int sp78, sp7c, sp80, sp84, sp88;
        char pad1[0x1a8 - 0x8c];
        volatile float resultSecond[3];
        volatile float tailB;
        volatile float resultFirst[3];
        volatile float tailC;
        char padToSums[0x480 - 0x1c8];
        volatile float sumSecond[3];
        volatile float sumFirst[3];
        volatile float second[3];
        volatile float first[3];
        char pad2[0x4f0 - 0x4b0];
        volatile double values[37];
        char pad3[4];
        volatile int state[8];
        char pad4[8];
        volatile int tableBase;
        char pad5[0x6c8 - 0x640];
    } frame;
    void **table;
    int count, i;
    float f18, f14, f15;
    float *velocity;
    void *r18, *node;
    char *r19;

    notifyAllHybridsThunk();
    if (isDebugModeEnabled()) return;
    updateAllAIDriversThunk();
    fn_801C56AC();
    r18 = getArenaMaster();
    ((void (*)(void *))(*(void ***)r18)[0xC8 / 4])(r18);
    frame.sp78 = 0;
    getVehicleRecordArrays(&frame.sp88, &frame.sp84, &frame.sp80, &frame.sp7c, &frame.sp78);
    table = (void **)gCarTable;
    f18 = lbl_80561CAC;
    f14 = lbl_80561D34;
    f15 = lbl_80561CE4;
    i = 0;
    count = 0;
    while (frame.sp78 > count) {
        r18 = table[0];
        r19 = (char *)(void *)frame.sp88 + i;
        fn_80183E7C(r18);
        *((unsigned char *)r18 + 0x1E9) = 1;
        if (*(float *)((char *)r18 + 0x4C) < f18) {
            node = *(void **)((char *)r18 + 0xD0);
            while (node != 0) {
                updateVehicleNodeForces(node, r18);
                node = *(void **)node;
            }
            fn_8017C7C8(r18, (float *)frame.first, (float *)frame.second);
            if (*((unsigned char *)r18 + 0x26AC)) {
                frame.first[0] = f18;
                frame.first[1] = f18;
                frame.first[2] = f18;
                frame.second[0] = f18;
                frame.second[1] = f18;
                frame.second[2] = f18;
            }
            {
                float a0 = *(float *)(r19 + 0x90);
                float x0 = a0 + frame.first[0];
                float a2 = *(float *)(r19 + 0x98);
                float x2 = a2 + frame.first[2];
                float a1 = *(float *)(r19 + 0x94);
                float x1 = a1 + frame.first[1];
                float b2 = *(float *)(r19 + 0xA8);
                float y2 = b2 + frame.second[2];
                float b1 = *(float *)(r19 + 0xA4);
                float y1 = b1 + frame.second[1];
                float b0 = *(float *)(r19 + 0xA0);
                float y0 = b0 + frame.second[0];
                *(float *)(r19 + 0x90) = x0;
                *(float *)(r19 + 0x94) = x1;
                *(float *)(r19 + 0x9C) = frame.tailC;
                *(float *)(r19 + 0x98) = x2;
                *(float *)(r19 + 0xA0) = y0;
                *(float *)(r19 + 0xA4) = y1;
                *(float *)(r19 + 0xA8) = y2;
                frame.sumFirst[0] = a0;
                frame.sumFirst[1] = a1;
                frame.sumFirst[2] = a2;
                frame.sumFirst[0] = x0;
                frame.sumFirst[1] = x1;
                frame.sumFirst[2] = x2;
                frame.sumSecond[0] = y0;
                frame.sumSecond[1] = y1;
                frame.sumSecond[2] = y2;
                frame.resultFirst[0] = x0;
                frame.resultFirst[1] = x1;
                frame.resultFirst[2] = x2;
                frame.resultSecond[0] = y0;
                frame.resultSecond[1] = y1;
                frame.resultSecond[2] = y2;
                *(float *)(r19 + 0xAC) = frame.tailB;
            }
            velocity = (float *)((char *)r18 + 0x124);
            if (PSVECDotProduct(velocity, velocity) > f15) {
                PSVECNormalize(velocity, velocity);
                velocity[0] *= f14;
                velocity[1] *= f14;
                velocity[2] *= f14;
            }
        }
        table += 1;
        i += 0xB0;
        count += 1;
    }
    carPostUpdate();
    frame.values[1] = lbl_80561D2C;
    frame.tableBase = (int)0x80430000;
    frame.state[7] = (int)(void *)gCarTable;
    frame.values[0] = lbl_80561D44;
    frame.state[0] = 0;
    frame.values[2] = lbl_80561DD0;
    frame.state[1] = 0;
    frame.values[3] = lbl_80561D00;
    frame.state[2] = 0;
    frame.values[4] = lbl_80561DA0;
    frame.values[5] = lbl_80561DC0;
    frame.values[6] = lbl_80561CB0;
    frame.state[3] = 0;
    frame.values[7] = lbl_80561CD8;
    frame.state[4] = 0;
    frame.values[8] = lbl_80561E58;
    frame.state[5] = 0;
    frame.values[10] = lbl_80561D38;
    frame.values[11] = lbl_80561E60;
    frame.values[12] = lbl_80561E64;
    frame.values[13] = lbl_80561E68;
    frame.tableBase += 0x4950;
    frame.values[9] = lbl_80561E5C;
    frame.values[14] = lbl_80561E70;
    frame.values[15] = lbl_80561E74;
    frame.state[6] = 0;
    frame.values[16] = lbl_80561E78;
    frame.values[17] = lbl_80561E7C;
    frame.values[18] = lbl_80561D04;
    frame.values[19] = lbl_80561DA4;
    frame.values[20] = lbl_80561EA4;
    frame.values[21] = lbl_80561EAC;
    frame.values[22] = lbl_80561EA8;
    frame.values[23] = lbl_80561DEC;
    frame.values[24] = lbl_80561EB0;
    frame.values[25] = lbl_80561DE4;
    frame.values[26] = lbl_80561EB8;
    frame.values[27] = lbl_80561EB4;
    frame.values[28] = lbl_80561EBC;
    frame.values[29] = lbl_80561EC0;
    frame.values[30] = lbl_80561DA4;
    frame.values[31] = lbl_80561EC4;
    frame.values[32] = *(double *)&lbl_80561ED8;
    frame.values[33] = lbl_80561EC8;
    frame.values[34] = lbl_80561ECC;
    frame.values[35] = lbl_80561ED0;
    frame.values[36] = lbl_80561D50;
}
#pragma scheduling on
extern float lbl_80561CAC, lbl_80561CDC, lbl_80561D90, lbl_80561D9C;
extern float lbl_80561DE4, lbl_80561E5C, lbl_80561EE0, lbl_80561EE4;
extern float lbl_80561EE8, lbl_80561EEC, lbl_80561EF0, lbl_80561EF4;
#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" void fn_80188A80(void *arg0) {
struct ObjArg {
virtual int v0(); virtual int v1(int); virtual int v2(); virtual int v3();
virtual int v4(); virtual int v5(); virtual int v6(); virtual int v7();
virtual int v8(); virtual int v9(); virtual int v10(); virtual int v11();
virtual int v12();
};
struct ObjVoid {
virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3();
virtual int v4(); virtual int v5(); virtual int v6(); virtual int v7();
virtual int v8(); virtual int v9(); virtual int v10(); virtual int v11();
virtual int v12();
};
char *p = (char *)arg0;
float v[3];
float s[3];
float t;
noopStub(arg0);
if (*(void **)(p + 0x257C) != 0) {
int i = ((ObjArg *)*(void **)(p + 0x270))->v12();
((ObjArg *)*(void **)(p + 0x257C))->v1(i);
}
if (*(void **)(p + 0x2580) != 0) ((ObjVoid *)*(void **)(p + 0x2580))->v1();
if (*(void **)(p + 0x2584) != 0) ((ObjVoid *)*(void **)(p + 0x2584))->v1();
t = *(float *)(p + 0x269C);
if (t < lbl_80561CDC) {
*(float *)(p + 0x269C) = t + lbl_80561D9C;
} else {
float a = *(float *)(p + 0x2690);
float b = lbl_80561EE0 + *(float *)(p + 0x2694);
a = (a < b) ? a : b;
*(float *)(p + 0x2694) = a;
}
MultVecT_inl((const float *)(p + 0x3C), (const float *)(p + 0x16C), v);
{
float kDE4 = lbl_80561DE4;
float kE5C = lbl_80561E5C;
float kD90 = lbl_80561D90;
float kD9C = lbl_80561D9C;
float kEE4 = lbl_80561EE4;
float kEE8 = lbl_80561EE8;
float kEEC = lbl_80561EEC;
float kEF4 = lbl_80561EF4;
float kEF0 = lbl_80561EF0;
float kCAC = lbl_80561CAC;
v[0] *= kDE4;
v[1] *= kDE4;
v[2] *= kDE4;
float *vel = (float *)(p + 0x2654);
float *acc = (float *)(p + 0x266C);
float a0 = acc[0], a1 = acc[1], a2 = acc[2];
float na0 = a0 * kEE8;
float na1 = a1 * kEE8;
float v0 = vel[0], v1 = vel[1], v2 = vel[2], v3 = vel[3], v4 = vel[4], v5 = vel[5];
s[1] = v[1] + a1 * kE5C;
s[0] = v[0] + a0 * kE5C + v0 * kD90;
s[2] = v[2] + a2 * kE5C;
s[1] = s[1] + v1 * kD90;
s[2] = s[2] + v2 * kD90;
s[0] = s[0] + v3 * kEE4;
s[1] = s[1] + v4 * kEE4;
s[2] = s[2] + v5 * kEE4;
vel[0] = v0 + s[0] * kD9C;
vel[1] = v1 + s[1] * kD9C;
acc[2] = a2 * kEE8;
acc[0] = na0;
vel[4] = v4 + vel[1] * kD9C;
acc[1] = na1;
vel[3] = v3 + vel[0] * kD9C;
vel[2] = v2 + s[2] * kD9C;
acc[0] = na0 + v[0] * kEEC;
vel[5] = v5 + vel[2] * kD9C;
acc[1] = na1 + v[1] * kEEC;
acc[2] = kCAC;
if (vel[5] < kEF4) {
vel[5] = kEF4;
vel[2] = vel[2] > kCAC ? vel[2] : kCAC;
}
acc[1] = kCAC;
float c = kEF0, d = vel[5];
vel[5] = (c < d) ? c : d;
}
}
#pragma cplusplus off
#pragma pop

/* Default callback stub: always reports failure (0). */
int alwaysFailStub(void) { return 0; }

#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" void fn_80188E2C(void *arg0, void *arg1)
{
  struct Obj270 {
    virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3();
    virtual void *v4(); virtual int v5(); virtual int v6(); virtual int v7();
    virtual int v8(); virtual int v9(); virtual int v10(); virtual int v11();
    virtual int v12();
  };
  struct Xform {
    M9 rot;
    V3 pos;
    static void lerp(unsigned char *dst, const float *s1, const float *s2, float t) {
      if (((float) __fabs((double) (t - 1.0f))) <= s_floatEpsilon) {
        *((M9 *) dst) = *((M9 *) s1);
        *((V3 *) (dst + 0x24)) = *((V3 *) (s1 + 9));
      } else {
        float tmp[12];
        int i;
        for (i = 0; i < 12; i++) {
          float va = s1[i];
          float vb = s2[i];
          tmp[i] = vb + (t * (va - vb));
        }
        *((M9 *) dst) = *((M9 *) tmp);
        *((V3 *) (dst + 0x24)) = *((V3 *) (tmp + 9));
      }
    }
  };
  unsigned char *a0 = (unsigned char *) arg0;
  unsigned char *a1 = (unsigned char *) arg1;
  unsigned char *dst;
  unsigned char *base;
  unsigned short flags;
  Obj270 *obj;
  float v;
  dst = a1 + (*((int *) (a0 + 8)));
  memset(dst, 0, 0xFA8u);
  base = a1 + (*((int *) (a0 + 8)));
  Xform::lerp(base, (float *) (a0 + 0x70), (float *) (a0 + 0xA0), animLerpFraction);
  flags = 0;
  *((short *) (base + 0x30)) = *((short *) (a0 + 0x6C));
  obj = *((Obj270 **) (a0 + 0x270));
  if (obj->v12() != 0)
  {
    flags |= 0x40;
  }
  if (!(((float) __fabs((double) (*((float *) (a0 + 0x2690))))) <= s_floatEpsilon))
  {
    flags |= 0x20;
  }
  *((float *) (dst + 0x34)) = *((float *) (a0 + 0x25D0));
  {
    float vz2 = (*((float *) (a0 + 0x120))) * (*((float *) (a0 + 0x120)));
    float vx2 = (*((float *) (a0 + 0x118))) * (*((float *) (a0 + 0x118)));
    *((float *) (dst + 0x4C)) = (float) mslSqrt(vx2 + vz2);
  }
  *((float *) (dst + 0x3C)) = *((float *) (a0 + 0x25F0));
  *((float *) (dst + 0x38)) = *((float *) (a0 + 0x25F4));
  *((float *) (dst + 0x40)) = *((float *) (a0 + 0x25E4));
  *((float *) (dst + 0x44)) = *((float *) (a0 + 0x25F8));
  *((int *) (dst + 0x48)) = getCarIndex(arg0);
  *((float *) (dst + 0x50)) = 100.0f;
  if ((lbl_8055E4F5 != 0) && ((*((int *) (a0 + 0x24))) == 0))
  {
    *((float *) (dst + 0x22C)) = (gFrameCount & 4) ? 0.0f : 1.0f;
  }
  else
  {
    *((float *) (dst + 0x22C)) = 1.0f;
  }
  *((unsigned short *) (dst + 0x6E)) = flags;
  *((float *) (dst + 0x70)) = *((float *) (a0 + 0x118));
  *((float *) (dst + 0x74)) = *((float *) (a0 + 0x11C));
  *((float *) (dst + 0x78)) = *((float *) (a0 + 0x120));
  *((float *) (dst + 0x64)) = *((float *) (a0 + 0x25D4));
  *((float *) (dst + 0x2C4)) = *((float *) (a0 + 0x2588));
  if ((*((unsigned char *) (a0 + 0x26E0))) != 0)
  {
    v = *((float *) (a0 + 0x2690));
    v = (v > 0.01f) ? v : 0.01f;
  }
  else
  {
    v = *((float *) (a0 + 0x2690));
  }
  *((float *) (dst + 0x28C)) = v;
  *((float *) (dst + 0x290)) = *((float *) (a0 + 0x2694));
  *((float *) (dst + 0x294)) = *((float *) (a0 + 0x2698));
  *((int *) (dst + 0x298)) = *((int *) (a0 + 0x268C));
  {
    bool pos = (*((float *) (a0 + 0x25BC))) > s_floatEpsilon;
    if (pos)
    {
      *((float *) (dst + 0x2D4)) = *((float *) (a0 + 0x25BC));
    }
    else
    {
      *((float *) (dst + 0x2D4)) = 0.0f;
    }
  }
  *((float *) (dst + 0x2A8)) = *((float *) (a0 + 0x25A0));
  *((int *) (dst + 0x29C)) = *((int *) (a0 + 0x5A0));
  if (((*((float *) (a0 + 0x25E4))) > 0.1f) && (!(flags & 0x20)))
  {
    *((int *) (dst + 0x29C)) |= 0x20000000;
  }
  else
  {
    *((int *) (dst + 0x29C)) |= 0x10000000;
  }
  *((float *) (dst + 0x238)) = *((float *) (a0 + 0x2660));
  *((float *) (dst + 0x23C)) = *((float *) (a0 + 0x2664));
  *((float *) (dst + 0x240)) = *((float *) (a0 + 0x2668));
  {
    float maxy = 0.0f;
    unsigned char *wheels = dst + 0x7C;
    unsigned char *s = a0 + 0x23AC;
    unsigned char *w = wheels;
    int i;
    for (i = 0; i < 4; i++)
    {
      V3 p1 = *((V3 *) (s + 0x30));
      p1.x -= *((float *) (a0 + 0x30));
      p1.y -= *((float *) (a0 + 0x34));
      p1.z -= *((float *) (a0 + 0x38));
      V3 p0 = p1;
      p1.y += *((float *) (s + 0x0C));
      p0.y += *((float *) (s + 0x1C));
      V3 p;
      p.x = p0.x + (animLerpFraction * (p1.x - p0.x));
      p.y = p0.y + (animLerpFraction * (p1.y - p0.y));
      p.z = p0.z + (animLerpFraction * (p1.z - p0.z));
      *((float *) (w + 0x00)) = p.x;
      *((float *) (w + 0x04)) = p.y;
      *((float *) (w + 0x08)) = p.z;
      float dv = p.y - (*((float *) (s + 0x40)));
      maxy = (maxy > dv) ? maxy : dv;
      *((float *) (w + 0x0C)) = *((float *) (s + 0x4C));
      *((float *) (w + 0x10)) = *((float *) (s + 0x50));
      *((float *) (w + 0x14)) = *((float *) (s + 0x54));
      *((float *) (w + 0x18)) = *((float *) (s + 0x58));
      *((float *) (w + 0x1C)) = *((float *) (s + 0x5C));
      *((float *) (w + 0x20)) = *((float *) (s + 0x60));
      *((float *) (w + 0x24)) = *((float *) (s + 0x0C));
      *((float *) (w + 0x28)) = *((float *) (s + 0x14));
      *((float *) (w + 0x2C)) = *((float *) (s + 0x18));
      *((float *) (w + 0x30)) = *((float *) (s + 0x00));
      *((float *) (w + 0x34)) = (*((float *) (s + 0x08))) + ((1.0f / 59.94f) * ((*((float *) (s + 0x00))) * (animLerpFraction - 1.0f)));
      *((float *) (w + 0x38)) = *((float *) (s + 0x68));
      *((float *) (w + 0x3C)) = *((float *) (s + 0x44));
      *((float *) (w + 0x40)) = *((float *) (s + 0x48));
      *((float *) (w + 0x44)) = *((float *) (s + 0x10));
      *((float *) (w + 0x48)) = 0.0f;
      *((float *) (w + 0x54)) = 0.0f;
      *((float *) (w + 0x50)) = 0.0f;
      *((float *) (w + 0x4C)) = 0.0f;
      *((float *) (w + 0x58)) = 0.0f;
      *((float *) (w + 0x5C)) = 0.0f;
      *((int *) (w + 0x60)) = *((int *) (s + 0x70));
      *((unsigned char *) (w + 0x64)) = *((unsigned char *) (s + 0x20));
      *((int *) (w + 0x68)) = *((int *) (s + 0x64));
      s += 0x74;
      w += 0x6C;
    }

    obj = *((Obj270 **) (a0 + 0x270));
    *((float *) (dst + 0x2C8)) = *((float *) (((unsigned char *) obj->v4()) + 0x48));
    *((float *) (dst + 0x2CC)) = *((float *) (a0 + 0x26CC));
    *((float *) (dst + 0x2D0)) = *((float *) (a0 + 0x5E4));
    *((int *) (dst + 0x2D8)) = *((int *) (a0 + 0x26D4));
    fn_8018DA5C(arg0, dst);
    if (maxy > 0.01f)
    {
      *((float *) (dst + 0x24)) += (*((float *) (dst + 0x0C))) * maxy;
      *((float *) (dst + 0x28)) += (*((float *) (dst + 0x10))) * maxy;
      *((float *) (dst + 0x2C)) += (*((float *) (dst + 0x14))) * maxy;
      {
        int k;
        for (k = 0; k < 4; k++)
        {
          float ny = *((float *) (wheels + k * 0x6C + 4)) - maxy;
          ny = (ny > -0.6096f) ? ny : -0.6096f;
          *((float *) (wheels + k * 0x6C + 4)) = ny;
        }
      }
      {
        unsigned char *p = dst + 0xA7C;
        int j;
        for (j = 0; j < *((int *) (dst + 0xA78)); j++)
        {
          *((float *) (p + 0x24)) += (*((float *) (dst + 0x0C))) * maxy;
          *((float *) (p + 0x28)) += (*((float *) (dst + 0x10))) * maxy;
          *((float *) (p + 0x2C)) += (*((float *) (dst + 0x14))) * maxy;
          p += 0x34;
        }
      }
    }
  }
  if ((*((int *) (a0 + 0x26C0))) != 0)
  {
    fn_8018A9F0(arg0, dst);
  }
  else
  {
    *((int *) (dst + 0xFA4)) = 0;
  }
}
#pragma cplusplus off
#pragma pop
extern double fabs(double);
extern float lbl_80561E00, lbl_80561EFC, lbl_80561DC0, lbl_80561D40, lbl_80561F00, lbl_80561F04, lbl_80561F08;
extern void fn_8018E3EC(void *, float *, float *, int, int, int, void *, int);
#pragma push
#pragma processor 750
extern double __fabs(double);
void fn_8018956C(void *arg0, float *arg1, float *arg2, int mode, void *obj, int arg5) {
#pragma use_lmw_stmw off
    float *o = (float *)arg0;
    char *ob = (char *)obj;
    float mag, f28, f30;
    int flag, r30;
    V3 v;
    V3 dd;
    V3 dir2;
    V3 d;
    V3 dir;
    struct {
        V3 m[3];
        V3 pos;
    } xf;
    V3 *msrc;

    clearTrailerCarPendingFlag(arg0);
    mag = PSVECMag(arg1);
    flag = 0;
    if (obj != 0 && mode == 0x6d) {
        flag = 1;
    }
    f30 = lbl_80561CD0;
    r30 = -1;
    if (mode == 0x6d && obj != 0) {
        int t = *(int *)(ob + 0x10);
        if (t == 0x43415220 || t == 0x50434152 || t == 0x41434152 || t == 0x4e434152 || t == 0x54524c52) {
            float b, diff;
            r30 = *(int *)(ob + 0x1ec);
            v = *(V3 *)arg1;
            if (mag > lbl_80561D00) {
                PSVECNormalize(&v, &v);
            }
            f28 = (float)__fabs(PSVECDotProduct(&v, o + 70));
            b = (float)__fabs(PSVECDotProduct(&v, ob + 0x118));
            diff = b - f28;
            if (diff > lbl_80561E00 && b > lbl_80561CF0 * f28) {
                f28 = f28 > lbl_80561DC0 ? f28 : lbl_80561DC0;
                f30 = b / f28;
                f30 = f30 < lbl_80561CF8 ? f30 : lbl_80561CF8;
            } else if (diff < lbl_80561EFC && f28 > lbl_80561CF0 * b) {
                f28 = f28 > lbl_80561DC0 ? f28 : lbl_80561DC0;
                f30 = b / f28;
                f30 = f30 > lbl_80561D40 ? f30 : lbl_80561D40;
                {
                    float x = arg2[0] - o[37];
                    float y = arg2[1] - o[38];
                    float z = arg2[2] - o[39];
                    dd.z = z * o[36] + (x * o[34] + y * o[35]);
                    dd.x = z * o[30] + (x * o[28] + y * o[29]);
                    dd.y = z * o[33] + (x * o[31] + y * o[32]);
                }
                if (dd.z < lbl_80561F00 && PSVECDotProduct(arg1, o + 34) > lbl_80561CAC) {
                    f30 = lbl_80561CAC;
                }
            }
        }
    } else if (mode == 0x6e && obj == 0) {
    } else if (mode == 0x70 && obj != 0) {
        int t = *(int *)(ob + 0x10);
        if (t == 0x43415220 || t == 0x50434152 || t == 0x41434152 || t == 0x4e434152) {
            r30 = *(int *)(ob + 0x1ec);
        }
    }
    dir2 = *(V3 *)arg1;
    f28 = o[381];
    if (flag != 0) {
        f28 = f28 * f30;
    } else if (mode != 0x70) {
        f28 = f28 * (lbl_80561D08 * o[198]);
    } else {
        f28 = f28 * lbl_80561F04;
    }
    if (!(*(int *)((char *)getRaceStateBlock() + 4) & 0x4000)) {
        f28 = f28 * lbl_80561D34;
    }
    dir2.x *= f28;
    dir2.y *= f28;
    dir2.z *= f28;
    if (mag * f28 > lbl_80561F08) {
        const float *m0 = o + 15;
        const float *s0 = o + 12;
        xf.m[0] = (msrc = (V3 *)(o + 15))[0]; xf.m[1] = msrc[1]; xf.m[2] = msrc[2];
        if ((const float *)&xf.pos == s0) {
            float x = s0[2] * m0[6] + (s0[0] * m0[0] + s0[1] * m0[3]);
            float y = s0[2] * m0[7] + (s0[0] * m0[1] + s0[1] * m0[4]);
            float z = s0[2] * m0[8] + (s0[0] * m0[2] + s0[1] * m0[5]);
            xf.pos.x = x; xf.pos.y = y; xf.pos.z = z;
        } else {
            xf.pos.x = m0[6] * s0[2] + (m0[0] * s0[0] + m0[3] * s0[1]);
            xf.pos.y = m0[7] * s0[2] + (m0[1] * s0[0] + m0[4] * s0[1]);
            xf.pos.z = m0[8] * s0[2] + (m0[2] * s0[0] + m0[5] * s0[1]);
        }
        xf.pos.x += o[24];
        xf.pos.y += o[25];
        xf.pos.z += o[26];
        {
            float x = arg2[0] - xf.pos.x;
            float y = arg2[1] - xf.pos.y;
            float z = arg2[2] - xf.pos.z;
            d.x = z * xf.m[0].z + (x * xf.m[0].x + y * xf.m[0].y);
            d.y = z * xf.m[1].z + (x * xf.m[1].x + y * xf.m[1].y);
            d.z = z * xf.m[2].z + (x * xf.m[2].x + y * xf.m[2].y);
        }
        if (&dir == &dir2) {
            float x = dir2.z * xf.m[0].z + (dir2.x * xf.m[0].x + dir2.y * xf.m[0].y);
            float y = dir2.z * xf.m[1].z + (dir2.x * xf.m[1].x + dir2.y * xf.m[1].y);
            float z = dir2.z * xf.m[2].z + (dir2.x * xf.m[2].x + dir2.y * xf.m[2].y);
            dir.x = x; dir.y = y; dir.z = z;
        } else {
            float x = dir2.z * xf.m[0].z + (dir2.x * xf.m[0].x + dir2.y * xf.m[0].y);
            float y = dir2.z * xf.m[1].z + (dir2.x * xf.m[1].x + dir2.y * xf.m[1].y);
            float z = dir2.z * xf.m[2].z + (dir2.x * xf.m[2].x + dir2.y * xf.m[2].y);
            dir.x = x; dir.y = y; dir.z = z;
        }
        fn_8018E3EC(arg0, (float *)&dir, (float *)&d, 0, r30, mode, obj, arg5);
    }
}

#pragma cplusplus on
/* The truck's per-car race-progress entry: the 0x80-byte block
 * sDeitySlotTable + carIndex * 0x80 that the truck keeps at +0x270.  Its slot 0x10
 * hands back the progress record kept inline in the entry (entry + 4); that
 * record's +0x24 is the car's state: 0 racing, 1 just reset, 3 every checkpoint
 * done. */
struct CarProgress {
    virtual void v0() {}
    virtual void v1() {}
    virtual void *getRecord() { return 0; }
};
/* The arena-event master getArenaMaster returns (gArenaMaster).  MWCC keeps two
 * reserved words above the first declared virtual, so slotCC is the vtable slot
 * at 0xCC, the master's answer about the car of a given element index. */
struct ArenaMaster {
    virtual void c0() {} virtual void c1() {} virtual void c2() {} virtual void c3() {}
    virtual void c4() {} virtual void c5() {} virtual void c6() {} virtual void c7() {}
    virtual void c8() {} virtual void c9() {} virtual void c10() {} virtual void c11() {}
    virtual void c12() {} virtual void c13() {} virtual void c14() {} virtual void c15() {}
    virtual void c16() {} virtual void c17() {} virtual void c18() {} virtual void c19() {}
    virtual void c20() {} virtual void c21() {} virtual void c22() {} virtual void c23() {}
    virtual void c24() {} virtual void c25() {} virtual void c26() {} virtual void c27() {}
    virtual void c28() {} virtual void c29() {} virtual void c30() {} virtual void c31() {}
    virtual void c32() {} virtual void c33() {} virtual void c34() {} virtual void c35() {}
    virtual void c36() {} virtual void c37() {} virtual void c38() {} virtual void c39() {}
    virtual void c40() {} virtual void c41() {} virtual void c42() {} virtual void c43() {}
    virtual void c44() {} virtual void c45() {} virtual void c46() {} virtual void c47() {}
    virtual void c48() {}
    virtual int slotCC(int) { return 0; }
};
#define CAR_TAG_TRAILER 0x54524C52 /* 'TRLR': the car-type FourCC at +0x10 */
/* The arena-event master's state for this truck; 0 when a non-trailer car is already reset or has collected every checkpoint. */ extern "C" int getArenaCarState(void *truck) {
    /* Whether the arena-event master still has something to do for this truck: a
     * car that is not a trailer and whose race progress is already reset (state 1)
     * or holds every checkpoint (state 3) reports 0; anything else is the master's
     * answer for the truck's element index. */
    if ((unsigned int)*(int *)((char *)truck + 0x10) != CAR_TAG_TRAILER) {
        void *carProgress = *(void **)((char *)truck + 0x270);
        void *progressRecord = ((CarProgress *)carProgress)->getRecord();
        if (progressRecord != 0) {
            int carState = *(int *)((char *)progressRecord + 0x24);
            if (carState == 1 || carState == 3) {
                return 0;
            }
        }
    }
    void *arenaMaster = (void *)getArenaMaster();
    return ((ArenaMaster *)arenaMaster)->slotCC(*(int *)((char *)truck + 0x1EC));
}
#undef CAR_TAG_TRAILER
#pragma cplusplus reset

#pragma pop
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
extern int gCarStateRecords;
extern f32 lbl_80561CD0;
int drawMeshWireframe(int, f32 *);
void **getArenaMaster(void);
int setVehicleSlotPendingFlag(int, int);
extern f32 lbl_80561CAC;
#pragma dont_inline on
/* Clears the pending flag and notifies its handler, then resets the object's timer. */
void clearTrailerCarPendingFlag(void *car) {
#define sZero lbl_80561CAC
    if (*(unsigned char *)((char *)car + 0x26AC) != 0) {
        *(unsigned char *)((char *)car + 0x26AC) = 0;
        setVehicleSlotPendingFlag(*(int *)((char *)car + 0x1EC), *(unsigned char *)((char *)car + 0x26AC));
    }
    *(float *)((char *)car + 0x26A8) = sZero;
#undef sZero
}
#pragma dont_inline reset

#pragma push
#pragma opt_propagation on
#pragma dont_inline off
#pragma cplusplus on
extern "C" void fn_80189CB4(void *arg0, const void *arg1)
{
    struct Vec3_89CB4 {
        float x, y, z;
    };
    struct Mtx33_89CB4 {
        float m[9];
    };
    struct Transform48_89CB4 {
        Mtx33_89CB4 rot;
        Vec3_89CB4 pos;
    };
    struct Item89CB4 {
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
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
    };
    struct Car89CB4 {
        char pad0[0x14];
        Item89CB4 *items[4];
        int itemCount;
        char pad28[0x08];
        Vec3_89CB4 offset;
        Transform48_89CB4 xform;
    };
    Car89CB4 *car = (Car89CB4 *)arg0;
    Vec3_89CB4 scale;
    Vec3_89CB4 out;
    Transform48_89CB4 matrix;
    float f1;
    int index;
    int i;

    *((float *)((char *)arg0 + 0x130)) = 0.0f;
    *((float *)((char *)arg0 + 0x134)) = 0.0f;
    *((float *)((char *)arg0 + 0x138)) = 0.0f;
    *((float *)((char *)arg0 + 0x13C)) = 0.0f;
    *((float *)((char *)arg0 + 0x140)) = 0.0f;
    *((float *)((char *)arg0 + 0x144)) = 0.0f;

    clearPhobImpulseState(arg0);
    clearTrailerCarPendingFlag(arg0);

    matrix = *(const Transform48_89CB4 *)arg1;

    scale.x = car->offset.x * lbl_80561DE4;
    scale.y = car->offset.y * lbl_80561DE4;
    scale.z = car->offset.z * lbl_80561DE4;

    {
        const float *m = matrix.rot.m;
        if (&out == &scale) {
            float tx = scale.y * m[3] + scale.x * m[0];
            float ty = scale.y * m[4] + scale.x * m[1];
            float tz = scale.y * m[5] + scale.x * m[2];
            float x = scale.z * m[6] + tx;
            float y = scale.z * m[7] + ty;
            float z = scale.z * m[8] + tz;
            out.x = x;
            out.y = y;
            out.z = z;
        } else {
            float tx = scale.y * m[3] + scale.x * m[0];
            float ty = scale.y * m[4] + scale.x * m[1];
            float tz = scale.y * m[5] + scale.x * m[2];
            out.x = scale.z * m[6] + tx;
            out.y = scale.z * m[7] + ty;
            out.z = scale.z * m[8] + tz;
        }
    }

    matrix.pos.x += out.x;
    matrix.pos.y += out.y;
    matrix.pos.z += out.z;

    car->xform = matrix;
    ((void (*)(void *))updateNodeTransform)(arg0);

    *((float *)((char *)arg0 + 0x2A4)) = *((const float *)((const char *)arg1 + 0x30));
    *((float *)((char *)arg0 + 0x2A8)) = *((const float *)((const char *)arg1 + 0x34));
    *((float *)((char *)arg0 + 0x2AC)) = *((const float *)((const char *)arg1 + 0x38));
    *((float *)((char *)arg0 + 0x118)) = *((const float *)((const char *)arg1 + 0x30));
    *((float *)((char *)arg0 + 0x11C)) = *((const float *)((const char *)arg1 + 0x34));
    *((float *)((char *)arg0 + 0x120)) = *((const float *)((const char *)arg1 + 0x38));
    *((float *)((char *)arg0 + 0x124)) = 0.0f;
    *((float *)((char *)arg0 + 0x128)) = 0.0f;
    *((float *)((char *)arg0 + 0x12C)) = 0.0f;

    f1 = PSVECDotProduct((char *)arg0 + 0x118, (char *)arg0 + 0x54);
    *((float *)((char *)arg0 + 0x25CC)) = f1;
    *((float *)((char *)arg0 + 0x25D8)) = f1;
    f1 = PSVECMag((void *)((unsigned int)arg0 + 0x118));
    *((float *)((char *)arg0 + 0x25D4)) = f1;
    *((float *)((char *)arg0 + 0x261C)) = f1;

    *((float *)((char *)arg0 + 0x16C)) = 0.0f;
    *((float *)((char *)arg0 + 0x170)) = 0.0f;
    *((float *)((char *)arg0 + 0x174)) = 0.0f;
    *((float *)((char *)arg0 + 0x26B4)) = 0.0f;
    *((float *)((char *)arg0 + 0x26B8)) = 0.0f;
    *((float *)((char *)arg0 + 0x26BC)) = 0.0f;

    *((short *)((char *)arg0 + 0x6C)) = *((const short *)((const char *)arg1 + 0x40));
    getGroundHeightAtAlias((char *)arg0 + 0x6C, matrix.pos.x, matrix.pos.z);
    index = *((int *)((char *)arg0 + 0x1EC));
    resetCarEngineSoundState(gCarStateRecords + (index * 0x9C), index);
    f1 = *((float *)((char *)arg0 + 0x25CC));
    fn_801BE400(*((int *)((char *)arg0 + 0x1EC)), matrix.rot.m, f1);
    Deity_launchPathFollowByIndex(*((int *)((char *)arg0 + 0x1EC)), 0, *((const int *)((const char *)arg1 + 0x3C)));

    for (i = 0; i < car->itemCount; i++) {
        Item89CB4 *item;
        if (i >= 0 && i < car->itemCount) {
            item = car->items[i];
        } else {
            item = 0;
        }
        item->v16();
    }

    *((float *)((char *)arg0 + 0x23AC)) = 0.0f;
    *((float *)((char *)arg0 + 0x2414)) = 0.0f;
    *((float *)((char *)arg0 + 0x2420)) = 0.0f;
    *((float *)((char *)arg0 + 0x2488)) = 0.0f;
    *((float *)((char *)arg0 + 0x2494)) = 0.0f;
    *((float *)((char *)arg0 + 0x24FC)) = 0.0f;
    *((float *)((char *)arg0 + 0x2508)) = 0.0f;
    *((float *)((char *)arg0 + 0x2570)) = 0.0f;

    ((void (*)(void *))fn_8018A750)(arg0);
    *((int *)((char *)arg0 + 0x2638)) = 0;
    *((float *)((char *)arg0 + 0x2628)) = 0.0f;
    *((float *)((char *)arg0 + 0x262C)) = 0.0f;
    *((signed char *)((char *)arg0 + 0x2640)) = 0;
    resetCameraFollowState(arg0, (*((int *)((char *)arg0 + 0x26D4)))++, 0);
}
#pragma pop
/* Empty stub (no operation). */
/* Empty no-op hook in the car build sequence; called with (car object, car settings) from initVehicleFromSetup. */ void noopStub8018A088(void) {

}

/* Reset this object's float field at +0x26D8 to the shared zero value held in sCurrentGameTime. */
/* Stamp a car object's game-time field (+0x26D8) with the current game clock sCurrentGameTime. */ void stampCarGameTime(void *car) {
    *(float *)((unsigned char *)car + 0x26d8) = sCurrentGameTime;
}

#pragma push
#pragma processor 750
#pragma dont_inline on
/* Set the truck's dirty flag (+0x259D) and rewrite its speed (+0x258C) by blending the dirty-table base scale (truck[+0x2CC] * sDirtyTruckParams[3], times truck[+0x3A0]) toward sDirtyTruckParams[0] with the given factor. */
void updateTruckDirtySpeed(void *truck, float blend) {
    float baseValue;
    *((unsigned char *)truck + 0x259d) = 1;
    baseValue = *(float *)((unsigned char *)truck + 0x2cc) * getDirtyTruckBaseScale();
    *(float *)((unsigned char *)truck + 0x258c) =
        *(float *)((unsigned char *)truck + 0x3a0) *
        (baseValue + blend * (sDirtyTruckParams[0] - baseValue));
}
#pragma dont_inline reset
#pragma pop
/* Return whether this truck's +0x2618 tuning timer has exceeded the threshold at sDirtyTruckParams[1]. */ int isTruckTuningTimerExpired(void *truck) {
    /* Return whether this truck's +0x2618 timer has exceeded the tuning threshold at sDirtyTruckParams[1]. */
    return *(float *)((unsigned char *)truck + 0x2618) > sDirtyTruckParams[1];
}

#pragma cplusplus on
/* Called on a truck just after its hit sound is queued (see the hit handler):
   unless that truck's car slot has already finished the race -- isDeitySlotFinished reads
   the "finished" byte at 0x79 of the slot's 0x80-byte record in the slot table
   sDeitySlotTable, and the truck keeps its slot index at +0x1EC -- it clears the
   truck's +0x25BC timer and raises the flag of the sound set the truck owns at
   +0x2584.  That call is vtable slot 0x38 of that class (CarSound_RequestInvulnerable, which sets
   CarSound+0x72); its per-frame update uses the flag to start or stop the
   "invulnerable.sfx" sound (fn_8020E598). */
/* On a truck hit (after its hit sound queues): if its car slot hasn't finished (isDeitySlotFinished, slot index at +0x1EC), set the +0x25BC timer from gInvulnSoundTimers and raise the CarSound flag at +0x2584 to start "invulnerable.sfx". */ extern "C" void requestTruckInvulnerableSound(void *truck) {
    if (isDeitySlotFinished(*(int *)((u8 *)truck + 0x1EC)) == 0) {
        /* The truck's CarSound (src/game/waterbounce.c).  MWCC keeps two reserved
           slots above the first declared virtual, so the flag setter is the 13th
           virtual declared here. */
        struct CarSound {
            virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3();
            virtual int v4(); virtual int v5(); virtual int v6(); virtual int v7();
            virtual int v8(); virtual int v9(); virtual int v10(); virtual int v11();
            virtual int raiseSoundFlag();
        };
        CarSound *sounds = *(CarSound **)((u8 *)truck + 0x2584);
        *(float *)((u8 *)truck + 0x25BC) = gInvulnSoundTimers;
        sounds->raiseSoundFlag();
    }
}
#pragma cplusplus off
/* Reset the truck's countdown/timer field at offset 0x2650 to 4.0. */
/* Reset the truck's countdown/timer field (+0x2650) back to 4.0. */ void resetTruckCountdown(void *truck) {
    *(float *)((unsigned char *)truck + 0x2650) = lbl_80561D2C;
}

#pragma cplusplus on
extern "C" void applyVehicleTuning(void *car, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8, float a9, float a10, float a11) {
    class Driver {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10();
        virtual int slot34();
        virtual int slot38();
    };
    int unimpair;
    float z;
    float y;
    float x;
#pragma unused(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11)
    // Apply the car's tuning: reload saved state when unimpairing, copy its pose,
    // scale the tuning values by their divisors, and refresh the car-entry records.
    unimpair = *(int *)((char *)car + 0x328);
    if (unimpair != 0) {
        CarStateCopyOut(unimpair, (void *)((unsigned int)car + 0x1E44));
        fn_8018F2C0(car, (char *)car + 0x1E44);
        if (*(int *)((char *)car + 0x20DC) < 9) {
            if (((Driver *)*(void **)((char *)car + 0x270))->slot38() != 0) {
                Abend_Log(lbl_803325E8, *(int *)((char *)car + 0x1EC));
                ((Driver *)*(void **)((char *)car + 0x270))->slot34();
                resetCarToDefaultAppearance(car);
            }
        }
    }
    x = *(float *)((char *)car + 0x458);
    y = *(float *)((char *)car + 0x45C);
    z = *(float *)((char *)car + 0x460);
    *(float *)((char *)car + 0x30) = x;
    *(float *)((char *)car + 0x34) = y;
    *(float *)((char *)car + 0x38) = z;
    noopStub(car);
    fn_8017B2D0(car, *(float *)((char *)car + 0x32C) / lbl_80561D54,
        *(float *)((char *)car + 0x330) / lbl_80561D58,
        *(float *)((char *)car + 0x334) / lbl_80561D58,
        *(float *)((char *)car + 0x338) / lbl_80561D58);
    x = *(float *)((char *)car + 0x32C);
    *(float *)((char *)car + 0xD4) = x;
    *(float *)((char *)car + 0xE4) = 1.0f / x;
    initVehicleMassRecords(*(int *)((char *)car + 0x1EC), (void *)((unsigned int)car + 0x32C), x);
    fillCarEntry((char *)carEntryArray + *(int *)((char *)car + 0x1EC) * 0x34, *(int *)((char *)car + 0x1EC));
    initCarEngineSound((char *)gCarStateRecords + *(int *)((char *)car + 0x1EC) * 0x9C, *(int *)((char *)car + 0x1EC));
}
#pragma cplusplus reset
/* Empty stub (no operation). */
/* Empty no-op stub in the car-tuning section; no callers found in source. */ void noopCarTuningStub(void) {

}

/* Names and units of the car's tunable physics parameters.
 * The names are short strings inside the .data string blob that starts at
 * lbl_803322B0 (the ones used below live at +0x350..+0x43C); the units are
 * their own strings in .sdata.  Kept as macro aliases because the original
 * code refers to the game's labels directly. */
#define UNIT_M       ((const char *)&lbl_8055A3F8)   /* " m" */
#define UNIT_KG      ((const char *)&lbl_8055A3FC)   /* " kg" */
#define UNIT_KG_M2   ((const char *)&lbl_8055A400)   /* " kg m2" */
#define UNIT_N_M     ((const char *)&lbl_8055A408)   /* " N/m" */
#define UNIT_N_S_M   ((const char *)&lbl_8055A410)   /* " N-s/m" */
#define NAME_MASS    ((const char *)&lbl_8055A418)   /* "Mass" */
#define UNIT_NONE    ((const char *)&lbl_8055A420)   /* "" (dimensionless) */
#define UNIT_M_S     ((const char *)&lbl_8055A424)   /* " m/s" */
#define UNIT_G       ((const char *)&lbl_8055A42C)   /* " G" */
/* .sdata2 float constants used as the sliders' minimum / maximum / step. */
#define F_NEG_1      lbl_80561DE4   /* -1.0f */
#define F_0          lbl_80561CAC   /* 0.0f */
#define F_0_01       lbl_80561CCC   /* 0.01f */
#define F_0_05       lbl_80561D0C   /* 0.05f */
#define F_0_1        lbl_80561D00   /* 0.1f */
#define F_0_5        lbl_80561CDC   /* 0.5f */
#define F_1          lbl_80561CD0   /* 1.0f */
#define F_3          lbl_80561D44   /* 3.0f */
#define F_5          lbl_80561CF8   /* 5.0f */
#define F_6          lbl_80561CEC   /* 6.0f */
#define F_10         lbl_80561D34   /* 10.0f */
#define F_50         lbl_80561F10   /* 50.0f */
#define F_100        lbl_80561CE4   /* 100.0f */
#define F_200        lbl_80561D28   /* 200.0f */
#define F_500        lbl_80561F14   /* 500.0f */
#define F_1000       lbl_80561EBC   /* 1000.0f */
#define F_5000       lbl_80561F0C   /* 5000.0f */
#define F_10000      lbl_80561F18   /* 10000.0f */
#define F_50000      lbl_80561D68   /* 50000.0f */

extern char lbl_803322B0[];
extern int lbl_8055A3F8, lbl_8055A3FC, lbl_8055A400, lbl_8055A408, lbl_8055A410;
extern int lbl_8055A418, lbl_8055A420, lbl_8055A424, lbl_8055A42C;
extern float lbl_80561CAC, lbl_80561CCC, lbl_80561CD0, lbl_80561CDC, lbl_80561CE4;
extern float lbl_80561CEC, lbl_80561CF8, lbl_80561D00, lbl_80561D0C, lbl_80561D28;
extern float lbl_80561D34, lbl_80561D44, lbl_80561D68, lbl_80561DE4, lbl_80561EBC;
extern float lbl_80561F0C, lbl_80561F10, lbl_80561F14, lbl_80561F18;
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma cplusplus on
/* Offers every tunable physics parameter of the car `car` to the tuning
 * parameter collector `collector`, which records the value's address with its
 * display name, unit and its slider's minimum, maximum and step (see
 * addTunableParamRecord).  fn_801DDF0C calls this whenever the selected car changes and
 * then snaps each collected value to a multiple of its step.
 * The names come from the string blob at lbl_803322B0; the floats at
 * +0x32C..+0x440 of the car are the ones being tuned. */
extern "C" void CarPhysics_registerTunables(void *car, void **collector) {
    /* The collector's second virtual method registers one tunable parameter. */
    struct ParamCollector {
        virtual void add_param(const char *name, void *value, const char *unit,
                               float min, float max, float step);
    };
    register char *base = (char *)car;
    register char *names = lbl_803322B0;
    register char *params = base + 0x32C;  /* the car's physics parameter block */
    register const char *unit_m = UNIT_M;
    register const char *unit_kg = UNIT_KG;
    register const char *unit_kg_m2 = UNIT_KG_M2;
    register const char *unit_n_m = UNIT_N_M;
    register const char *unit_n_s_m = UNIT_N_S_M;
    register const char *name_mass = NAME_MASS;
    register ParamCollector *sink = (ParamCollector *)collector;

    sink->add_param(name_mass, params, unit_kg, F_100, F_5000, F_50);
    sink->add_param(names + 0x350, params + 0x8, unit_kg_m2, F_100, F_50000, F_50);      /* Yaw Moment */
    sink->add_param(names + 0x35C, params + 0x4, unit_kg_m2, F_100, F_50000, F_50);      /* Pitch Moment */
    sink->add_param(names + 0x36C, params + 0xC, unit_kg_m2, F_100, F_50000, F_50);      /* Roll Moment */
    sink->add_param(names + 0x378, base + 0x2DC, UNIT_NONE, F_0_1, F_3, F_0_05);         /* Engine Power */
    sink->add_param(names + 0x388, params + 0x30, UNIT_NONE, F_0_5, F_6, F_0_05);        /* Final Drive */
    sink->add_param(names + 0x394, base + 0x5A8, UNIT_M_S, F_10, F_200, F_1);            /* Speed Limiter */
    sink->add_param(names + 0x3A4, params + 0x18, unit_m, F_0_1, F_5, F_0_01);           /* Wheelbase */
    sink->add_param(names + 0x3B0, params + 0x10, unit_m, F_0_1, F_5, F_0_01);           /* Front Track */
    sink->add_param(names + 0x3BC, params + 0x14, unit_m, F_0_1, F_5, F_0_01);           /* Rear Track */
    sink->add_param(names + 0x3C8, params + 0x20, unit_m, F_NEG_1, F_1, F_0_01);         /* CG Height */
    sink->add_param(names + 0x3D4, params + 0x80, unit_m, F_0, F_1, F_0_01);             /* Front Height */
    sink->add_param(names + 0x3E4, params + 0xC8, unit_m, F_0, F_1, F_0_01);             /* Rear Height */
    sink->add_param(names + 0x3F0, params + 0x84, unit_n_m, F_1000, F_50000, F_500);     /* Front Springs */
    sink->add_param(names + 0x400, params + 0xCC, unit_n_m, F_1000, F_50000, F_500);     /* Rear Springs */
    sink->add_param(names + 0x410, params + 0x8C, unit_n_s_m, F_500, F_10000, F_50);     /* Front Damping */
    sink->add_param(names + 0x420, params + 0xD4, unit_n_s_m, F_500, F_10000, F_50);     /* Rear Damping */
    sink->add_param(names + 0x430, params + 0x110, UNIT_G, F_0_1, F_3, F_0_1);           /* Tire Grip */
    sink->add_param(names + 0x43C, params + 0x114, UNIT_NONE, F_0_1, F_6, F_0_1);        /* Tire Slip */
}
#pragma cplusplus reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma scheduling 603
/* Loads the car mesh named in the setup block (+0xEC) into the vehicle at +0x26C0 and
 * creates the particle sims at +0x26C4/+0x26C8 from its parameters; inverse of
 * releaseCarRenderResources. */
void loadCarRenderResources(void *arg0, void *arg1) {
    void *result;
    int count;

    if (*(signed char *)((char *)arg1 + 0xec) != 0) {
        result = loadCarMesh((char *)arg1 + 0xec);
        *(void **)((char *)arg0 + 0x26c0) = result;
        if (*(int *)((char *)result + 0x10) > 0) {
            *(int *)((char *)arg0 + 0x26c4) = createParticleSimFromParams();
        } else {
            *(int *)((char *)arg0 + 0x26c4) = 0;
        }
        count = *(int *)((char *)*(void **)((char *)arg0 + 0x26c0) + 0xc8);
        if (count > 0) {
            *(int *)((char *)arg0 + 0x26c8) =
                ((int (*)(int, int, int))createParticleSim)(count * 2, count, count);
        } else {
            *(int *)((char *)arg0 + 0x26c8) = 0;
        }
    } else {
        *(int *)((char *)arg0 + 0x26c0) = 0;
        *(int *)((char *)arg0 + 0x26c4) = 0;
        *(int *)((char *)arg0 + 0x26c8) = 0;
    }
}
/* Release texture-pattern/animation resources owned by this object, if present. */
/* Destroy the car's texture-pattern animations (+0x26C8 and +0x26C4) and release its mesh resource (+0x26C0); called from destroyCarObject. */ void releaseCarRenderResources(void *car) {
    int texPatternAnim = *(int *)((unsigned char *)car + 0x26c8);
    if (texPatternAnim != 0) destroyTexPatternAnimation(texPatternAnim);
    if (*(int *)((unsigned char *)car + 0x26c4) != 0) destroyTexPatternAnimation(*(int *)((unsigned char *)car + 0x26c4));
    if (*(int *)((unsigned char *)car + 0x26c0) != 0) releaseCarMeshResource(*(int *)((unsigned char *)car + 0x26c0));
}

extern void fn_801C1CBC(void *, int, void *, int, void *, int, void *);
void fn_8018A750(void *arg0, int arg_sp0)
{
  struct Point
  {
    float x;
    float y;
    float z;
    float a;
    float b;
  };
  struct Link
  {
    int a;
    int b;
    float distance;
    float value;
  };
  struct Anchor
  {
    int index;
    void *matrix;
    int unused;
  };
  struct Point points[8];
  struct Link links[4];
  struct Anchor anchors[4];
  char *base = (char *) arg0;
  int handle = *((int *) (base + 0x26C4));
  int count;
  volatile unsigned long count2;
  int twice;
  if (handle != 0)
  {
    fn_801C2170(handle, *((void **) (base + 0x26C0)), base + 0x70);
  }
  if ((*((volatile int *) (base + 0x26C8))) != 0)
  {
    int i = 0;
    count = *((int *) (((char *) (*((void * volatile *) (base + 0x26C0)))) + 0xC8));
    count2 = count;
    twice = count * 2;
    if (count > 0)
    {
      struct Link *vec = links;
      unsigned char slot = 0;
      struct Anchor *entry = anchors;
      int k = 0;
      float half = lbl_80561CDC;
      float one = lbl_80561CD0;
      do
      {
        struct Point *pt = &points[i * 2];
        pt[0].x = *((float *) (base + 0x94));
        pt[0].y = *((float *) (base + 0x98));
        pt[0].z = *((float *) (base + 0x9C));
        pt[0].a = one;
        pt[0].b = half;
        *((V3 *) (&pt[1])) = *((V3 *) (&pt[0]));
        vec->a = slot;
        pt[1].a = one;
        pt[1].b = half;
        vec->b = slot + 1;
        vec->distance = lbl_80561CAC;
        vec->value = one - (*((float *) ((((char *) (*((void * volatile *) (base + 0x26C0)))) + 0xA8) + k)));
        entry->index = slot;
        entry->matrix = (void *) (base + 0x70);
        entry->unused = 0;
        vec += 1;
        entry += 1;
        slot += 2;
        k += 8;
        i += 1;
      }
      while (i < (*((int *) (((char *) (*((void * volatile *) (base + 0x26C0)))) + 0xC8))));
    }
    fn_801C1CBC((void *) (*((int *) (base + 0x26C8))), twice, points, count, links, count2, anchors);
  }
}

#pragma push
#pragma processor 750
#pragma scheduling on
/* Apply time-varying offsets to an object's two animation resources (handles at
 * +0x26C4/+0x26C8): the first gets a sawtooth wave derived from three fmod phases of
 * the frame time, the second gets the object's position scaled by a fixed constant. */
void applyWaveAnimationOffsets(void *object) {
    /* Offset the vertices of an object's two animation resources (handles at
     * +0x26C4/+0x26C8), every frame.  The first one rides a sawtooth wave: three
     * fmod phases of the frame time (z, y, x) are centred and scaled into a vertex
     * offset, so the resource keeps its shape but drifts up and down and back and
     * forth.  The second one is simply shifted along the object's own position
     * vector scaled by a fixed factor. */
#define WAVE_CENTER_Z lbl_80561D00 /* 0.1f: the z wave's centre phase */
    float fallVector[3];
    float upVector[3];
    float zeroVector[3];
    float waveOffset[3];
    float positionOffset[3];
    float phase;
    float centered;
    float yWave;
    register float time;
    register float zWave;
    fallVector[0] = 0.0f;
    fallVector[1] = -10000.0f;
    fallVector[2] = 0.0f;
    upVector[0] = 0.0f;
    upVector[1] = 1.0f;
    upVector[2] = 0.0f;
    zeroVector[0] = 0.0f;
    zeroVector[1] = 0.0f;
    zeroVector[2] = 0.0f;
    if (*(int *)((char *)object + 0x26C4) != 0) {
        time = sCurrentGameTime;
        phase = (float)fmodThunk(time, sWavePeriodZ); /* fmod: one z-wave cycle */
        centered = phase - WAVE_CENTER_Z;
        zWave = sWaveAmplitudeZ * centered;
        phase = (float)fmodThunk(time, sWavePeriodY); /* one y-wave cycle */
        centered = phase - sWaveCenterY;
        yWave = sWaveAmplitudeY * centered;
        phase = (float)fmodThunk(time, sWavePeriodX); /* one x-wave cycle */
        waveOffset[1] = yWave;
        centered = phase - sWaveCenterX;
        waveOffset[2] = zWave;
        waveOffset[0] = sWaveAmplitudeX * centered;
        applyWaveKick(*(void **)((char *)object + 0x26C4), fallVector, upVector, waveOffset, zeroVector);
    }
    if (*(int *)((char *)object + 0x26C8) != 0) {
        positionOffset[0] = *(float *)((char *)object + 0x118) * sPositionWaveScale;
        positionOffset[1] = *(float *)((char *)object + 0x11C) * sPositionWaveScale;
        positionOffset[2] = *(float *)((char *)object + 0x120) * sPositionWaveScale;
        applyWaveKick(*(void **)((char *)object + 0x26C8), fallVector, upVector, positionOffset, zeroVector);
    }
#undef WAVE_CENTER_Z
}
#pragma pop
extern void extractPolyShapeData(void *, unsigned int *, unsigned int *, unsigned int *);
void fn_8018A9F0(void *arg0, void *arg1)
{
  int sp20;
  int sp28;
  int sp24;
  int sp1C;
  int sp18;
  int sp14;
  void *sp10;
  float spC;
  float sp8;
  float f[11];
  float temp_f8_2;
  float temp_f8;
  float temp_f7_2;
  float temp_f7;
  float temp_f6_2;
  float temp_f6;
  float temp_f1;
  int temp_r0;
  int temp_r3;
  int temp_r3_2;
  int var_r3;
  int var_r5;
  int var_r6;
  int var_r6_2;
  int var_r7;
  void *temp_r3_3;
  void *temp_r3_4;
  void *temp_r3_5;
  void *temp_r3_6;
  void *temp_r3_7;
  void *temp_r4;
  void *temp_r4_2;
  void *temp_r4_3;
  void *temp_r4_4;
  void *temp_r5;
  if ((*((int *) (((char *) arg0) + 0x26C4))) != 0)
  {
    sp28 = 0; sp24 = 0; sp20 = 0;
    extractPolyShapeData(*((void **) (((char *) arg0) + 0x26C4)), (unsigned int *) (&sp20), (unsigned int *) (&sp28), (unsigned int *) (&sp24));
    var_r6 = 0;
    if ((*((int *) ((*((char **) (((char *) arg0) + 0x26C0))) + 0xA4))) > 0)
    {
      var_r5 = 0;
      while (var_r6 < (*((int *) ((*((char **) (((char *) arg0) + 0x26C0))) + 0xA4))))
      {
        temp_r4 = *((void **) (((char *) arg0) + 0x26C0));
        temp_r3 = *((int *) ((((char *) temp_r4) + var_r5) + 0x20));
        var_r5 += 4;
        temp_r3_2 = temp_r3 * 0xC;
        temp_r4_2 = (void *) (((char *) sp28) + temp_r3_2);
        temp_f8 = (*((float *) temp_r4_2)) - (*((float *) (((char *) arg0) + 0x94)));
        temp_r3_3 = ((char *) arg1) + (((*((int *) (((char *) temp_r4) + 0xA0))) + var_r6) * 0xC);
        var_r6 += 1;
        *((float *) (((char *) temp_r3_3) + 0xE24)) = temp_f8;
        temp_f7 = (*((float *) (((char *) temp_r4_2) + 4))) - (*((float *) (((char *) arg0) + 0x98)));
        *((float *) (((char *) temp_r3_3) + 0xE28)) = temp_f7;
        temp_f6 = (*((float *) (((char *) temp_r4_2) + 8))) - (*((float *) (((char *) arg0) + 0x9C)));
        *((float *) (((char *) temp_r3_3) + 0xE2C)) = temp_f6;
        {
          float c70 = *((float *) (((char *) arg0) + 0x70));
          float c7C = *((volatile float *) (((char *) arg0) + 0x7C));
          float c74 = *((volatile float *) (((char *) arg0) + 0x74));
          float c80 = *((float *) (((char *) arg0) + 0x80));
          float p1 = temp_f8 * c70;
          float p0 = temp_f7 * c74;
          float p2 = temp_f8 * c7C;
          float p3 = temp_f7 * c80;
          float c78 = *((float *) (((char *) arg0) + 0x78));
          float p4 = temp_f6 * c78;
          float c88 = *((float *) (((char *) arg0) + 0x88));
          float p5 = (p1) + (p0);
          float c84 = *((float *) (((char *) arg0) + 0x84));
          float c8C = *((float *) (((char *) arg0) + 0x8C));
          float p6 = temp_f8 * c88;
          float p8 = p2 + p3;
          float p7 = temp_f7 * c8C;
          float c90 = *((float *) (((char *) arg0) + 0x90));
          float out0 = p4 + p5;
          float p9 = temp_f6 * c84;
          float p10 = p6 + p7;
          float p11 = temp_f6 * c90;
          *((float *) (((char *) temp_r3_3) + 0xE24)) = out0;
          *((float *) (((char *) temp_r3_3) + 0xE28)) = p9 + p8;
          *((float *) (((char *) temp_r3_3) + 0xE2C)) = p11 + p10;
        }
      }

    }
  }
  if ((*((int *) (((char *) arg0) + 0x26C8))) != 0)
  {
    sp18 = 0; sp14 = 0; sp1C = 0;
    extractPolyShapeData(*((void **) (((char *) arg0) + 0x26C8)), (unsigned int *) (&sp14), (unsigned int *) (&sp1C), (unsigned int *) (&sp18));
    var_r7 = 0;
    if ((*((int *) ((*((char **) (((char *) arg0) + 0x26C0))) + 0xC8))) > 0)
    {
      var_r3 = 0xC; var_r6_2 = 0;
      while (var_r7 < (*((int *) ((*((char **) (((char *) arg0) + 0x26C0))) + 0xC8))))
      {
        temp_r4_3 = ((char *) (*((void **) (((char *) arg0) + 0x26C0)))) + var_r6_2;
        temp_r0 = *((int *) (((char *) temp_r4_3) + 0xAC));
        var_r6_2 += 8;
        temp_f1 = *((float *) (((char *) sp1C) + var_r3));
        temp_r5 = ((char *) sp1C) + var_r3;
        var_r3 += 0x18;
        temp_f8_2 = temp_f1 - (*((float *) (((char *) arg0) + 0x94)));
        temp_r4_4 = ((char *) arg1) + ((*((int *) (((char *) temp_r4_3) + 0xAC))) * 0xC);
        *((float *) (((char *) temp_r4_4) + 0xE24)) = temp_f8_2;
        var_r7 += 1;
        temp_f7_2 = (*((float *) (((char *) temp_r5) + 4))) - (*((float *) (((char *) arg0) + 0x98)));
        *((float *) (((char *) temp_r4_4) + 0xE28)) = temp_f7_2;
        temp_f6_2 = (*((float *) (((char *) temp_r5) + 8))) - (*((float *) (((char *) arg0) + 0x9C)));
        *((float *) (((char *) temp_r4_4) + 0xE2C)) = temp_f6_2;
        {
          float c70 = *((float *) (((char *) arg0) + 0x70));
          float c74 = *((volatile float *) (((char *) arg0) + 0x74));
          float p0 = temp_f7_2 * c74;
          float c7C = *((volatile float *) (((char *) arg0) + 0x7C));
          float c80 = *((float *) (((char *) arg0) + 0x80));
          float p1 = temp_f8_2 * c70;
          float p2 = temp_f8_2 * c7C;
          float p3 = temp_f7_2 * c80;
          float c78 = *((volatile float *) (((char *) arg0) + 0x78));
          float p4 = temp_f6_2 * c78;
          float c88 = *((float *) (((char *) arg0) + 0x88));
          float c8C = *((volatile float *) (((char *) arg0) + 0x8C));
          float p5 = p1 + p0;
          float c84 = *((float *) (((char *) arg0) + 0x84));
          float p6 = temp_f8_2 * c88;
          float p7 = temp_f7_2 * c8C;
          float c90 = *((float *) (((char *) arg0) + 0x90));
          float out0 = p4 + p5;
          float p8 = p2 + p3;
          float p9 = temp_f6_2 * c84;
          float p10 = p6 + p7;
          float p11 = temp_f6_2 * c90;
          *((float *) (((char *) temp_r4_4) + 0xE24)) = out0;
          *((float *) (((char *) temp_r4_4) + 0xE28)) = p9 + p8;
          *((float *) (((char *) temp_r4_4) + 0xE2C)) = p11 + p10;
        }
      }

    }
  }
  sp10 = 0;
  if (1)
  {
    { void *__fence_sp10; do { __fence_sp10 = sp10; } while (0); getCCRecordBase(*((int *) (((char *) arg0) + 0x1EC)), (int *) (&__fence_sp10)); }
    {
      float zero = lbl_80561CAC;
      *((int *) (&f[6])) = *((int *) (((char *) sp10) + 0x7C));
      sp8 = f[6];
      *((int *) (&f[3])) = *((int *) (((char *) sp10) + 0x70));
      *((int *) (&f[4])) = *((int *) (((char *) sp10) + 0x74));
      *((int *) (&f[5])) = *((int *) (((char *) sp10) + 0x78));
      spC = sp8;
      f[7] = f[3]; f[9] = f[5]; f[10] = spC; f[0] = f[3];
      f[8] = f[4];
      sp20 = ((*((int *) ((*((char **) (((char *) arg0) + 0x26C0))) + 0xCC))) * 0xC); temp_r3_4 = ((char *) arg1) + sp20;
      f[1] = f[4];
      *((float *) (((char *) temp_r3_4) + 0xE28)) = (*((float *) (((char *) arg0) + 0x5AC))) + ((*((float *) (((char *) arg1) + 0x80))) + f[3]);
      *((float *) (((char *) temp_r3_4) + 0xE24)) = zero;
      *((float *) (((char *) temp_r3_4) + 0xE2C)) = zero;
      f[2] = f[5];
      temp_r3_5 = ((char *) arg1) + ((*((int *) ((*((char **) (((char *) arg0) + 0x26C0))) + 0xD0))) * 0xC);
      *((float *) (((char *) temp_r3_5) + 0xE24)) = zero;
      *((float *) (((char *) temp_r3_5) + 0xE28)) = (*((float *) (((char *) arg0) + 0x5AC))) + (f[8] + (*((float *) (((char *) arg1) + 0xEC))));
      *((float *) (((char *) temp_r3_5) + 0xE2C)) = zero;
      temp_r3_6 = ((char *) arg1) + ((*((int *) ((*((char **) (((char *) arg0) + 0x26C0))) + 0xD4))) * 0xC);
      *((float *) (((char *) temp_r3_6) + 0xE28)) = (*((float *) (((char *) arg0) + 0x5AC))) + ((*((float *) (((char *) arg1) + 0x158))) + f[9]);
      *((float *) (((char *) temp_r3_6) + 0xE24)) = zero;
      *((float *) (((char *) temp_r3_6) + 0xE2C)) = zero;
      sp28 = ((*((int *) ((*((char **) (((char *) arg0) + 0x26C0))) + 0xD8))) * 0xC); temp_r3_7 = ((char *) arg1) + sp28;
      *((float *) (((char *) temp_r3_7) + 0xE24)) = zero;
      *((float *) (((char *) temp_r3_7) + 0xE28)) = (*((float *) (((char *) arg0) + 0x5AC))) + ((*((float *) (((char *) arg1) + 0x1C4))) + f[10]);
      *((float *) (((char *) temp_r3_7) + 0xE2C)) = zero;
    }
  }
  *((int *) (((char *) arg1) + 0xFA4)) = *((int *) ((*((char **) (((char *) arg0) + 0x26C0))) + 0xDC));
}

/* Store a float at +0x25DC of the truck object, the first of the triplet
 * +0x25DC/+0x25E0/+0x25E4 that reset code (resetVehicleState/fn_80183E7C) sets to 0/0/1.
 * Twin setter of setTruckSteerValue, which the same field's steering callers use. */
void setTruckFloat25DC(void *truck, f32 value) { *(f32 *)((u8 *)truck + 0x25DC) = value; }

/* Set the truck's +0x25DC physics float (same field as setTruckFloat25DC); callers such
 * as smoothSteeringToward feed it a computed, sign-checked position value. */
/* Stores a float into the truck's steering value field at offset 0x25DC. */ void setTruckSteerValue(void *truck, f32 value) { *(f32 *)((u8 *)truck + 0x25DC) = value; }

/* Set the truck's steering float at +0x25E0, the middle of the triplet at
 * +0x25DC/+0x25E0/+0x25E4 that reset code (resetVehicleState) zeroes to 0/0/1. */
void setTruckSteeringField25E0(void *truck, f32 value) {
    *(f32 *)((u8 *)truck + 0x25E0) = value;
}

/* Set the truck physics brake scalar at +0x25E4 (0 = coasting, 1 = full brake;
   setDriverBrake forwards the clamped request, and resetVehicleState restores 1.0). */
void setTruckBrakeValue(void *truck, f32 value) { *(f32 *)((u8 *)truck + 0x25E4) = value; }

/* Set the truck's float at +0x25E8, one of the run of interpolated/reset
 * physics fields (0/1 by convention) around +0x25D0..+0x25F8. */
void setTruckFloat25E8(void *truck, f32 value) {
    *(f32 *)((u8 *)truck + 0x25E8) = value;
}

/* Set the car's float at +0x25EC, the last of the contiguous setter fields +0x25DC/+0x25E0/+0x25E4/+0x25E8/+0x25EC written per frame by the driving and replay logic. */ void setTruckFloat25EC(void *car, float value) {
    /* Set the car's float tuning parameter at offset 0x25EC (one of a run of interpolated fields). */
    *(float *)((unsigned char *)car + 0x25EC) = value;
}

/* Set field +8 of this car's 0x9C-byte record in gCarStateRecords to value,
 * indexing by the car's element index at +0x1EC. */
/* Set the gear-direction field (+8) of this car's 0x9C-byte state record in gCarStateRecords, indexed by the car's element index at +0x1EC. */ void setCarGearDir(void *car, int gearDir) {
    *(int *)((unsigned char *)(gCarStateRecords + *(int *)((unsigned char *)car + 0x1EC) * 0x9C) + 8) = gearDir;
}

extern int gCarStateRecords;
/* Reset the gear-direction field (+8) of this car's 0x9C-byte state record to the -10 default. */ void resetCarGearDir(void *car) {
    /* Reset field +8 of this car's 0x9C-byte state record in gCarStateRecords to -10. */
    *(int *)((unsigned char *)(gCarStateRecords + *(int *)((unsigned char *)car + 0x1EC) * 0x9C) + 8) = -10;
}

/* Set this object's car-element +8 field to -10, indexing the 0x9C-byte entry set by the object's element index at +0x1EC. */
/* Reset field +8 of this object's 0x9C-byte car-engine-sound state record in gCarStateRecords (indexed by element index at +0x1EC) to the -10 sentinel. */ void resetCarStateRecordField8(void *object) {
    *(int *)((unsigned char *)(gCarStateRecords + *(int *)((unsigned char *)object + 0x1EC) * 0x9C) + 8) = -10;
}

/* Set the truck's state byte at +0x260D, beside the mirror flag at +0x260C;
 * shutdownPlayerDriver clears it (with 0x2680/0x260E/0x260C) when a driver quits. */
void setTruckStateFlag260D(void *truck, signed char value) {
    *((signed char *)truck + 0x260D) = value;
}

/* Store a float tuning value at +0x2600 of the car object (field next to +0x2604). */
void setCarFloat2600(void *car, f32 value) { *(f32 *)((u8 *)car + 0x2600) = value; }

/* Store a float tuning value at +0x2604 of the car object (field next to +0x2600). */
void setCarFloat2604(void *car, f32 value) { *(f32 *)((u8 *)car + 0x2604) = value; }

extern f32 getDefaultOffsetX(void);
/* Default virtual getter: this base object holds no x offset, so it returns 0.0f.
 * First of the four consecutive 0.0f getters at 0x8018AE3C/44/4C/54; callers add
 * the value to the x component of a position vector (see writeAxParamsFromSource). */
f32 getDefaultOffsetX(void) {
    return F_0;
}

extern f32 returnConstantZero_8018AE44(void);
/* Virtual getter stub (one of the getDefaultOffsetX/44/4C/54 siblings): the object
 * stores no value for this float parameter, so it returns the constant 0.0f. */
f32 returnConstantZero_8018AE44(void) {
    return 0.0f;
}

extern f32 getDefaultOffsetZ(void);
/* Default virtual getter: this base object holds no offset, so it returns 0.0f. Third of the four consecutive 0.0f getters at 0x8018AE3C/44/4C/54; callers add the value to the z component of a position vector. */ f32 getDefaultOffsetZ(void) {
    return F_0;
}

extern f32 getZeroFloatParam(void);
/* Virtual getter that truck objects answer with the constant 0.0f: the object is
   ignored (like the twin stubs getDefaultOffsetX/returnConstantZero_8018AE44/getDefaultOffsetZ); callers such as
   writeAxParamsFromSource just read a zero parameter from it. */
f32 getZeroFloatParam(void) {
    return F_0;
}

/* Returns the shared vector at sSharedDefaultVector, marking the one-time init flag
 * sSharedVectorInitFlag on first use. */
/* Return the shared sSharedDefaultVector, marking sSharedVectorInitFlag on first use. */ char *getSharedDefaultVector(void) {
    if (sSharedVectorInitFlag == 0) {
        sSharedVectorInitFlag = 1;
    }
    return sSharedDefaultVector;
}

/* Return an LFO scale factor based on the sine table state and object thresholds. */
/* Return the crash-wave velocity scale for the caller's velocity vector: 0.5f (F_0_5) only when the LFO sine-table word +4 is NOT 0x00180304 AND the object's field 0x25bc is <= s_floatEpsilon AND field 0xd4 is <= sWaveAmplitudeZ; otherwise 1.0f (lbl_80561DE0). */ /* Return the crash-wave velocity scale: 1.0f (lbl_80561DE0) unless the shared LFO sine-table word +4 is 0x00180304 with the object still (field 0x25bc <= epsilon) and its wave amplitude (0xd4) <= sWaveAmplitudeZ, in which case the caller's velocity is halved via 0.5f (F_0_5). */ float getLfoWaveVelocityScale(void *object) {
    void *table = getRaceStateBlock();
    int cond;
    if (*(u32 *)((u8 *)table + 4) - 0x00180000U == 0x304U) {
        return lbl_80561DE0;
    }
    cond = (*(float *)((u8 *)object + 0x25bc) > s_floatEpsilon);
    if (cond) {
        return lbl_80561DE0;
    }
    if (*(float *)((u8 *)object + 0xd4) > sWaveAmplitudeZ) {
        return lbl_80561DE0;
    }
    return lbl_80561CDC;
}

/* Empty stub (no operation). */
/* Empty shared car pre-update hook: preUpdateAndUpdateDriver calls it before dispatching the driver subobject's virtual slot 14. */ void noopCarPreUpdateHook(void) {

}

extern int isReplayPlayback(void);
extern void getCCRecordBase();
extern int *getWeatherState(void);
extern void resetSceneLights(void *);
extern void getCCRecordBase(int, int *);
#pragma push
#pragma opt_common_subs on
#pragma scheduling 603
#pragma cplusplus on
extern "C" void resetCarToDefaultAppearance(void *car) {
    struct Wheel {
        unsigned char pad0[0x3C];
        float radius;
        unsigned char pad1[0x30];
        int flags;
    };
    struct Vec4 {
        float x, y, z, w;
        Vec4() {}
        Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    };
    struct CarRecord {
        unsigned char pad0[0x70];
        Vec4 wheelRadii;
        unsigned char pad1[0xB0];
        Vec4 f130;
        Vec4 f140;
    };
    unsigned char *bytes = (unsigned char *)car;
    void *configPath;
    if (isReplayPlayback() == 0)
        configPath = bytes + 0x1E44;
    else
        configPath = bytes + 0x20F8;
    fn_8018F2C0(car, configPath);
    float radii[4];
    Wheel *wheels = (Wheel *)(bytes + 0x23AC);
    float radius0, radius3, radius2, radius1;
    wheels[0].flags &= ~8;
    radius0 = wheels[0].radius;
    radii[0] = radius0;
    wheels[1].flags &= ~8;
    radius1 = wheels[1].radius;
    radii[1] = radius1;
    wheels[2].flags &= ~8;
    radius2 = wheels[2].radius;
    radii[2] = radius2;
    wheels[3].flags &= ~8;
    radius3 = wheels[3].radius;
    radii[3] = radius3;
    CarRecord *record;
    getCCRecordBase(*(int *)(bytes + 0x1EC), (int *)&record);
    record->wheelRadii = Vec4(radii[0], radii[1], radii[2], radii[3]);
    record->f130 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    record->f140 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    if (*(int *)(bytes + 0x26B0) >= 0) {
        *(int *)(bytes + 0x26B0) = -1;
    }
    *(int *)(bytes + 0x1E40) = 0;
    if (*getWeatherState() == 1)
        resetSceneLights(car);
    *(float *)(bytes + 0x2650) = 0.0f;
    *(float *)(bytes + 0x264C) = 0.0f;
    *(float *)(bytes + 0x25C4) = 0.0f;
}
#pragma cplusplus off
#pragma pop
/* Return the car index: field +0x14 of the car's 0x9C-byte state record in gCarStateRecords, indexed by the record index at +0x1EC. */ int getCarIndex(void *car) {
    /* Returns field +0x14 of this car's 0x9C-byte state record in gCarStateRecords,
       indexed by the car's element index at +0x1EC. */
    return *(int *)((unsigned char *)(gCarStateRecords + *(int *)((unsigned char *)car + 0x1EC) * 0x9C) + 0x14);
}

/* Returns the max field (+0x20) of this car's 0x9C-byte engine-sound state record in gCarStateRecords, indexed by the element index at +0x1EC. */ int getCarEngineSoundMax(void *car) {
    /* Returns field +0x20 of this car's 0x9C-byte state record in gCarStateRecords,
       indexed by the car's element index at +0x1EC. */
    return *(int *)((unsigned char *)(gCarStateRecords + *(int *)((unsigned char *)car + 0x1EC) * 0x9C) + 0x20);
}

/* Run the physics update for this car (its object pointer stays in r3), then stamp the car's +0x26DC sample time with the current game time. */ void stampCarPhysicsTime(void *car) {
    /* Run the physics helper, then stamp this car's +0x26DC sample time with the current game time. */
    applyForceAtPointWrapper();
    *(float *)((unsigned char *)car + 0x26dc) = sCurrentGameTime;
}

/* Set this object's integer field at offset 0x2610 to value. */
/* Set the object's game/race state at +0x2610 (0 on reset, 2 when the race finishes, 3 on abend); the follow camera reads the same field to know whether a move is active. */ void setObjectGameState(void *object, int value) {
    *(int *)((unsigned char *)object + 0x2610) = value;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma inline_depth(0)
#pragma scheduling 603
void fn_8018B0D8(void *arg0, const void *arg1, const void *arg2, int *arg3, int *arg4, float farg0) {
    float mag;
    float v1, v2, t;
    int bit;
    int i, n;
    unsigned char tc;
    unsigned short t4;
    unsigned char *p5, *p6, *p7;
    int idx, tbl;
    signed char b17;
    unsigned char *src, *dst;
    float spC, sp8;
    int temp;
    int temp2;

    temp2 = (*(unsigned short *)((char *)arg2 + 0x3A) >> 9) & 1;
    temp = temp2;
    bit = temp;
    if (bit != 0) {
        fn_8017D160(arg0, (unsigned char *)arg1, (unsigned char *)arg1, arg3, arg4, farg0);
    } else {
        fn_8017D160(arg0, (unsigned char *)arg1, (unsigned char *)arg2, arg3, arg4, farg0);
    }

    mag = PSVECMag((char *)arg0 + 0x118);
    {
        unsigned short x = *(unsigned short *)((char *)arg2 + 0x20);
        float z = lbl_80561CAC;
        float sc = lbl_80561F54;
        float one = lbl_80561CD0;
        *(float *)((char *)arg0 + 0x25D4) = *(float *)((char *)arg0 + 0x25CC) = *(float *)((char *)arg0 + 0x25D8) = mag;
        t = (one < (((float)x - z) / sc)) ? one : (((float)x - z) / sc);
        t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        v1 = lbl_80561F58 + t * lbl_80561F5C;
    }
    {
        unsigned short x = *(unsigned short *)((char *)arg1 + 0x20);
        t = (lbl_80561CD0 < (((float)x - lbl_80561CAC) / lbl_80561F54)) ? lbl_80561CD0 : (((float)x - lbl_80561CAC) / lbl_80561F54);
        t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        v2 = lbl_80561F58 + t * lbl_80561F5C;
    }
    *(float *)((char *)arg0 + 0x25D0) = v2 + farg0 * (v1 - v2);

    {
        unsigned char x = *(unsigned char *)((char *)arg2 + 0x22);
        t = (lbl_80561CD0 < (((float)x - lbl_80561CAC) / lbl_80561F60)) ? lbl_80561CD0 : (((float)x - lbl_80561CAC) / lbl_80561F60);
        t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        v1 = lbl_80561F64 + t * lbl_80561E60;
    }
    {
        unsigned char x = *(unsigned char *)((char *)arg1 + 0x22);
        t = (lbl_80561CD0 < (((float)x - lbl_80561CAC) / lbl_80561F60)) ? lbl_80561CD0 : (((float)x - lbl_80561CAC) / lbl_80561F60);
        t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        v2 = lbl_80561F64 + t * lbl_80561E60;
    }
    v1 = v2 + farg0 * (v1 - v2);
    *(float *)((char *)arg0 + 0x25DC) = *(float *)((char *)arg0 + 0x25F0) = v1;

    tc = *(unsigned char *)((char *)arg1 + 0x3C);
    if (tc != 0) {
        if (bit != 0) {
            t = (lbl_80561CD0 < (((float)tc - lbl_80561CAC) / lbl_80561F60)) ? lbl_80561CD0 : (((float)tc - lbl_80561CAC) / lbl_80561F60);
            t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        } else {
            unsigned char bb = *(unsigned char *)((char *)arg2 + 0x3C);
            t = (lbl_80561CD0 < (((float)bb - lbl_80561CAC) / lbl_80561F60)) ? lbl_80561CD0 : (((float)bb - lbl_80561CAC) / lbl_80561F60);
            t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
            t = (lbl_80561CD0 < (((float)tc - lbl_80561CAC) / lbl_80561F60)) ? lbl_80561CD0 : (((float)tc - lbl_80561CAC) / lbl_80561F60);
            t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        }
    }

    {
        float z = lbl_80561CAC;
        float one = lbl_80561CD0;
        float prod = (*(float *)((char *)arg0 + 0x25F0)) * (*(float *)((char *)arg0 + 0x5B0));
        unsigned char x = *(unsigned char *)((char *)arg2 + 0x23);
        *(float *)((char *)arg0 + 0x251C) = *(float *)((char *)arg0 + 0x24A8) = z;
        *(float *)((char *)arg0 + 0x25E8) = *(float *)((char *)arg0 + 0x25F8) = one;
        *(float *)((char *)arg0 + 0x2434) = *(float *)((char *)arg0 + 0x23C0) = prod;
        t = (one < (((float)x - z) / lbl_80561F60)) ? one : (((float)x - z) / lbl_80561F60);
        t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        v1 = lbl_80561CAC + t * lbl_80561CD0;
    }
    {
        unsigned char x = *(unsigned char *)((char *)arg1 + 0x23);
        t = (lbl_80561CD0 < (((float)x - lbl_80561CAC) / lbl_80561F60)) ? lbl_80561CD0 : (((float)x - lbl_80561CAC) / lbl_80561F60);
        t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        v2 = lbl_80561CAC + t * lbl_80561CD0;
    }
    setTruckSteeringField25E0(arg0, v2 + farg0 * (v1 - v2));

    {
        unsigned char x = *(unsigned char *)((char *)arg2 + 0x24);
        t = (lbl_80561CD0 < (((float)x - lbl_80561CAC) / lbl_80561F60)) ? lbl_80561CD0 : (((float)x - lbl_80561CAC) / lbl_80561F60);
        t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        v1 = lbl_80561CAC + t * lbl_80561CD0;
    }
    {
        unsigned char x = *(unsigned char *)((char *)arg1 + 0x24);
        t = (lbl_80561CD0 < (((float)x - lbl_80561CAC) / lbl_80561F60)) ? lbl_80561CD0 : (((float)x - lbl_80561CAC) / lbl_80561F60);
        t = (t > lbl_80561CAC) ? t : lbl_80561CAC;
        v2 = lbl_80561CAC + t * lbl_80561CD0;
    }
    setTruckBrakeValue(arg0, v2 + farg0 * (v1 - v2));

    t4 = *(unsigned short *)((char *)arg1 + 0x3A);
    *(int *)((char *)arg0 + 4) = (int)(t4 | *(unsigned short *)((char *)arg2 + 0x3A));
    *(signed char *)((char *)arg0 + 0x260D) = (signed char)((t4 >> 8) & 1);

    p5 = (unsigned char *)arg0 + 0x23AC;
    p6 = (unsigned char *)arg1 + 0x26;
    p7 = (unsigned char *)arg2 + 0x26;
    {
        float cn100 = lbl_80561EE4;
        float c200 = lbl_80561D28;
        float c2pi = lbl_80561E6C;
        float cpi = lbl_80561E70;
        float cn2pi = lbl_80561F68;
        float c4pi = lbl_80561F6C;
        float c2 = lbl_80561CD8;
        float c255 = lbl_80561F60;
        float c0 = lbl_80561CAC;
        float c1 = lbl_80561CD0;
        float c10 = lbl_80561D34;
        for (i = 0; i < 4; i++) {
            
            {
                unsigned char x = *(p7 + 2);
                t = (c1 < (((float)x - c0) / c255)) ? c1 : (((float)x - c0) / c255);
                t = (t > c0) ? t : c0;
                v1 = c0 + t * c2;
            }
            {
                unsigned char x = *(p6 + 2);
                t = (c1 < (((float)x - c0) / c255)) ? c1 : (((float)x - c0) / c255);
                t = (t > c0) ? t : c0;
                v2 = c0 + t * c2;
            }
            v1 = v2 + farg0 * (v1 - v2);
            *(float *)(p5 + 0xC) = v1;
            *(float *)(p5 + 0x1C) = v1;

            {
                unsigned char x = *(p6 + 0);
                t = (c1 < (((float)x - c0) / c255)) ? c1 : (((float)x - c0) / c255);
                t = (t > c0) ? t : c0;
                v2 = cn2pi + t * c4pi;
            }
            {
                unsigned char x = *(p7 + 0);
                t = (c1 < (((float)x - c0) / c255)) ? c1 : (((float)x - c0) / c255);
                t = (t > c0) ? t : c0;
                v1 = cn2pi + t * c4pi;
            }
            if (v1 <= v2) {
                if ((v2 - v1) > cpi) {
                v1 += c2pi;
            }
            } else {
                if ((v1 - v2) > cpi) v2 += c2pi;
            }
            *(float *)(p5 + 8) = v2 + farg0 * (v1 - v2);

            {
                unsigned char x = *(p7 + 1);
                t = (c1 < (((float)x - c0) / c255)) ? c1 : (((float)x - c0) / c255);
                t = (t > c0) ? t : c0;
                v1 = cn100 + t * c200;
            }
            {
                unsigned char x = *(p6 + 1);
                t = (c1 < (((float)x - c0) / c255)) ? c1 : (((float)x - c0) / c255);
                t = (t > c0) ? t : c0;
                v2 = cn100 + t * c200;
            }
            *(float *)(p5 + 0) = v2 + farg0 * (v1 - v2);

            {
                unsigned char x = *(p7 + 3);
                t = (c1 < (((float)x - c0) / c255)) ? c1 : (((float)x - c0) / c255);
                t = (t > c0) ? t : c0;
                v1 = c0 + t * c10;
            }
            {
                unsigned char x = *(p6 + 3);
                t = (c1 < (((float)x - c0) / c255)) ? c1 : (((float)x - c0) / c255);
                t = (t > c0) ? t : c0;
                v2 = c0 + t * c10;
            }
            *(float *)(p5 + 0x68) = v2 + farg0 * (v1 - v2);

            tc = *(p6 + 4);
            *(int *)(p5 + 0x70) = (int)tc;
            *(signed char *)(p5 + 0x6C) = 1;
            *(signed char *)(p5 + 0x20) = (signed char)(tc & 1);
            p5 += 0x74;
            p6 += 5;
            p7 += 5;
        }
    }

    b17 = *(signed char *)((char *)arg1 + 0x25);
    idx = *(int *)((char *)arg0 + 0x1EC);
    tbl = gCarStateRecords;
    *(int *)(tbl + idx * 0x9C + 0x14) = (int)b17;
    *(int *)(tbl + idx * 0x9C + 8) = (int)b17;
    *(int *)((char *)arg0 + 0x2678) = *(int *)((char *)arg1 + 0x40);
    *arg4 = 0x44;
    *arg3 = 0x44;

    dst = (unsigned char *)&spC;
    src = (unsigned char *)arg2 + 8;
    n = 4;
    while (--n >= 0) {
        *dst++ = *src++;
    }
    dst = (unsigned char *)&sp8;
    src = (unsigned char *)arg2 + 0x10;
    n = 4;
    while (--n >= 0) {
        *dst++ = *src++;
    }
    getGroundHeightAtAlias((char *)arg0 + 0x6C, spC, sp8);
}
extern void writeTransformKeyRecord(void);
extern int samplePathNodeValue(int);
extern float lbl_80561F54, lbl_80561F58, lbl_80561F5C, lbl_80561F60;
extern float lbl_80561F64, lbl_80561F68, lbl_80561F6C;
extern float lbl_80561CD0, lbl_80561CDC, lbl_80561D28, lbl_80561D34;
extern float lbl_80561E60, lbl_80561EE4;
#pragma cplusplus on

extern "C" int fn_8018BA54(void *arg0, void *arg1)
{
  float temp_f0;
  float second_offset;
  float temp_f0_2;
  float temp_f0_3;
  float temp_f0_4;
  float temp_f3;
  float color;
  float value3;
  float second_scale;
  float scaled1;
  float middle1;
  float output1;
  float var_f0;
  float var_f0_2;
  float var_f0_3;
  float var_f0_4;
  register float var_f2;
  float loop_max;
  float loop_height;
  float var_f3;
  float var_f3_2;
  float var_f4;
  float loop_x_scale;
  float loop_y_scale;
  float loop_x;
  float loop_height_scale;
  float loop_scale;
  float loop_base;
  float loop_min;
  int i;
  int var_r5;
  unsigned char *var_r3;
  unsigned char *var_r4;
  void *obj;
  void *ret;
  writeTransformKeyRecord();
  var_f2 = lbl_80561CD0;
  temp_f0 = ((*((float *) (((char *) arg0) + 0x25D0))) - lbl_80561F58) / lbl_80561F5C;
  var_f2 = (var_f2 < temp_f0) ? (var_f2) : (temp_f0);
  var_f2 = (var_f2 > lbl_80561CAC) ? (var_f2) : (lbl_80561CAC);
  var_f4 = lbl_80561CD0;
  scaled1 = var_f2 * lbl_80561F54;
  middle1 = scaled1 + lbl_80561CAC;
  output1 = lbl_80561CDC + middle1;
  second_scale = lbl_80561E60;
  second_offset = lbl_80561F64;
  *((short *) (((char *) arg1) + 0x20)) = (short) output1;
  temp_f0_2 = ((*((float *) (((char *) arg0) + 0x25F0))) - second_offset) / second_scale;
  var_f4 = (var_f4 < temp_f0_2) ? (var_f4) : (temp_f0_2);
  var_f4 = (var_f4 > lbl_80561CAC) ? (var_f4) : (lbl_80561CAC);
  var_f3 = lbl_80561CD0;
  middle1 = lbl_80561CAC;
  *((signed char *) (((char *) arg1) + 0x22)) = (signed char) (lbl_80561CDC + (middle1 + (var_f4 * lbl_80561F60)));
  temp_f0_3 = ((*((float *) (((char *) arg0) + 0x25F4))) - middle1) / var_f3;
  var_f3 = (var_f3 < temp_f0_3) ? (var_f3) : (temp_f0_3);
  var_f3 = (var_f3 > lbl_80561CAC) ? (var_f3) : (lbl_80561CAC);
  var_f3_2 = lbl_80561CD0;
  middle1 = lbl_80561CAC;
  *((signed char *) (((char *) arg1) + 0x23)) = (signed char) (lbl_80561CDC + (middle1 + (var_f3 * lbl_80561F60)));
  temp_f0_4 = ((*((float *) (((char *) arg0) + 0x25E4))) - middle1) / var_f3_2;
  var_f3_2 = (var_f3_2 < temp_f0_4) ? (var_f3_2) : (temp_f0_4);
  var_f3_2 = (var_f3_2 > lbl_80561CAC) ? (var_f3_2) : (lbl_80561CAC);
  temp_f3 = lbl_80561CAC + (var_f3_2 * lbl_80561F60);
  color = lbl_80561CDC + temp_f3;
  value3 = lbl_80561CDC + (lbl_80561CAC + (lbl_80561F60 * lbl_80561CD0));
  *((signed char *) (((char *) arg1) + 0x24)) = (signed char) color;
  *((signed char *) (((char *) arg1) + 0x3C)) = (0, (signed char) value3);
  obj = *((void **) (((char *) arg0) + ((0, 0x270))));
  ret = ((BA54CallObj *) obj)->method4();
  *((int *) (((char *) arg1) + 0x40)) = ((int (*)(void *, void *)) samplePathNodeValue)(ret, ((char *) ret) + 4);
  if ((*((unsigned char *) (((char *) arg1) + 0x3C))) == 0)
  {
    *((unsigned char *) (((char *) arg1) + 0x3C)) = 1;
  }
  *((short *) (((char *) arg1) + 0x3A)) = *((int *) (((char *) arg0) + 4));
  loop_base = lbl_80561CDC;
  loop_min = lbl_80561CAC;
  loop_max = lbl_80561CD0;
  var_r4 = ((unsigned char *) arg1) + 0x26;
  {
    int idx = *((int *) (((char *) arg0) + 0x1EC));
    int table = gCarStateRecords;
    *((unsigned char *) (((char *) arg1) + 0x25)) = *((int *) ((((((table + (idx * 0x9C)) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) + 0x14));
  }
  loop_scale = lbl_80561F60;
  loop_height = lbl_80561F68;
  loop_x = lbl_80561EE4;
  var_r3 = ((unsigned char *) arg0) + 0x23AC;
  loop_y_scale = lbl_80561D34;
  loop_x_scale = lbl_80561D28;
  loop_height_scale = lbl_80561F6C;
  for (i = 0; i < 4; i++)
  {
    var_r5 = *((int *) (var_r3 + 0x70));
    if ((*((unsigned char *) (var_r3 + 0x20))) != 0)
    {
      var_r5 |= 1;
    }
    var_f0 = ((*((float *) (var_r3 + 0xC))) - loop_min) * loop_base;
    var_f0 = (loop_max < var_f0) ? (loop_max) : (var_f0);
    var_f0 = (var_f0 > loop_min) ? (var_f0) : (loop_min);
    var_r4[2] = (signed char) (loop_base + (loop_min + (var_f0 * loop_scale)));
    var_f0_2 = ((*((float *) (var_r3 + 8))) - loop_height) / loop_height_scale;
    var_f0_2 = (loop_max < var_f0_2) ? (loop_max) : (var_f0_2);
    var_f0_2 = (var_f0_2 > loop_min) ? (var_f0_2) : (loop_min);
    var_r4[0] = (signed char) (loop_base + (loop_min + (var_f0_2 * loop_scale)));
    var_f0_3 = ((*((float *) (var_r3 + 0))) - loop_x) / loop_x_scale;
    var_f0_3 = (loop_max < var_f0_3) ? (loop_max) : (var_f0_3);
    var_f0_3 = (var_f0_3 > loop_min) ? (var_f0_3) : (loop_min);
    var_r4[1] = (signed char) (loop_base + (loop_min + (var_f0_3 * loop_scale)));
    var_f0_4 = ((*((float *) (var_r3 + 0x68))) - loop_min) / loop_y_scale;
    var_f0_4 = (loop_max < var_f0_4) ? (loop_max) : (var_f0_4);
    var_f0_4 = (var_f0_4 > loop_min) ? (var_f0_4) : (loop_min);
    var_r3 += 0x74;
    var_r4[3] = (signed char) (loop_base + (loop_min + (var_f0_4 * loop_scale)));
    var_r4[4] = (signed char) var_r5;
    var_r4 += 5;
  }

  return 0x44;
}
#pragma cplusplus reset
/* Build an identity 3x4 transform (identity rotation, zero translation) and,
 * if the object has a debug-draw handle at +0x26C4, draw its wireframe through
 * that transform with drawMeshWireframe. */
/* Build an identity 3x4 transform and, if the object's texture-pattern handle at +0x26C4 is set, draw its wireframe with drawMeshWireframe. */ void drawTexturePatternWireframe(void *object) {
    f32 matrixData[12];
    f32 *matrix = matrixData;
    int debugHandle;
    matrixData[0]=1.0f; matrixData[1]=0.0f; matrixData[2]=0.0f; matrixData[3]=0.0f;
    matrixData[4]=1.0f; matrixData[5]=0.0f; matrixData[6]=0.0f; matrixData[7]=0.0f;
    matrixData[8]=1.0f; matrixData[9]=0.0f; matrixData[10]=0.0f; matrixData[11]=0.0f;
    debugHandle=*(int *)((u8 *)object+0x26C4);
    if(debugHandle) drawMeshWireframe(debugHandle,matrix);
}

extern float __fabsf(float);
#pragma push
#pragma small_data off
__declspec(section ".data") extern float s_floatEpsilon;
extern void scaleCollisionGroup(void *, float);
/* Update the object's scale factor and recompute cached values derived from it when the new scale differs significantly. */
/* Sets the vehicle's scale factor at +0x5E4 when it changed by more than s_floatEpsilon, rescaling the +0x268 sub-object and the cached size fields (area fields by scale^2, lengths by scale), then re-applies tuning via applyVehicleTuning. */ void updateVehicleScale(void *vehicle, float newScale) {
    char *base = (char *)vehicle;
    double absDelta = __fabsf(*(float *)(base + 0x5E4) - newScale);
    float delta = (float)absDelta;
    if (!(delta <= s_floatEpsilon)) {
        double scaleAsDouble = newScale;
        float scale;
        float scaleSquared;
        *(float *)(base + 0x5E4) = newScale;
        scaleCollisionGroup((void *)*(int *)(base + 0x268), (float)scaleAsDouble);
        scale = *(float *)(base + 0x5E4);
        scaleSquared = scale * scale;
        *(float *)(base + 0x330) = *(float *)(base + 0x468) * scaleSquared;
        *(float *)(base + 0x334) = *(float *)(base + 0x46C) * scaleSquared;
        *(float *)(base + 0x338) = *(float *)(base + 0x470) * scaleSquared;
        *(float *)(base + 0x344) = *(float *)(base + 0x47C) * scale;
        *(float *)(base + 0x33C) = *(float *)(base + 0x474) * scale;
        *(float *)(base + 0x340) = *(float *)(base + 0x478) * scale;
        *(float *)(base + 0x34C) = *(float *)(base + 0x484) * scale;
        *(float *)(base + 0x3AC) = scale * *(float *)(base + 0x4E4);
        *(float *)(base + 0x3D0) = scale * *(float *)(base + 0x508);
        *(float *)(base + 0x3F4) = scale * *(float *)(base + 0x52C);
        *(float *)(base + 0x418) = scale * *(float *)(base + 0x550);
        ((void (*)(void *))applyVehicleTuning)(vehicle);
    }
}
#pragma pop
/* Initializes the pointed-to flag word with the default bitmask 0x0FF807FF. */
/* Writes the default model draw-flag word (0x0FF807FF) into *drawFlags before MRModel_SubmitInstanceAt. */ void initDefaultModelDrawFlags(int *drawFlags) { *drawFlags = 0x0FF807FF; }

/* Virtual/table slot that always returns the constant 0 (false); sibling of the empty stubs below. */
int zeroReturnVirtual(void) { return 0; }

/* No-op stub (empty function). */
/* Unreferenced empty stub between vtable accessor slots at 0x8018BF5C. */ void noopStub8018BF5C(void) {
}

/* Unreferenced empty stub (single blr) between the false-returning virtual zeroReturnVirtual and returnConstant_8018BF64. */ void noopStub8018BF60(void) {

}

/* Virtual accessor stub: always returns the fixed constant 0x44 (68). */
int returnConstant_8018BF64(void) {
    return 0x44;
}
extern int fn_80128668(void);
extern void updateNodeTransform(int, int, int, int, int, int, int);
extern void resetObjectFully(void *);
extern void resetVehicleState(void *);
extern int getRequestedPhysicsMode(void);
extern void updateCarColorFade(int);
extern void packCarColorState();
extern void CarStateCopyOut(int, void *);
extern void CarStateCopyIn(int, void *);
extern void constructPhob(void);
extern void initVehicleSlot(void *);
extern int gCarCount;
