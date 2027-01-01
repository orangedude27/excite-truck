// Code of main that had no source file yet: decomp.wtf gave it this one.
    // split_file divides it into the game's real files (file_status shows its range).

#include "game/ai_driver.h"

                      extern void fn_801958D8();
extern void resetTruckCountdown(void *);
extern void noopDriverMessageHook(void);
extern void fn_80195B28(void *, float);
extern void noopOffroadHook(void);
extern void initLateralDirectionScaleChecked(void *);
extern void fn_80196DC4(void *);
extern void fn_80195F6C(void *, void *);
extern void updateAiTuningBlend(void *);
extern void fn_80195654(void *, void *);
extern void transformPointToVehicleLocal(void *, void *);
    extern double mslSqrt(float);
    extern float sBoostWaitMin, sBoostWaitMax;
    extern float randFloatInRange(int, float, float);
    extern void destroySubobject(void *, int);
    extern int gInitDriverCount;
    extern float sCurrentGameTime, gLevelMin, gLevelMax, lbl_80562148, sSteerRateDecay, lbl_805621E4;
extern const float lbl_80562208;

      extern void computeAIDriverTargetPoint(AIDriver *, float *, float);
typedef struct { void *a; float b; int c; } Samp80194FD0;
extern void *getRegisteredObject();
extern int readProxPairDelta(void *, int, float *);
extern float lbl_805621C0, lbl_805621F0, lbl_805621F4, lbl_805621F8, lbl_805621FC, lbl_80562200, sTuning444, lbl_8056216C;
extern float carBoostMinDistSq, carBoostBase, carBoostScale, carBoostSide;
extern unsigned int s_optionFlags;
extern int defaultProxer;
typedef float (*Fn931AC)(void *, void *, void *, float, float, float, float);
typedef float (*Fn948B0)(void *, int, float);
typedef float (*Fn94FC8)(void *);
extern void advancePathFollower(void *, void *, void *, void *, void *, float);
#define F80194FD0(p, o) (*(float *)((unsigned char *)(p) + (o)))
#define P80194FD0(p, o) (*(void **)((unsigned char *)(p) + (o)))
#pragma cplusplus on
class Vt_80194C4C {
public:
    virtual void *v0();
    virtual void *v1();
    virtual void *v2();
    virtual void *v3();
    virtual void *v4();
    virtual void *v5();
    virtual void *v6();
    virtual void *v7();
    virtual void *v8();
};
class Vt_80194C4CController {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(float *, float *, int *);
    virtual void v10();
    virtual void v11();
};
class Vt_80194324 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(void *);
};
#pragma cplusplus reset
typedef unsigned char u8;
extern void *gAIDriverTable[];
extern float sSecondsPerFrame, sAccumulatedDriverSpeed;
extern int gCarTable[];
extern void *lbl_804349E0[];
extern char lbl_80333390[0x10000];
  void applyRandomSpinToVehicle(void *);
      void fn_80128668(void *);
    void resetSlotThrottleHold(void *, int);
    void runDriverPendingAction(void *);

#pragma cplusplus on
class DummyVt_80193CE0 {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
};
class Vt30_801944C0 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10();
    virtual void v30(int);
};
class DummyVt_80193D30_A {
public:
    virtual void d0();
    virtual void d1();
    virtual int d2();
};
class DummyVt_80193D30_B {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(const char *);
};
class DummyVt_80193D30_C {
public:
    virtual void d0();
    virtual void d1(int);
};
#pragma cplusplus reset
  
  extern char lbl_8055A4B8[8]; /* "console" */
extern float lbl_80562178, lbl_8056217C, gAiRemainingWeightMin;
extern float sAIEaseStep, lbl_8056224C;
extern void applyPhysicsImpulse(void *, float *, float *, float);
extern void fn_80193D30(void *);
extern int Abend_Log(const char *, ...);
extern char lbl_80333198[];

extern char lbl_80333158[];
extern float lbl_8055A488, lbl_8055A48C;
extern unsigned char lbl_8055E580;
extern unsigned int driverActionMode;
extern float lbl_8055E554, lbl_8055E56C, lbl_8055E568, lbl_8055E564;
extern float lbl_8055E544, sShakeOffsetMin, sShakeOffsetMax, lbl_8055E55C;
extern float lbl_8055E560, lbl_8055E570;
extern int lbl_8055E578;
extern float lbl_80562184, lbl_80562188, lbl_8056218C, lbl_80562190;
extern float lbl_80562194, lbl_80562198, lbl_8056219C;
extern void *getRaceStateBlock(void);
extern void *getLeagueData(int);
extern void formatDriverLabel(int, void *);
extern float getAiConfigFloat(void *, float);

#define __HI(x) *(int *)&x
extern float lbl_80562174, sClampMinusOne, lbl_805621B0, lbl_805621B4;
extern const float lbl_80562168;
extern float lbl_80333308[];
extern float lbl_8056220C;
extern float lbl_8055A488, lbl_8056215C;

/* If the AI-driver record at slotIndex is active, record player's car id (player+0x290) in the record's 0x2FC slot and set the record's 0x2FD marker to `value`; return 1 when applied. */
int assignCarToDriverSlot(void *player, int slotIndex, signed char value) {
    void *rec = gAIDriverTable[slotIndex];
    int applied = 0;
    if (rec != 0 && *((u8 *)rec + 0x2A4) != 0) {
        applied = 1;
        *((u8 *)rec + 0x2FC) = *((unsigned int *)((char *)player + 0x290));
        *((u8 *)player + 0x2FD) = value;
    }
    return applied;
}

/* Return the mode byte (+0x2FD, written by assignCarToDriverSlot) of the AIDriver
 * registered at slotIndex if that driver is enabled (+0x2A4); otherwise 0. */
u8 getSlotDriverMode(void *unused, int slotIndex) {
    void *entry;

    entry = gAIDriverTable[slotIndex];
    if (entry != 0 && *((u8 *)entry + 0x2A4) != 0)
        return *((u8 *)entry + 0x2FD);
    return 0;
}

/* Release the record's +0x2FC voice slot when it belongs to `playerId`: mark it 0xFF (unowned) and report success. */
/* If the driver slot's assignedCarId (+0x2FC) equals carId, clear it to 0xFF (unassigned) and return 1; else return 0. */ int releaseCarFromDriverSlot(void *driver, int carId) {
    u8 targetId = carId;
    if (*((u8 *)driver + 0x2FC) == targetId) {
        *((u8 *)driver + 0x2FC) = 0xFF;
        return 1;
    }
    return 0;
}

/* Reset the +0x304 counter of the racer registered at slotIndex to 20, if any. */
void resetSlotThrottleHold(void *unused, int slotIndex) {
    AIDriver *racer = (AIDriver *)gAIDriverTable[slotIndex];
    if (racer) racer->throttleHoldFrames = 20;
}

#pragma dont_inline on
/* Increment the +0x300 counter of the racer registered at slotIndex, if any. */ void incrementSlotDriverCounter(void *unused, int slotIndex) {
    /* Increment the +0x300 counter of the racer registered at slotIndex, if any. */
    void *entry = gAIDriverTable[slotIndex];
    if (entry) ++*(int *)((char *)entry + 0x300);
}
#pragma dont_inline reset

#pragma dont_inline on


/* Return the +0x2FE hit flag (cleared on a 0x6D target collision) of the racer registered at slotIndex, or 0 if the slot is empty. */ u8 getSlotDriverHitFlag(void *unused, int slotIndex) {
    void *racer;

    /* Read the +0x2FE byte of the racer registered at slotIndex, if one is registered. */
    racer = gAIDriverTable[slotIndex];
    if (racer != 0) return *((u8 *)racer + 0x2FE);
    return 0;
}
#pragma dont_inline reset

typedef float f32;
/* Truck object fields used by truckDirectionOverlap: forward direction at +0x54, position at +0x60. */
struct TruckPose { char pad[0x54]; float dir[3]; float pos[3]; };
f32 lerpByRemainingFraction(f32 numerator, f32 from, f32 to, f32 denominator) {
#define kOne gLevelMax
#define kZero gLevelMin
    /* Blend `from` toward `to` by the clamped remaining fraction 1 - numerator/denominator. */
    f32 t = kOne - numerator / denominator;
    t = (kOne < t) ? kOne : t;
    t = (t > kZero) ? t : kZero;
    return from + t * (to - from);
#undef kOne
#undef kZero
}

/* Return the remaining fraction 1 - numerator/denominator, clamped to [gAiRemainingWeightMin, 1]. */
float clampRemainingFraction(float numerator, float denominator) {
    float t = 1.0f - numerator / denominator;
    float minWeight = gAiRemainingWeightMin;
    t = (1.0f < t) ? 1.0f : t;
    if (t > minWeight) return t;
    return minWeight;
}

#pragma push
#pragma scheduling 603
void fn_8019321C(void *arg0, void *arg1, const void *arg2) {
    float out[2];
    float m[6];
    const float *src = (const float *)arg2;
    const float *pt = (const float *)arg1;
    float *dst = (float *)arg0;
    float x = src[6];
    float y = src[8];
    float len;
    float clamped;
    float scale;
    float dx;
    float dy;

    m[0] = x;
    m[1] = y;
    len = (float)mslSqrt(x * x + y * y);
    clamped = (0.01f > len) ? 0.01f : len;
    m[4] = src[9];
    scale = 1.0f / clamped;
    dx = m[0] * scale;
    dy = m[1] * scale;
    m[5] = src[11];
    m[0] = dx;
    m[1] = dy;
    m[2] = dy;
    m[3] = -dx;
    out[0] = m[2] * pt[0] + m[0] * pt[1] + m[4];
    out[1] = m[3] * pt[0] + m[1] * pt[1] + m[5];
    dst[0] = out[0];
    dst[1] = out[1];
}
#pragma pop
#pragma processor reset
extern float gLevelMax, lbl_80562148;
#pragma push
#pragma scheduling 603
void fn_8019330C(void *arg0, void *arg1, const void *arg2) {
    float d[2];
    float m[6];
    const float *src = (const float *)arg2;
    const float *pt = (const float *)arg1;
    float *out = (float *)arg0;
    float y;
    float x;
    float len;
    float floor;
    float clamped;
    float scale;
    float normDirY;
    float normDirX;
    float temp;

    x = src[6];
    y = src[8];
    len = x * x + y * y;
    m[0] = x;
    m[1] = y;
    len = (float)mslSqrt(len);
    floor = lbl_80562148;
    if (floor > len) {
        clamped = floor;
    } else {
        clamped = len;
    }
    scale = gLevelMax / clamped;
    normDirY = m[1] * scale;
    m[4] = src[9];
    m[5] = src[11];
    normDirX = m[0] * scale;
    m[0] = normDirX;
    m[1] = normDirY;
    m[2] = normDirY;
    m[3] = (float)(-normDirX);
    d[0] = pt[0] - m[4];
    d[1] = pt[1] - m[5];
    out[0] = (d[1] * m[3]) + (d[0] * m[2]);
    temp = d[0] * m[0] + d[1] * m[1];
    out[1] = temp;
}
#pragma pop
/* Projects the 2D point (used as both input and output) into the local frame of the object's vehicle at +0x294 (+0x70). */
/* Projects the 2D point (used as both input and output) into the local frame of the object's vehicle at +0x294 (+0x70). */ void transformPointToVehicleLocal(void *object, void *point) {
    fn_8019330C(point, point, (object = *(void **)((char *)object + 0x294), (void *)((char *)object + 0x70)));
}
#pragma scheduling reset
/* Return nonzero when the two trucks' direction vectors are not nearly parallel (|dot| < 0.5) and the position delta from A to B projects past both direction axes, i.e. they overlap along their facings. */ int truckDirectionOverlap(void *truckA, void *truckB) {
    /* Returns nonzero if the objects' directions are not nearly parallel and their positions overlap along those directions. */
    extern float PSVECDotProduct(const void *, const void *);
    extern float lbl_8056215C;
    struct TruckPose *objA = truckA, *objB = truckB;
    int overlaps = 0;
    float delta[3];
    float dirDot;
    dirDot = __fabs(PSVECDotProduct(objA->dir, objB->dir));
    if (dirDot < lbl_8056215C) {
        delta[0] = objB->pos[0] - objA->pos[0];
        delta[1] = objB->pos[1] - objA->pos[1];
        delta[2] = objB->pos[2] - objA->pos[2];
        dirDot = PSVECDotProduct(delta, objA->dir);
        overlaps = dirDot > -PSVECDotProduct(delta, objB->dir);
    }
    return overlaps;
}
#pragma processor gekko
/* Reset a sound object's timing: zero its accumulators and stamp its start time. */
/* AIDriver sound-timing reset (virtual slot 0x44): zero the accumulators at +0x224/+0x228 and stamp the start time at +0x22C. */ void resetDriverSoundTiming(void *sound) {
    float zero = gLevelMin;
    *(float *)((unsigned char *)sound + 0x224) = zero;
    *(float *)((unsigned char *)sound + 0x228) = zero;
    *(float *)((unsigned char *)sound + 0x22C) = sCurrentGameTime;
}

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma dont_inline on
/* Collision callback: add to the owner's rival/contact and impact counters from
   the other truck's kind, the contact normal and the hit code. */
/* Collision callback: bump the owner's rival-contact and impact counters based on the other truck's kind, the contact normal and the hit code. */ void handleTruckCollision(void *ownerObj, const void *contactNormal, void *unused, int hitCode, void *otherObj) {
    extern float PSVECDotProduct(const void *, const void *);
    extern float PSVECMag(const void *);
    extern float gLevelMax, gLevelMin, lbl_80562148, lbl_8056215C;
    extern float sTuning444, lbl_80562164, lbl_8056216C;
    extern float lbl_80562170, lbl_80562174;
    struct Vec { float x, y, z; };
    char *other = (char *)otherObj, *owner = (char *)ownerObj;
    int code = hitCode;
    float value, scale, delta[3];
    struct Vec normal;
    if (other != 0) {
        if (*(unsigned int *)(other + 0x10) == 0x50434152) {
            char *vehicle = *(char **)(owner + 0x294);
            delta[0] = *(float *)(other + 0x60) - *(float *)(vehicle + 0x60);
            delta[1] = *(float *)(other + 0x64) - *(float *)(vehicle + 0x64);
            delta[2] = *(float *)(other + 0x68) - *(float *)(vehicle + 0x68);
            if (PSVECDotProduct(delta, *(char **)(owner + 0x294) + 0x54) > gLevelMin) {
                value = PSVECDotProduct(other + 0x118, other + 0x54);
                if (value > sTuning444 && (float)__fabs(PSVECDotProduct(other + 0x118, other + 0x3C) / value) > lbl_80562164)
                    *(float *)(owner + 0x2A8) += lbl_80562168;
            }
        }
        if ((*(unsigned int *)(other + 0x10) == 0x41434152 || *(unsigned int *)(other + 0x10) == 0x50434152) &&
            truckDirectionOverlap(*(void **)(owner + 0x294), other))
            *(float *)(owner + 0x2A8) += lbl_80562168;
    }
    if (code < 0x3E8 && PSVECDotProduct(contactNormal, *(char **)(owner + 0x294) + 0x88) < gLevelMin) {
        normal = *(const struct Vec *)contactNormal;
        value = PSVECMag(&normal);
        scale = lbl_80562148 > value ? lbl_80562148 : value;
        scale = gLevelMax / scale;
        normal.x *= scale; normal.y *= scale; normal.z *= scale;
        if ((float)__fabs(PSVECDotProduct(&normal, *(char **)(owner + 0x294) + 0x88)) > lbl_8056215C) {
            value = *(float *)(owner + 0x270);
            if (value < lbl_8056216C && (code != 0x6D || value < lbl_80562170) &&
                (*(int *)(owner + 0x268) != 1 || code != 0x6D))
                *(float *)(owner + 0x2A0) += lbl_80562174;
        }
    }
    if (code == 0x3EA) *(float *)(owner + 0x2A0) += lbl_80562174;
    switch (code) {
    case 0x6D:
        *(u8 *)(owner + 0x2FE) = 0;
        break;
    }
}
#pragma pop
/* Tail-call wrapper for runDriverPendingAction. */
/* Tail-call wrapper for runDriverPendingAction: runs the driver's pending virtual update, then clears its pending-action flag. */ void runDriverPendingActionThunk(void *driver) {
    runDriverPendingAction(driver);
}

/* Callback entry: tail-calls initLateralDirectionScaleChecked with the "console"
 * name as the extra tag argument; the driver passes through untouched. */
void initLateralDirectionScaleConsole(void *driver) {
    ((void (*)(void *, const char *))initLateralDirectionScaleChecked)(driver, lbl_8055A4B8);
}

/* Launch the driver's vehicle: apply a fixed +Z impulse of 13350 at a point 10 units ahead of the vehicle position (callback shape, one driver argument). */ void applyVehicleLaunchImpulse(void *driver) {
    register float zero = 0.0f;
    float accel[3], targetPos[3], offset[3];
    void *vehicle;

    /* Apply a fixed acceleration impulse toward a point offset from the driver's vehicle position. */
    accel[0] = zero;
    accel[1] = zero;
    accel[2] = 13350.0f;
    offset[0] = 10.0f;
    offset[1] = zero;
    offset[2] = zero;
    vehicle = *(void **)((unsigned char *)driver + 0x294);
    targetPos[0] = *(float *)((unsigned char *)vehicle + 0x94) + offset[0];
    targetPos[1] = *(float *)((unsigned char *)vehicle + 0x98) + offset[1];
    targetPos[2] = *(float *)((unsigned char *)vehicle + 0x9C) + offset[1];
    applyPhysicsImpulse(*(void **)((unsigned char *)driver + 0x294), accel, targetPos, 1.0f);
}

#pragma cplusplus on
/* The four-slot virtual interface the two embedded path followers are reset
 * through; slot 1 takes an int argument (passed 0 at construction). */
class PathFollowerVirtuals {
public:
    virtual void d0();
    virtual void d1(int);
    virtual void d2();
    virtual void d3(int);
};
#pragma cplusplus reset
extern void constructPathFollower(void *);
extern float gLevelMin, lbl_80562180;
extern const char sAIDriverVTable[];
#pragma cplusplus on
extern "C" void *constructAIDriver(void *driver) {
    /* Construct an AI driver: install its vtable, set default state fields,
     * initialize its two embedded path followers, and reset their controllers. */
#pragma scheduling invalid_target
    int notSet = -1;
    int zero = 0;
    float initialSpeed = 0.0f;
    char *followerBase = (char *)driver + 0x168;
    *(int *)((char *)driver + 0x68) = zero;
    *(const char **)driver = sAIDriverVTable;
    *(int *)((char *)driver + 0x70) = 10000;
    *(float *)((char *)driver + 0x6C) = initialSpeed;
    *(int *)((char *)driver + 0x78) = zero;
    *(int *)((char *)driver + 0x90) = notSet;
    *((char *)driver + 0x8C) = zero;
    *(int *)((char *)driver + 0xA0) = zero;
    *(int *)((char *)driver + 0xB8) = notSet;
    *((char *)driver + 0xB4) = zero;
    constructPathFollower(followerBase);
    constructPathFollower(followerBase + 0x34);
    *(float *)(followerBase + 0x68) = lbl_80562180;
    ((PathFollowerVirtuals *)(followerBase + 0x34))->d1(0);
    ((PathFollowerVirtuals *)followerBase)->d1(0);
    *(int *)((char *)driver + 0x294) = zero;
    *(int *)((char *)driver + 0x290) = -1000;
    return driver;
#pragma scheduling on
}
#pragma cplusplus reset
extern void initLateralDirectionScaleChecked(void *);
extern float gLevelMax, gLevelMin, lbl_80562178, lbl_8056217C;
extern void applyPhysicsImpulse(void *, float *, float *, float);
extern void fn_80193D30(void *);
extern void updateVehicleAIDriving(void *, int);
extern int Abend_Log(const char *, ...);
extern char lbl_80333198[];
/* Connects/activates this AI driver for its vehicle: if already connected, logs an
 * error with the car index; otherwise marks it connected, copies the vehicle's
 * initial value at +0x5B0 into +0x24C, forces the vehicle enable state, and resets
 * driver state. */
/* AIDriver::Connect: log an error if the driver is already connected (+0x2A4), else mark it connected, copy the vehicle's initial value at +0x5B0 into +0x24C, force the vehicle enable state and reset driver state. */ void connectAiDriver(void *driver) {
    void *vehicle;
    if (*(unsigned char *)((unsigned char *)driver + 0x2A4)) {
        Abend_Log(lbl_80333198, *(int *)((unsigned char *)driver + 0x290));
    } else {
        vehicle = *(void **)((unsigned char *)driver + 0x294);
        *(unsigned char *)((unsigned char *)driver + 0x2A4) = 1;
        *(float *)((unsigned char *)driver + 0x24C) = *(float *)((unsigned char *)vehicle + 0x5B0);
        updateVehicleAIDriving(driver, 1);
        fn_80193D30(driver);
    }
}

/* Disconnect this AI driver: clear its connected flag at +0x2A4 and restore the
 * vehicle's value at +0x24 from its saved value at +0x28 (inverse of connectAiDriver). */
/* Disconnect the AI driver: clear its +0x2A4 flag and restore the vehicle's +0x24 value from the +0x28 saved copy (inverse of connectAiDriver). */ void disconnectAiDriver(void *aiDriver) {
    void *vehicle = *(void **)((unsigned char *)aiDriver + 0x294);
    *(unsigned char *)((unsigned char *)aiDriver + 0x2A4) = 0;
    *(int *)((unsigned char *)vehicle + 0x24) = *(int *)((unsigned char *)vehicle + 0x28);
}

void *destroyAIDriver(AIDriver *driver, int deleteFlag) {
    /* Destructor-style AIDriver teardown: unregister it from the per-car slot table
       (unless its carIndex is still the -1000 sentinel), decrement the
       initialized-driver count, release the two path-follower subobjects at
       +0x168/+0x19C, and free the driver itself when deleteFlag > 0. */
    if (driver != 0) {
        int slotIndex = driver->carIndex;
        if (slotIndex != -1000) {
            gAIDriverTable[slotIndex] = 0;
        }
        gInitDriverCount -= 1;
        if ((int)driver + 0x168 != 0) {
            destroySubobject((char *)driver + 0x19C, -1);
            destroySubobject((char *)driver + 0x168, -1);
        }
        if (deleteFlag > 0) {
            fn_80128668(driver);
        }
    }
    return driver;
}

#pragma cplusplus on
class DummyClass_80193AEC {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void *vfunc4();
    virtual void *vfunc5();
    virtual void *vfunc6();
};
#pragma cplusplus reset

#pragma cplusplus on
#pragma scheduling invalid_target
/* Initialize the driver object (link it to its vehicle, register it in the slot table, and seed shared tuning state on first init). */ /* Initialize the driver object (link it to its vehicle, register it in the slot table, and seed shared tuning state on first init). */ /* Initialize the driver object (link it to its vehicle, register it in the slot table, and seed shared tuning state on first init). */ extern "C" void initDriver(void *driver, void *vehicle) {
    /* Initialize a player/vehicle-related runtime object, register it, and one-time init shared tuning/state. */
    char *table = lbl_80333158;
    int zero = 0;
    int vehicleId;
    DummyClass_80193AEC *obj;

    *(void **)((char *)driver + 0x294) = vehicle;
    *(int *)((char *)driver + 0x214) = 2;
    *(unsigned char *)((char *)driver + 0x2A4) = zero;
    vehicleId = *(int *)((char *)vehicle + 0x1EC);
    *(int *)((char *)driver + 0x290) = vehicleId;
    formatDriverLabel(vehicleId, (char *)driver + 0x2AC);

    *(void **)((char *)driver + 0x298) = (char *)*(void **)((char *)driver + 0x294) + 0x23AC;
    gAIDriverTable[*(int *)((char *)driver + 0x290)] = driver;
    obj = *(DummyClass_80193AEC **)((char *)*(void **)((char *)driver + 0x294) + 0x270);
    *(DummyClass_80193AEC **)((char *)driver + 0x28C) = obj;
    *(void **)((char *)driver + 0x164) = obj->vfunc4();

    if (gInitDriverCount++ == 0) {
        lbl_8055A488 = *(float *)getLeagueData(-1);
        lbl_8055A48C = *(float *)((char *)getLeagueData(-1) + 4);
        lbl_8055E580 = 1;
        driverActionMode = ((int *)getRaceStateBlock())[1] != 0x180304;
        lbl_8055E554 = *(float *)((char *)*(void **)((char *)*(void **)((char *)driver + 0x164) + 0x2C) + 8);
        lbl_8055E56C = getAiConfigFloat(table + 0x70, gLevelMax);
        lbl_8055E568 = getAiConfigFloat(table + 0x80, gLevelMax);
        lbl_8055E564 = getAiConfigFloat(table + 0x94, gLevelMax);
        gAiRemainingWeightMin = getAiConfigFloat(table + 0xA4, lbl_8056215C);
        getAiConfigFloat(table + 0xB4, gLevelMax);
        lbl_8055E544 = gLevelMax;
        sShakeOffsetMin = getAiConfigFloat(table + 0xC4, lbl_80562184);
        sShakeOffsetMax = getAiConfigFloat(table + 0xD4, lbl_80562188);
        lbl_8055E55C = getAiConfigFloat(table + 0xE4, lbl_8056218C);
        lbl_8055E560 = getAiConfigFloat(table + 0xF0, lbl_80562190);
        lbl_8055E570 = getAiConfigFloat(table + 0xFC, lbl_80562194);
        sBoostWaitMin = getAiConfigFloat(table + 0x10C, lbl_80562198);
        sBoostWaitMax = getAiConfigFloat(table + 0x11C, lbl_8056219C);
        lbl_8055E578 = zero;
    }
    fn_80193D30(driver);
}
#pragma scheduling reset
#pragma cplusplus reset
/* Raise the driver's pending-action flag at +0x2A5; runDriverPendingAction later consumes and clears it. */ void setDriverPendingAction(void *driver) {
    /* Raise the driver's pending-action flag at +0x2A5 (cleared by runDriverPendingAction). */
    *(signed char *)((char *)driver + 0x2A5) = 1;
}

#pragma cplusplus on
/* Carries out the driver's pending action: runs the object's virtual update (vtable slot 0x30), then clears the pending-action flag at +0x2A5 that setDriverPendingAction raises. */ extern "C" void runDriverPendingAction(void *self) {
    /* Runs the object's virtual d10() update (vtable slot +0x30), then clears
       its boolean flag at +0x2A5. */
    ((DummyVt_80193CE0 *)self)->d10();
    *(u8 *)((char *)self + 0x2A5) = 0;
}
#pragma cplusplus reset

/* Returns a random float in the configured [min, max) range using RNG slot 3. */
/* Return a random AI boost-cooldown duration in [sBoostWaitMin, sBoostWaitMax) (config defaults 60..240) from RNG slot 3. */ float getAiBoostCooldownTime(void) {
#define s_randMin sBoostWaitMin
#define s_randMax sBoostWaitMax
    return randFloatInRange(3, s_randMin, s_randMax);
#undef s_randMin
#undef s_randMax
}

extern void *memset(void *, int, unsigned int);
extern int getActivePhysicsMode(void);
extern void setAiSkillSpeedEntry();
extern int getAiSkillSpeedEntry(int);
extern int isSystemReady(void);
extern int isArenaSlotAvailable(int);
extern float getGreenFlagTimeRemaining(void);
extern void Deity_setupPcarSlot(int);
extern void Deity_startPathFollow(int);
extern void fn_80195D80(void *, float);
extern float sCurrentGameTime, gLevelMax, gLevelMin, lbl_8056215C, sTuning444, lbl_80562180;
extern float lbl_805621A0, sClampMinusOne, lbl_805621A8, lbl_805621AC;
extern int gFrameCount;
extern unsigned char lbl_8055E574;
extern float sAccumulatedDriverSpeed;
extern char lbl_80333284[], lbl_80333294[];
#pragma push
#pragma processor 750
#pragma cplusplus on
#pragma dont_inline on
extern "C" int getActivePhysicsCommandFlags(void);
extern "C" void fn_80193D30(void *arg0)
{
int __repair_literal;

  int eq;
  char *p;
  
  int temp;
  float limit;
  p = (char *) arg0;
  sAccumulatedDriverSpeed = 0.0f;
  limit = sCurrentGameTime;
  {
    
    eq = (getActivePhysicsMode() == 2);
    lbl_8055E574 = eq;
  }
  memset(p + 8, 0, 0x10);
  memset(p + 0x20, 0, 0x54);
  memset(p + 0x74, 0, 0x78);
  memset(p + 0xEC, 0, 0x30);
  memset(p + 0x11C, 0, 0x48);
  memset(p + 0x1D4, 0, 0x34);
  memset(p + 0x21C, 0, 4);
  memset(p + 0x220, 0, 0x1C);
  memset(p + 0x23C, 0, 0xC);
  memset(p + 0x2D4, 0, 0x28);
  *((int *) (p + 0x260)) = 0;
  *((int *) (p + 0x2C4)) = -1;
  *((float *) (p + 0x2B8)) = 0.0f;
  *((float *) (p + 0x2C0)) = 0.0f;
  *((float *) (p + 0x264)) = 0.0f;
  *((int *) (p + 0x2D0)) = 0;
  *((unsigned char *) (p + 0x2A7)) = 0;
  memset(p + 0x218, 0, 4);
  *((int *) (p + 0x210)) = 0;
  *((int *) (p + 0x2B4)) = gFrameCount;
  *((float *) (p + 0x1D4)) = -1000.0f;
  *((float *) (p + 0x1F0)) = -1000.0f;
  *((float *) (p + 0x1E8)) = -1000.0f;
  *((float *) (p + 0x1E0)) = -1000.0f;
  *((float *) (p + 0x1E4)) = -1000.0f;
  *((float *) (p + 0x1EC)) = -1.0f;
  *((float *) (p + 0x1F4)) = -1000.0f;
  *((float *) (p + 0x1F8)) = -1000.0f;
  *((float *) (p + 0x1FC)) = -1000.0f;
  *((float *) (p + 0x204)) = -1000.0f;
  *((float *) (p + 0x200)) = getAiBoostCooldownTime();
  *((float *) (p + 0x20C)) = 0.0f;
  if (getActivePhysicsCommandFlags() & 0x800)
  {
    void *vehicle;
    vehicle = *((void **) (p + 0x294));
    if ((*((int *) (((char *) vehicle) + 0x1F0))) != 0x50)
    {
      *((unsigned char *) (p + 0x2A5)) = 1;
      eq = 0;
      *((unsigned char *) (p + 0x208)) = eq;
      memset(p + 0x26C, 0, 0x20);
    }
  }
  {
    void *sub;
    sub = *((void **) (p + 0x28C));
    *((int *) (p + 0x288)) = ((DummyVt_80193D30_A *) sub)->d2();
  }
  *((float *) (p + 0x25C)) = 0.0f;
  *((float *) (p + 0x144)) = 0.0f;
  *((float *) (p + 0x148)) = 0.0f;
  *((float *) (p + 0x14C)) = 1.0f;
  *((float *) (p + 0x150)) = 0.0f;
  *((int *) (p + 0x140)) = eq;
  *((float *) (p + 0x1C)) = 4.44444465637207f;
  *((float *) (p + 0x2BC)) = 6.0f;
  {
    void *vehicle;
    void *callback;
    vehicle = *((void **) (p + 0x294));
    callback = *((void **) (((char *) vehicle) + 0x2C0));
    if (callback != 0)
    {
      ((DummyVt_80193D30_B *) callback)->d8(lbl_80333284);
      ((void (*)(int)) setAiSkillSpeedEntry)(*((int *) (p + 0x290)));
    }
  }
  *((int *) (p + 0x29C)) = getAiSkillSpeedEntry(*((int *) (p + 0x290)));
  if (isSystemReady() != 0)
  {
    ((void (*)(int, float)) setAiSkillSpeedEntry)(*((int *) (p + 0x290)), 1.0f);
  }
  *((float *) (p + 0x254)) = 0.0f;
  *((float *) (p + 0x258)) = 0.5f;
  *((float *) (p + 0x2A8)) = 0.0f;
  *((float *) (p + 0x2A0)) = 0.0f;
  memset(p + 0x2FC, 0, 0xC);
  *((unsigned char *) (p + 0x74)) = 0;
  *((unsigned char *) (p + 0x250)) = 0;
  *((float *) (p + 0xE8)) = 0.0f;
  *((float *) (p + 0xE0)) = 0.0f;
  *((float *) (p + 0xF0)) = 0.0f;
  *((float *) (p + 0xF4)) = 0.0f;
  *((int *) (p + 0x118)) = -1;
  *((int *) (p + 0x114)) = -1;
  *((float *) (p + 0x248)) = 0.0f;
  *((float *) (p + 0x234)) = -1000.0f;
  *((float *) (p + 0x22C)) = -1000.0f;
  *((float *) (p + 0x224)) = 0.0f;
  *((float *) (p + 0x228)) = 0.0f;
  *((float *) (p + 0x220)) = 0.0f;
  *((float *) (p + 0x244)) = 0.0f;
  *((float *) (p + 0x240)) = 0.0f;
  *((float *) (p + 0x23C)) = 0.0f;
  *((int *) (p + 0x13C)) = -1;
  *((unsigned char *) (p + 0x11C)) = 0;
  *((float *) (p + 0x120)) = 0.0f;
  *((int *) (p + 0x98)) = 0;
  *((float *) (p + 0x94)) = -1000.0f;
  *((int *) (p + 0xC0)) = 0;
  *((float *) (p + 0xBC)) = 1000.0f;
  *((unsigned char *) (p + 0x9C)) = 0;
  *((unsigned char *) (p + 0x74)) = 0;
  *((float *) (p + 0xC4)) = 0.0f;
  *((float *) (p + 0xD0)) = 0.0f;
  *((float *) (p + 0xC8)) = 0.0f;
  *((float *) (p + 0xD4)) = 0.0f;
  *((unsigned char *) (p + 0xFC)) = 0;
  *((int *) (p + 0x100)) = 0;
  *((int *) (((char *) (*((void **) (p + 0x164)))) + 0xC)) = 0;
  if ((*((int *) (((char *) (*((void **) (p + 0x294)))) + 0x1F0))) == 0x50)
  {
    Deity_setupPcarSlot(*((int *) (p + 0x290)));
    temp = 0;
    if (isArenaSlotAvailable(*((int *) (p + 0x290))) == 0)
    {
      float threshold;
      threshold = sCurrentGameTime;
      if (getGreenFlagTimeRemaining() < threshold)
      {
        temp = 1;
      }
    }
    if (temp != 0)
    {
      Abend_Log(lbl_80333294);
      Deity_startPathFollow(*((int *) (p + 0x290)));
    }
  }
  *((float *) (p + 0x1D0)) = -999.0f;
  ((DummyVt_80193D30_C *) (p + 0x19C))->d1(0);
  ((DummyVt_80193D30_C *) (p + 0x168))->d1(0);
  fn_80195D80(arg0, limit);
  *((int *) (p + 0x268)) = 6;
  *((unsigned char *) (p + 0x2A6)) = 0;
  *((float *) (p + 0x21C)) = 1.0f;
  {
    float *src;
    src = (float *) (*((void **) (p + 0x2C8)));
    *((float *) (p + 0x2E0)) = src[0x44 / 4];
    *((float *) (p + 0x2E4)) = src[0x48 / 4];
    *((float *) (p + 0x2E8)) = src[0x4C / 4];
    *((float *) (p + 0x2EC)) = src[0x50 / 4];
    *((float *) (p + 0x2F0)) = src[0x54 / 4];
    *((float *) (p + 0x2F4)) = src[0x58 / 4];
    *((float *) (p + 0x2F8)) = src[0x5C / 4];
    *((void **) (p + 0x2D4)) = p + 0x2E0;
    *((void **) (p + 0x2D8)) = p + 0x2E0;
    *((float *) (p + 0x2DC)) = limit;
__repair_literal = 4;

    *((int *) (p + 4)) = (*((int *) (p + 0x290))) * __repair_literal;
  }
}
#pragma pop
/* Empty stub (no operation). */
/* No-op hook called with the "offroad" tag when a truck drifts far off-target; does nothing in this build. */ void noopOffroadHook(void) {

}

typedef unsigned int u32;
extern float gLevelMax, gLevelMin;
  extern void setTruckSteeringField25E0(int, float);
  extern void setTruckBrakeValue(int, float);
  extern void setTruckSteerValue(void *, float);
#pragma scheduling invalid_target
/* Clamp the input to [0,1], store it in the controller's +0x240 slot, and pass
 * the same value to the linked vehicle's setter (setTruckSteeringField25E0). */
void setThrottleLevel(void *driver, float input) {
    /* Clamp the throttle to [0,1], store it in the driver's +0x240 slot, and
     * forward the same value to the linked vehicle's throttle parameter. */
    float clamped = gLevelMax < input ? gLevelMax : input;
    clamped = clamped > gLevelMin ? clamped : gLevelMin;
    *(float *)((char *)driver + 0x240) = clamped;
    setTruckSteeringField25E0(*(int *)((char *)driver + 0x294), (float)(double)clamped);
}

static inline int signBit(float x) { /* MSL __signbitf() */
    return (int)(*(int *)&x & 0x80000000);
}

#pragma push
#pragma scheduling 603
void smoothSteeringToward(void *driver, float target) {
    /* Smooth the controller's steering value (+0x23C) toward target in steps of
     * at most 0.2; while the rate at +0x248 is below 2.0 and the truck's +0x25F0
     * float has the opposite sign to the value, that rate grows by 0.1.  The
     * value is then damped by (1 - clamp(rate, 0, 1)), clamped to [-1, 1] and
     * handed to the truck's +0x25DC setter (setTruckSteerValue). */
    float *steerValue = (float *)((char *)driver + 0x23C);
    float *steerRate = (float *)((char *)driver + 0x248);
    float velocity;
    float pos;
    float change = 0.2f;
    float delta = target - steerValue[0];
    float product;
    float one;

    change = change < delta ? change : delta;
    change = change > -0.2f ? change : -0.2f;
    pos = steerValue[0];
    velocity = steerRate[0];
    pos += change;
    steerValue[0] = pos;
    if (velocity < 2.0f) {
        void *vehicle = *(void **)((char *)driver + 0x294);
        if (signBit(*(float *)((char *)vehicle + 0x25F0)) != signBit(pos)) {
            steerRate[0] += 0.1f;
        }
    }
    velocity = steerRate[0];
    {
        float minimum = 1.0f;
        minimum = minimum < velocity ? minimum : velocity;
        minimum = minimum > 0.0f ? minimum : 0.0f;
        one = 1.0f;
        product = steerValue[0] * (one - minimum);
    }
    steerValue[0] = product;
    product = one < product ? one : product;
    product = product > -1.0f ? product : -1.0f;
    steerValue[0] = product;
    setTruckSteerValue(*(void **)((char *)driver + 0x294), (float)(double)product);
}
#pragma pop
#pragma scheduling on
void setDriverBrake(void *driver, float brakeRequest) {
    /* Clamp the requested brake to [0,1] (1.0 = gLevelMax, 0.0 = gLevelMin), remember
     * it on the driver at +0x244 and forward it as the linked truck's (+0x294) physics brake
     * scalar at +0x25E4. */
    float brakeAmount = gLevelMax < brakeRequest ? gLevelMax : brakeRequest;
    brakeAmount = brakeAmount > gLevelMin ? brakeAmount : gLevelMin;
    *(float *)((char *)driver + 0x244) = brakeAmount;
    setTruckBrakeValue(*(int *)((char *)driver + 0x294), (float)(double)brakeAmount);
}

/* Set the linked vehicle's AI-driving flag (+0x267C) when driver flag bit 0x20 is set or forceOn is nonzero; clear it otherwise. */ void updateVehicleAIDriving(void *driver, int forceOn) {
    /* Set the linked vehicle's flag at +0x267C when the driver's drive word has bit 0x20 or the caller's condition holds; otherwise clear it. */
    if ((*(int *)((unsigned char *)driver + 0x2D0) & 0x20) || forceOn != 0) {
        *(int *)((unsigned char *)*(void **)((unsigned char *)driver + 0x294) + 0x267C) = 1;
    } else {
        *(int *)((unsigned char *)*(void **)((unsigned char *)driver + 0x294) + 0x267C) = 0;
    }
}

extern int getDeitySlotCount(void);
extern float lbl_80562198, lbl_805621B8, lbl_805621BC, lbl_805621C0, lbl_805621C4;
static inline float Cross2D_80194324(float ax, float ay, float bx, float by) {
    float n = -ay;
    return ax * bx + n * by;
}
#pragma cplusplus on
extern "C" int isTipsOverlayShown(void);
extern "C" void *getArenaMaster(void);
extern "C" void fn_80194324(void *arg0) {
    AIDriver *p = (AIDriver *)arg0;
    int flag;
    float thresh;
    float limit;
    if (isTipsOverlayShown()) {
        p->flags |= 0x10;
    }
    flag = 1;
    thresh = lbl_80562198;
    limit = lbl_805621B8;
    if (!(p->flags & 0x10)) {
        flag = p->vehicle->metric25D4 > lbl_805621BC;
        if (flag) {
            float v;
            float t = p->currentTime - p->crossStartTime;
            int lt = t < lbl_805621C0;
            if (lt) {
                float k = t / lbl_805621C0;
                float a = Cross2D_80194324(p->currCrossAX, p->currCrossAY, p->currCrossBX, p->currCrossBY);
                float b = Cross2D_80194324(p->prevCrossAX, p->prevCrossAY, p->prevCrossBX, p->prevCrossBY);
                v = b + k * (a - b);
            } else {
                v = Cross2D_80194324(p->currCrossAX, p->currCrossAY, p->currCrossBX, p->currCrossBY);
            }
            flag = (float)__fabs(v) < thresh;
        }
        if (!flag) {
            if (p->stuckTimer >= limit) {
                ((Vt_80194324 *)getArenaMaster())->v41((void *)p->carIndex);
                p->stuckTimer = gLevelMin;
            }
        }
    }
    if (!flag) {
        p->stuckTimer = p->stuckTimer + lbl_805621C4;
    } else {
        float x = p->stuckTimer - lbl_805621C4;
        p->stuckTimer = (x > gLevelMin) ? x : gLevelMin;
    }
}
#pragma cplusplus reset
extern void resetCarToDefaultAppearance(void *);
extern void setDriverPendingAction(void *);
extern unsigned int driverActionMode;
extern float sClampMinusOne;
extern char sDisabled[];
#pragma dont_inline on
#pragma cplusplus on
/* Updates active state (+0x2A6) from the sub-object at +0x288: when active, latches
   the start timestamp (+0x1EC) from current time (+0x26C), runs the mode-dependent
   action (driverActionMode: reset vehicle at +0x294, trigger disabled state, or set
   flag +0x2A5), and notifies the controller at +0x28C; when inactive, resets +0x1EC to -1.0f. */
extern "C" void updateDriverActiveState(void *driver) {
    class Controller {
      public:
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void notifyState(int);
    };
    void *subObject;
    subObject = *(void **)((char *)driver + 0x288);
    *(u8 *)((char *)driver + 0x2A6) = *(u8 *)((char *)subObject + 0x28);
    if (*(u8 *)((char *)driver + 0x2A6)) {
        if (*(float *)((char *)driver + 0x1EC) < gLevelMin)
            *(float *)((char *)driver + 0x1EC) = *(float *)((char *)driver + 0x26C);
        switch (driverActionMode) {
        case 2:
            resetCarToDefaultAppearance(*(void **)((char *)driver + 0x294));
            break;
        case 1:
            if ((*(int *)((char *)driver + 0x2D0) & 0x200) == 0)
                ((void (*)(void *, const char *))initLateralDirectionScaleChecked)(driver, sDisabled);
            break;
        case 0:
            setDriverPendingAction(driver);
            break;
        }
        subObject = *(void **)((char *)driver + 0x28C);
        ((Controller *)subObject)->notifyState(-1);
    } else {
        *(float *)((char *)driver + 0x1EC) = sClampMinusOne;
    }
}
#pragma cplusplus reset
#pragma dont_inline off
/* Initializes the lateral direction scale once, using the driver type and a base offset. */
/* Initialize the driver's lateral direction scale once, based on driver type and a base offset. */ void initLateralDirectionScale(void *driver) {
    int direction;
    if (*(int *)((char *)driver + 0x260) == 0) {
        direction = 1;
        *(int *)((char *)driver + 0x260) = 1;
        if (*(int *)((char *)driver + 0x18) == 1) {
            direction = -1;
        }
        *(float *)((char *)driver + 0x264) = (float)direction * (*(float *)((char *)driver + 0x284) + lbl_8055A488 * lbl_8056215C);
    }
}

extern float lbl_8055A488;
extern float lbl_8056215C;
#pragma dont_inline on
/* Initialize the driver's lateral direction scale via initLateralDirectionScale, except in a
 * specific race state: when the vehicle at +0x294 has kind 0x50, skip unless the
 * object at +0x288 holds 3 at +0x24. */
void initLateralDirectionScaleChecked(void *driver) {
    void *vehicle = *(void **)((unsigned char *)driver + 0x294);
    if (*(int *)((unsigned char *)vehicle + 0x1F0) == 0x50) {
        void *slot = *(void **)((unsigned char *)driver + 0x288);
        if (*(int *)((unsigned char *)slot + 0x24) != 3) {
            return;
        }
        initLateralDirectionScale(driver);
        return;
    }
    initLateralDirectionScale(driver);
}

extern float *getAiParamsAtPosition(void *aiExceptionConfig, float lon); /* AI params covering lon, or the defaults */
/* Selects the AI driving params covering the driver's current track position; when the active set changes it saves the old set and blend start time, then eases five tuning values from the old set toward the new one over on_t. */ void updateAiTuningBlend(void *driver) {
    /* Selects the AI driving params covering the driver's current track position; when the
       active set changes it saves the old set and blend start time, then eases five tuning
       values from the old set toward the new one over on_t. */
    char *base = (char *)driver;
    void *newParams = getAiParamsAtPosition((void **)(*(char **)(base + 0x2C8) + 0x40), *(float *)(base + 0x280));
    float ratio, target, previous, blend, blended;
    if (newParams != *(void **)(base + 0x2D8)) {
        *(void **)(base + 0x2D4) = *(void **)(base + 0x2D8);
        *(void **)(base + 0x2D8) = newParams;
        *(float *)(base + 0x2DC) = *(float *)(base + 0x26C);
    }
    ratio = (*(float *)(base + 0x26C) - *(float *)(base + 0x2DC)) / **(float **)(base + 0x2D8);
    target = ((float *)*(void **)(base + 0x2D8))[2];
    previous = ((float *)*(void **)(base + 0x2D4))[2];
    blend = 1.0f;
    blend = (blend < ratio) ? blend : ratio;
    blend = (blend > 0.0f) ? blend : 0.0f;
    blended = previous + blend * (target - previous);
    blend = 1.0f;
    *(float *)(base + 0x2E8) = blended;
    ratio = (*(float *)(base + 0x26C) - *(float *)(base + 0x2DC)) / **(float **)(base + 0x2D8);
    target = ((float *)*(void **)(base + 0x2D8))[1];
    previous = ((float *)*(void **)(base + 0x2D4))[1];
    blend = (blend < ratio) ? blend : ratio;
    blend = (blend > 0.0f) ? blend : 0.0f;
    blended = previous + blend * (target - previous);
    blend = 1.0f;
    *(float *)(base + 0x2E4) = blended;
    ratio = (*(float *)(base + 0x26C) - *(float *)(base + 0x2DC)) / **(float **)(base + 0x2D8);
    target = ((float *)*(void **)(base + 0x2D8))[3];
    previous = ((float *)*(void **)(base + 0x2D4))[3];
    blend = (blend < ratio) ? blend : ratio;
    blend = (blend > 0.0f) ? blend : 0.0f;
    blended = previous + blend * (target - previous);
    blend = 1.0f;
    *(float *)(base + 0x2EC) = blended;
    ratio = (*(float *)(base + 0x26C) - *(float *)(base + 0x2DC)) / **(float **)(base + 0x2D8);
    target = ((float *)*(void **)(base + 0x2D8))[4];
    previous = ((float *)*(void **)(base + 0x2D4))[4];
    blend = (blend < ratio) ? blend : ratio;
    blend = (blend > 0.0f) ? blend : 0.0f;
    blended = previous + blend * (target - previous);
    blend = 1.0f;
    *(float *)(base + 0x2F0) = blended;
    ratio = (*(float *)(base + 0x26C) - *(float *)(base + 0x2DC)) / **(float **)(base + 0x2D8);
    target = ((float *)*(void **)(base + 0x2D8))[5];
    previous = ((float *)*(void **)(base + 0x2D4))[5];
    blend = (blend < ratio) ? blend : ratio;
    blend = (blend > 0.0f) ? blend : 0.0f;
    *(float *)(base + 0x2F4) = previous + blend * (target - previous);
}

/* Initializes per-run state from the linked context and resets runtime timers/flags. */
/* (Re)start an AI driver: reset its state machine, clear the active flag (+0x250), copy the follow rate from the truck context (+0x25D4) to +0x270, mark the AI tuning blend as starting now (+0x26C), place the driver on its path, restart the AI parameter blend, then clear +0x14 and zero the speed at +0x8. */ void resetAndPlaceAIDriver(void *driver) {
    extern void fn_801958D8();
    extern void fn_80195F6C(void *, void *);
    extern void updateAiTuningBlend(void *);
    extern float sCurrentGameTime;
    extern float gLevelMin;
    void *truckContext;
    float zeroSpeed;

    fn_801958D8();
    truckContext = *(void **)((char *)driver + 0x294);
    *(unsigned char *)((char *)driver + 0x250) = 0;
    *(float *)((char *)driver + 0x270) = *(float *)((char *)truckContext + 0x25D4);
    *(float *)((char *)driver + 0x26C) = sCurrentGameTime;
    fn_80195F6C(driver, truckContext);
    updateAiTuningBlend(driver);
    zeroSpeed = gLevelMin;
    *(unsigned char *)((char *)driver + 0x14) = 0;
    *(float *)((char *)driver + 8) = zeroSpeed;
}

extern float sampleAutomationEntry(int, float *);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma dont_inline on
float fn_801948B0(void *arg0, int arg1, float arg2)
{
  float *f = (float *) arg0;
  float high = f[0x224 / 4];
  register float one = 1.0f;
  register float out = 0.0f;
  float lim[2];
  float current;
  float t;
  float value;
  float adjust;
  float scale;
  float alt;
  float weight;
  float __repair_weight_1;
  float sample;
  float a;
  float b;
  float factor;
  float v2e4;
  float c1C0;
  float v2cc;
  float mul;
  float c184A488;
  float c1C0A488;
  float scalePart;
  float c184;
  int flag;
  int mode;
  current = f[0x228 / 4];
  t = (f[0x26C / 4] - f[0x22C / 4]) / f[0x230 / 4];
  factor = (one < t) ? (one) : (t);
  factor = (factor > gLevelMin) ? (factor) : (gLevelMin);
  f[0x220 / 4] = current + (factor * (high - current));
  weight = sampleAutomationEntry(*((int *) (((char *) arg0) + 0x290)), &sample);
  c184 = 5.0f;
  v2e4 = f[0x2E4 / 4];
  c1C0 = 1.5f;
  v2cc = f[0x2CC / 4];
  f[0x220 / 4] = f[0x220 / 4] + (weight * (sample - f[0x220 / 4]));
  c184A488 = c184 * lbl_8055A488;
  c1C0A488 = c1C0 * lbl_8055A488;
  scalePart = c184A488 * v2e4;
  alt = c1C0A488 * lbl_8055E568;
  scale = lbl_8055E544 * scalePart;
  __repair_weight_1 = ((float (*)(float, float, float, float, float, float, float)) clampRemainingFraction)(arg2, v2cc, c1C0A488, lbl_8055E544, scalePart, c184A488, lbl_8055A488);
  flag = 1;
  mode = *((int *) (((char *) arg0) + 0x268));
  if ((mode != 0) && (mode != 3))
  {
    flag = 0;
  }
  if (flag != 0)
  {
    __repair_weight_1 *= scale;
  }
  else
  {
    __repair_weight_1 *= alt;
  }
  adjust = gLevelMin;
  if (arg1 && (*(((unsigned char *) arg0) + 0x14)))
  {
    value = f[2];
    t = ((__repair_weight_1 * lbl_8056215C) + ((float) __fabs(value))) - f[0x274 / 4];
    t = (t > adjust) ? (t) : (adjust);
    mul = -((value > gLevelMin) ? (gLevelMax) : (sClampMinusOne));
    t = mul * t;
    adjust = t;
  }
  *((int *) (&lim[0])) = 0;
  *((int *) (&lim[1])) = 0;
  out += adjust + (f[0x220 / 4] * __repair_weight_1);
  high = f[0x144 / 4];
  out += high * f[0x2E8 / 4];
  if (arg1)
  {
    if (((float) __fabs(f[0x278 / 4])) < (lbl_80562174 + f[0x284 / 4]))
    {
      a = f[0x274 / 4];
      b = f[2];
      lim[1] = a - b;
      lim[0] = (-a) - b;
      out = (lim[1] < out) ? (lim[1]) : (out);
      out = (out > lim[0]) ? (out) : (lim[0]);
    }
    else
    {
      out = gLevelMin;
    }
  }
  f[0x238 / 4] = out;
  return (double) out;
}
#pragma pop

#pragma scheduling invalid_target
/* Linearly interpolate between 3D points a and b by t, writing result to out. 
   X/Y are copied through a volatile double pair to preserve the original store/load pattern. */
/* Lerp between driver target points a and b by t into out (x/y via a double round-trip, then z). */ void lerpAIDriverPoint(void *unused, float *out, float *a, float *b, float t) {
    volatile double xyPair;
    float xyTemp[2];
    float deltaY = b[1] - a[1];
    float deltaX = b[0] - a[0];
    float interpY = a[1] + t * deltaY;
    float interpX = a[0] + t * deltaX;
    xyTemp[1] = interpY;
    xyTemp[0] = interpX;
    xyPair = *(double *)xyTemp;
    out[0] = ((float *)&xyPair)[0];
    out[1] = ((float *)&xyPair)[1];
    out[2] = a[2] + t * (b[2] - a[2]);
}
#pragma scheduling on
extern double fmodThunk(float, float);
extern float gLevelMax, gLevelMin, lbl_8056215C, sClampMinusOne, lbl_805621D0, lbl_805621D4;
#pragma scheduling on
#pragma processor 750
/* Smooth ping-pong interpolation from start to end: fmod wraps phase into one period,
 * then folding it back at period * 0.5 (lbl_8056215C) makes the value oscillate
 * start -> end -> start. The 0..1 ratio is eased with the cubic -2r^3 + 3r^2
 * (lbl_805621D0 = -2, lbl_805621D4 = 3; the polynomial arm reuses `phase` as its
 * second term to keep one float register pair) and clamped to sClampMinusOne (-1) /
 * gLevelMax (1) outside [0, 1], then blended as start + eased * (end - start). */
float smoothPingPongInterp(float start, float end, float period, float phase) {
    float ratio;
    float eased;
    phase = (float)fmodThunk(phase, period);
    if (phase > period * lbl_8056215C) {
        phase = period - phase;
    }
    ratio = phase / (period * lbl_8056215C);
    if (ratio < sClampMinusOne) {
        eased = sClampMinusOne;
    } else if (ratio > gLevelMax) {
        eased = gLevelMax;
    } else if (ratio > gLevelMin) {
        eased = lbl_805621D0 * ratio;
        phase = lbl_805621D4 * ratio;
        eased *= ratio;
        phase *= ratio;
        eased = ratio * eased;
        eased = eased + phase;
    } else {
        eased = lbl_805621D0 * ratio;
        phase = lbl_805621D4 * ratio;
        eased *= ratio;
        phase *= ratio;
        eased = ratio * eased;
        eased = eased - phase;
    }
    return start + eased * (end - start);
}
extern float getAiRateScale(void);
extern int getActivePhysicsCommandFlags(void);
extern float getEventDeadline(void);
extern void *getDeitySlot(int);
extern float getAIGapDistance(void);
extern float PSQUATMultiply(void *, void *);
extern void dotAxisWithPointOffset(void *, float *, float *);
extern float lbl_8055A48C, gLevelMax, gLevelMin, sTuning444;
extern float lbl_80562174, lbl_80562184, lbl_805621D8, lbl_805621DC;
extern double lbl_805621C8;
extern float lbl_805621E0, lbl_805621E4, lbl_805621E8, lbl_805621EC;
#pragma cplusplus on
extern "C" void computeAIDriverControls(char *driver, float *out) {
    class OtherObj {
    public:
        virtual void d0(); virtual void d1();
        virtual void *getState();
        virtual void d3(); virtual void d4(); virtual void d5();
        virtual void *getTrack();
    };
    class ControllerObj {
    public:
        virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
        virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7();
        virtual void c8();
        virtual void call(float *, float *, int *);
    };
    void *work;
    void *ownerTruck;
    float rateScale;
    int slotIndex;

    /* Compute the AI driver's control output for its steering controller: base
     * path-following values from computeAIDriverTargetPoint, the global AI rate scale with an
     * optional race-end rubber-band, a rival truck's contribution or a quaternion
     * alignment boost, and an interpolated frame index; then dispatch to the car's
     * controller callback and raise its drive flags. */
    ((void (*)(void *, float *))computeAIDriverTargetPoint)(driver, out);
    work = *(void **)(driver + 0x288);
    rateScale = *(float *)((char *)work + 0x34);
    out[0] += *(float *)(driver + 0x58) * rateScale;
    out[1] += *(float *)(driver + 0x5C) * rateScale;
    rateScale = getAiRateScale();

    if (getActivePhysicsCommandFlags() & 0x400) {
        float endValue = sCurrentGameTime;
        float elapsed = getEventDeadline();
        float ratio = ((endValue - elapsed) - gLevelMin) / lbl_805621D8;
        float amount = gLevelMax;
        amount = (amount < ratio) ? amount : ratio;
        amount = (amount > gLevelMin) ? amount : gLevelMin;
        rateScale = gLevelMin + amount * (rateScale - gLevelMin);
    }

    if (*(int *)((char *)work + 0x30) == 0) {
        out[2] = rateScale;
        slotIndex = 0;
        while (slotIndex < getDeitySlotCount()) {
            void *other = getDeitySlot(slotIndex);
            if (slotIndex != *(int *)(driver + 0x290)) {
                void *state = ((OtherObj *)other)->getState();
                if (*(int *)((char *)state + 0x30) == 0) {
                    ownerTruck = *(void **)(driver + 0x294);
                    void *track = ((OtherObj *)other)->getTrack();
                    void *ownerAgain = *(void * volatile *)(driver + 0x294);
                    float (*distance)(void *, float *, float *) =
                        (float (*)(void *, float *, float *))dotAxisWithPointOffset;
                    out[2] += distance((char *)ownerAgain + 0x54,
                                        (float *)((char *)track + 0x60),
                                        (float *)((char *)ownerTruck + 0x60));
                    break;
                }
            }
            ++slotIndex;
        }
    } else {
        float threshold = lbl_805621DC + (lbl_8055A48C + getAIGapDistance());
        float dot = PSQUATMultiply(
            (char *)*(void **)((char *)work + 0x30) + 0x60,
            (char *)*(void **)(driver + 0x294) + 0x60);
        if (dot > threshold) {
            float ratio = (dot - threshold) /
                          (lbl_80562174 * threshold - threshold);
            float amount = gLevelMax;
            amount = (amount < ratio) ? amount : ratio;
            amount = (amount > gLevelMin) ? amount : gLevelMin;
            out[2] = rateScale + amount * ((sTuning444 + rateScale) - rateScale);
        } else {
            float base = rateScale - sTuning444;
            float ratio;
            float amount;
            base = (gLevelMin > base) ? gLevelMin : base;
            ratio = (dot - (lbl_805621DC + lbl_8055A48C)) /
                    (threshold - (lbl_805621DC + lbl_8055A48C));
            amount = gLevelMax;
            amount = (amount < ratio) ? amount : ratio;
            amount = (amount > gLevelMin) ? amount : gLevelMin;
            out[2] = base + amount * (rateScale - base);
        }
    }

    {
        int index = *(int *)(driver + 0x290);
        float frame = out[2] + smoothPingPongInterp(
            lbl_805621E0, lbl_805621E4, lbl_80562184,
            *(float *)(driver + 0x26C) +
                lbl_805621E8 * (float)index);
        out[3] = lbl_805621EC;
        out[2] = frame;
    }
    if (*(int *)((char *)*(void **)(driver + 0x294) + 0x2610) == 0) {
        out[2] = gLevelMin;
        *(int *)(driver + 0x2D0) |= 0x10;
    }
    {
        void *controller = *(void **)(driver + 0x28C);
        ((ControllerObj *)controller)->call(out, out + 2, (int *)(driver + 0x2D0));
    }
    *(int *)(driver + 0x2D0) |= 0x826;
}
#pragma cplusplus reset
extern float lbl_8055A488, lbl_8056215C;
extern float PSVECDotProduct(const void *, const void *);
extern float getAiSpeedFactor(int);
/* `axis` dotted with the vector from `origin` to `point`: the difference of the
 * two points is built on the stack and handed to PSVECDotProduct, which leaves
 * the product in f1 -- the caller reads it there, so this stays void-returning. */
/* Dot `axis` with the vector from `origin` to `point`, leaving the product in f1 for the caller. */ void dotAxisWithPointOffset(void * __restrict axis, float * __restrict point, float * __restrict origin) {
    float delta[3];
    delta[0] = point[0] - origin[0];
    delta[1] = point[1] - origin[1];
    delta[2] = point[2] - origin[2];
    PSVECDotProduct(axis, delta);
}

/* Empty stub (no operation). */
/* Empty no-op stub in the driver/AI helper section; no callers found in source. */ void noopDriverStub(void) {

}

/* Return the AI speed factor for this driver's car index (field at +0x290). */
float getDriverAiSpeedFactor(void *driver) {
    return getAiSpeedFactor(*(int *)((unsigned char *)driver + 0x290));
}

#pragma cplusplus on
extern "C" void computeAIDriverTargetPoint(AIDriver *driver, float *target, float dt)
{
  class ControllerObj
  {
  public:
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7();
    virtual void call(float *, float *, int *);
  };
  struct V2
  {
    float x;
    float y;
  };
  /* Compute where this AI driver aims this frame: a lookahead-scaled point on
   * the path (target[0..1]), the road slope there (target[2]) and the target
   * speed (target[3]).  During the 1.5 s fade after a path change the previous
   * and current path followers are blended; afterwards only the current one
   * is used.  The result then goes through the slope/active/mode-3 speed
   * shaping, a right-vector offset, and optional follow-the-car-in-front
   * targeting, before the controller object consumes it. */
  AIConfig *cfg = driver->config;
  AIPathSample crossCurr;   /* current-path sample used for the target point */
  AIPathSample crossPrev;   /* previous-path sample used during the fade */
  AIPathSample spdCurr;     /* current-path sample used for the slope */
  AIPathSample spdPrev;     /* previous-path sample used during the fade */
  AIPathSample speedSample; /* first sample: drives the lookahead distance */
  AIPathSample slopeSample; /* current-path sample for the no-fade slope */
  float crossCurrDir[2];
  float crossPrevDir[2];
  float crossCurrPos[2];
  float crossPrevPos[2];
  float spdCurrDir[2];
  float spdPrevDir[2];
  float spdCurrPos[2];
  float spdPrevPos[2];
  V2 posStore;
  float crossValues[2];
  float spdValues[2];
  float proxInfo[2];
  V2 posLerp;
  float now;
  float lookahead;
  float vb;
  float speedDist;
  float speedFactor;
  float crossBlend;
  int useProx;
  int inFade;
  speedSample.node = 0;
  speedSample.limit = 0x2710;
  speedSample.t = 0.0f;
  advancePathFollower(driver->pathFollower, 0, 0, 0, &speedSample, cfg->lookaheadBase + (cfg->lookaheadScale * driver->speed));
  {
    void *node;
    float paramA;
    float paramB;
    float sampleT;
    float denom;
    paramB = speedSample.node->next->param24;
    paramA = ((AIPathNode * volatile &)speedSample.node)->param24;
    node = P80194FD0(driver->pathFollower, 0x2C);
    sampleT = speedSample.t;
    denom = F80194FD0(node, 0x14);
    speedFactor = ((float (*)(float, float, float, float)) lerpByRemainingFraction)(paramA + (sampleT * (paramB - paramA)), cfg->lookaheadParam60, cfg->lookaheadParam64, denom);
  }
  target[3] = driver->speedScale * speedFactor;
  speedDist = target[3] * driver->speed;
  lookahead = driver->config->minLookahead;
  lookahead = (lookahead > speedDist) ? (lookahead) : (speedDist);
  now = driver->currentTime;
  inFade = (now - driver->crossStartTime) < 1.5f;
  if (inFade)
  {
    crossPrev.node = 0;
    crossPrev.limit = 0x2710;
    crossPrev.t = 0.0f;
    crossCurr.node = 0;
    crossCurr.limit = 0x2710;
    crossCurr.t = 0.0f;
    advancePathFollower(&driver->prevFollowerPad[0], crossPrevPos, crossPrevDir, &crossValues[0], &crossPrev, lookahead);
    advancePathFollower(&driver->currFollowerPad[0], crossCurrPos, crossCurrDir, &crossValues[1], &crossCurr, lookahead);
    if ((target + 2) != 0)
    {
      float valueB;
      crossBlend = (now - driver->crossStartTime) / 1.5f;
      valueB = crossValues[1];
      target[2] = (crossBlend * (valueB - crossValues[0])) + crossValues[0];
    }
    if (target != 0)
    {
      float x0;
      float x1;
      float y0;
      float y1;
      float fadeT;
      fadeT = (now - driver->crossStartTime) / lbl_805621C0;
      y1 = crossCurrPos[1];
      y0 = crossPrevPos[1];
      x1 = crossCurrPos[0];
      x0 = crossPrevPos[0];
      posLerp.y = y0 + (fadeT * (y1 - y0));
      posLerp.x = x0 + (fadeT * (x1 - x0));
      *((double *) (&posStore)) = *((double *) (&posLerp));
      target[0] = posStore.x;
      target[1] = posStore.y;
    }
    if (&driver->pathSlope != 0)
    {
      AIPathNode *first = crossCurr.node;
      AIPathNode *left = first->next;
      AIPathNode *right = crossPrev.node->next;
      {
        float nextA = left->param2C;
        float baseA = first->param2C;
        float deltaA = nextA - baseA;
        float scaleA = crossCurr.t;
        float baseB, nextB, scaleB, valueA, valueB, fraction;
        nextB = right->param2C;
        baseB = ((AIPathNode * volatile &)crossPrev.node)->param2C;
        scaleB = crossPrev.t;
        valueA = baseA + (scaleA * deltaA);
        valueB = baseB + (scaleB * (nextB - baseB));
        fraction = (now - driver->crossStartTime) / lbl_805621C0;
        driver->pathSlope = valueB + (fraction * (valueA - valueB));
      }
    }
  }
  else if (&driver->pathSlope != 0)
  {
    slopeSample.node = 0;
    slopeSample.limit = 0x2710;
    slopeSample.t = 0.0f;
    advancePathFollower(&driver->currFollowerPad[0], target, 0, target + 2, &slopeSample, lookahead);
    float slopeA;
    float slopeT;
    float slopeB = slopeSample.node->next->param2C;
    slopeA = ((AIPathNode * volatile &)slopeSample.node)->param2C;
    slopeT = slopeSample.t;
    driver->pathSlope = slopeA + (slopeT * (slopeB - slopeA));
  }
  else
  {
    advancePathFollower(&driver->currFollowerPad[0], target, 0, target + 2, 0, lookahead);
  }
  now = driver->currentTime;
  driver->targetX = target[0];
  driver->targetY = target[1];
  driver->hasTarget = 1;
  inFade = (now - driver->crossStartTime) < 1.5f;
  if (inFade)
  {
    spdPrev.node = 0;
    spdPrev.limit = 0x2710;
    spdPrev.t = 0.0f;
    spdCurr.node = 0;
    spdCurr.limit = 0x2710;
    spdCurr.t = 0.0f;
    advancePathFollower(&driver->prevFollowerPad[0], spdPrevPos, spdPrevDir, &spdValues[0], &spdPrev, 0.65f * lookahead);
    advancePathFollower(&driver->currFollowerPad[0], spdCurrPos, spdCurrDir, &spdValues[1], &spdCurr, 0.65f * lookahead);
    if ((target + 2) != 0)
    {
      float valueB;
      crossBlend = (now - driver->crossStartTime) / 1.5f;
      valueB = spdValues[1];
      target[2] = (crossBlend * (valueB - spdValues[0])) + spdValues[0];
    }
  }
  else
  {
    advancePathFollower(&driver->currFollowerPad[0], 0, 0, target + 2, 0, 0.65f * lookahead);
  }
  target[2] = target[2] * ((Fn94FC8) getDriverAiSpeedFactor)(driver);
  if (driver->activeState != 0)
  {
    float top = 10.0f + driver->activeStartTime;
    float cur = driver->currentTime;
    float u = (cur - driver->activeStartTime) / (top - driver->activeStartTime);
    float w = 1.0f;
    w = (w < u) ? (w) : (u);
    w = (w > 0.0f) ? (w) : (0.0f);
    float scale = gLevelMin + (w * gLevelMax);
    target[2] = target[2] * (gLevelMax + (scale * lbl_805621F4));
  }
  speedFactor = ((Fn948B0) fn_801948B0)(driver, 0, dt);
  target[0] = target[0] + (driver->rightDirX * speedFactor);
  target[1] = target[1] + (driver->rightDirY * speedFactor);
  if (driver->aiMode == 3)
  {
    float top = 12.0f + driver->mode3StartTime;
    float cur = driver->currentTime;
    float u = (cur - driver->mode3StartTime) / (top - driver->mode3StartTime);
    float w = 1.0f;
    w = (w < u) ? (w) : (u);
    w = (w > 0.0f) ? (w) : (0.0f);
    target[2] = target[2] * (1.0f + (w * lbl_805621FC));
  }
  useProx = ((s_optionFlags & 1) && (s_optionFlags & 0x20)) ? 1 : 0;
  if (useProx != 0)
  {
    if (driver->ignoreCarId != (-1))
    {
      struct PT { unsigned char pad[0xC]; int stride; unsigned char *base; };
      PT *tbl = (PT *) defaultProxer;
      void **row = (void **) (tbl->base + (driver->carIndex * tbl->stride) + 0x18);
      void *ent = row[driver->ignoreCarId];
      if (F80194FD0(ent, 0x18) < 2500.0f)
      {
        AIVehicle *veh = ((AIVehicle *(*)(int))getRegisteredObject)(driver->ignoreCarId);
        readProxPairDelta(ent, driver->carIndex, proxInfo);
        if (proxInfo[1] > 0.0f)
        {
          target[0] = veh->pos[0];
          target[1] = veh->pos[2];
          target[2] = ((0, veh->speed25CC)) + (80.0f / 3.6f);
        }
        else
        {
          float z = veh->speed25CC - (16.0f / 3.6f);
          z = (z > (16.0f / 3.6f)) ? (z) : (16.0f / 3.6f);
          target[2] = z;
        }
      }
    }
  }
  ((ControllerObj *)driver->controller)->call(target, target + 2, &driver->flags);
}
#pragma cplusplus reset
/* Compute a trajectory sample position and offset it by the object's local translation scaled by its current scale. */
/* Sample the AI driver's target trajectory point and offset it by the actor's local translation scaled by its size factor. */ void applyScaledTranslationToTargetPoint(void *actor, float *outPos) {
    float scale;
    ((void (*)(void *, float *))computeAIDriverTargetPoint)(actor, outPos);
    scale = *(float *)((unsigned char *)actor + 0x2B8);
    outPos[0] += *(float *)((unsigned char *)actor + 0x58) * scale;
    outPos[1] += *(float *)((unsigned char *)actor + 0x5C) * scale;
}

extern void easeAIDriverOutputPoint(void *, void *);
extern void fn_801981A0(void *, void *);
extern void fn_8019743C(AIDriver *, void *);
extern void fn_80197BD0(AIDriver *, AIDriverControlOut *);
extern void steerAIDriverOutputVector(void *, float *);
extern unsigned char getAutomationEntryByte5D(int);
/* Compute the AI driver's target position by blending the path waypoint values at +0x24 of the
 * two cursors (cursorA / cursorB), then run the driver smoothing, steering and output update passes. */
void updateAIDriverTarget(void *self, void *out)
{
  struct IntPair
  {
    int x;
    int y;
  };
  struct Scratch
  {
    int x;
    int y;
    float z;
    float w;
  } scratch;
  struct PathCursor
  {
    char pad00[0x14];
    struct PathCursor *next;  /* +0x14 */
    char pad18[0x0C];
    float value;              /* +0x24 racing-line value at the cursor */
  };
  struct AIDriver
  {
    char pad000[0x1C];
    float positionZ;            /* +0x1C output z stored back on the driver */
    char pad020[0x14C];
    struct PathCursor *cursorB; /* +0x16C */
    float progScaleB;           /* +0x170 */
    char pad174[0x2C];
    struct PathCursor *cursorA; /* +0x1A0 */
    float progScaleA;           /* +0x1A4 */
    char pad1A8[0x28];
    float timeA;                /* +0x1D0 */
    char pad1D4[0x10];
    float timeBase;             /* +0x1E4 */
    char pad1E8[0x80];
    int mode;                   /* +0x268 */
    float timeNow;              /* +0x26C */
    char pad270[0x20];
    int deityIndex;             /* +0x290 */
    char pad294[0x28];
    float rampLimit;            /* +0x2BC */
    char pad2C0[0x10];
    int flags;                  /* +0x2D0 */
  };
  struct AIDriver *driver = (struct AIDriver *) self;
  float threshold = 1.5f;
  float previous;
  float current;
  float difference;
  float interpolated;
  int doInterpolate;
  void *first;
  void *second;
  void *left;
  void *right;
  int flags;
  current = *((volatile float *) (&driver->timeNow));
  previous = *((volatile float *) (&driver->timeA));
  *((volatile int *) (&driver->flags)) = 0;
  difference = current - previous;
  doInterpolate = difference < threshold;
  if (doInterpolate)
  {
    first = driver->cursorA;
    second = driver->cursorB;
    left = *((void **) (((char *) first) + 0x14));
    right = *((void **) (((char *) second) + 0x14));
    {
      float nextA = *((float *) (((char *) left) + 0x24));
      float baseA = *((float *) (((char *) first) + 0x24));
      float deltaA = nextA - baseA;
      float scaleA = driver->progScaleA;
      float baseB, nextB, deltaB, scaleB, valueA, valueB, fraction;
      nextB = *((float *) (((char *) right) + 0x24));
      baseB = *((float *) (((char *) second) + 0x24));
      scaleB = driver->progScaleB;
      valueA = baseA + (scaleA * deltaA);
      valueB = baseB + (scaleB * (nextB - baseB));
      fraction = difference / threshold;
      interpolated = valueB + (fraction * (valueA - valueB));
    }
  }
  else
  {
    float next;
    float base;
    float value;
    float delta;
    first = driver->cursorA;
    left = *((void **) (((char *) first) + 0x14));
    next = *((float *) (((char *) left) + 0x24));
    base = *((float *) (((char *) first) + 0x24));
    value = driver->progScaleA;
    delta = next - base;
    interpolated = base + (value * delta);
  }
  if (driver->mode == 1)
  {
    ((void (*)(void *, void *, float)) computeAIDriverControls)(self, out, interpolated);
  }
  else
  {
    if (1)
    {
      ((void (*)(void *, void *, float)) computeAIDriverTargetPoint)(self, out, interpolated);
    }
    if ((driver->timeNow - driver->timeBase) < driver->rampLimit)
    {
      *((struct IntPair *) (&scratch)) = *((struct IntPair *) out);
      scratch.z = ((float *) out)[2];
      scratch.w = ((float *) out)[3];
      ((void (*)(void *, float *, float)) applyScaledTranslationToTargetPoint)(self, (float *) (&scratch), interpolated);
      {
        float t = (driver->timeNow - driver->timeBase) / driver->rampLimit;
        t = t * t;
        lerpAIDriverPoint(self, (float *) out, (float *) (&scratch), (float *) out, t);
      }
    }
  }
  easeAIDriverOutputPoint(self, out);
  driver->positionZ = ((float *) out)[2];
  fn_801981A0(self, out);
  fn_8019743C(self, out);
  fn_80197BD0(self, out);
  steerAIDriverOutputVector(self, out);
  flags = ((int (*)(int)) getAutomationEntryByte5D)(driver->deityIndex);
  if (flags != 0)
  {
    driver->flags |= 0x50;
  }
}

/* Updates the AI control point at +0x20, then expresses it in the truck's local frame
 * and stores it as a unit-length steering direction at vec40/vec44 (length clamped to 0.01). */
void updateDriverSteeringDirection(AIDriver *driver) {
    float length, denominator, scale;
    ((void (*)(void *, void *))updateAIDriverTarget)(driver, &driver->input20);
    transformPointToVehicleLocal(driver, &driver->input20);
    driver->vec40 = driver->input20;
    driver->vec44 = driver->input24;
    length = (float)mslSqrt(driver->input20 * driver->input20 + driver->input24 * driver->input24);
    denominator = lbl_80562148;
    denominator = denominator > length ? denominator : length;
    scale = gLevelMax / denominator;
    driver->vec40 *= scale;
    driver->vec44 *= scale;
}

extern void fn_801958D8();
extern void fn_80195F6C(void *, void *);
extern void updateAiTuningBlend(void *);
extern float sCurrentGameTime;
extern float gLevelMin;
extern void fn_80195654(void *, void *);
extern void transformPointToVehicleLocal(void *, void *);
extern double mslSqrt(float);
extern float gLevelMax;
extern float lbl_80562148;
extern float sSteerRateDecay;
/* Damp the controller's forward velocity (+0x248) by a fixed traction factor
 * (sSteerRateDecay ~= 0.9409). */
/* Damp the driver's steerRate field (+0x248) by the fixed traction factor sSteerRateDecay (0.9409). */ void decaySteerRate(void *driver) { *(float *)((unsigned char *)driver+0x248) *= sSteerRateDecay; }

extern char lbl_803332D8[];
extern float lbl_805621A0;
extern void Abend_Panic(const char *, ...);
void fn_801958D8(void *arg0) {
    int old = *((int *)((char *)arg0 + 0x268));
    int state = *((int *)((char *)*((void **)((char *)arg0 + 0x288)) + 0x24));
    if (old != state) {
        switch (state) {
        case 0:
            *((float *)((char *)arg0 + 0x1E4)) = *((float *)((char *)arg0 + 0x26C));
            *((float *)((char *)arg0 + 0x2B8)) = *((float *)((char *)*((void **)((char *)arg0 + 0x288)) + 0x34));
            *((int *)((char *)arg0 + 0x260)) = 0;
            break;
        case 1:
            *((float *)((char *)arg0 + 0x1E8)) = -1000.0f;
            break;
        case 3: {
            float a = *((float *)((char *)arg0 + 0x26C));
            float b = *((float *)((char *)arg0 + 0x278));
            *((float *)((char *)arg0 + 0x1DC)) = a;
            *((float *)((char *)arg0 + 0x2C0)) = (b > 0.0f) ? 1.0f : -1.0f;
            break;
        }
        default:
            Abend_Panic(lbl_803332D8);
            break;
        }
        *((int *)((char *)arg0 + 0x268)) = state;
    }
}

/* Updates a state machine/object step, applying damage/offroad checks and idle tracking. */
/* Update one truck-driver substep: clear a stale countdown, flag an invalid steer value, pick a new target, apply offroad/damage checks through the driver state machine, and track whether the linked vehicle is idle. */ void updateDriverState(void *arg0) {
    extern double __fabs(double);
    extern char s_floatEpsilon[];
    extern float gLevelMax, gLevelMin, lbl_805621DC;
    extern char lbl_803332F8[];
    extern char lbl_8055A4B0;
    unsigned char *driver = (unsigned char *)arg0;
    void *vehicle;
    float speedDelta;
    float targetGap;
    int phase;
    int isIdle;

    if (driver[0x2A7]) {
        vehicle = *(void **)(driver + 0x294);
        if (*(int *)((char *)vehicle + 0x2620) > 0) {
            driver[0x2A7] = 0;
            resetTruckCountdown(vehicle);
        }
    }

    vehicle = *(void **)(driver + 0x294);
    if (!((float)__fabs((double)*(float *)((char *)vehicle + 0x2690)) <= *(float *)s_floatEpsilon))
        ((void (*)(void *, const char *))noopDriverMessageHook)(arg0, lbl_803332F8);

    fn_80195B28(arg0, gLevelMin);
    speedDelta = *(float *)(driver + 0x26C) - *(float *)(driver + 0x1F4);
    updateVehicleAIDriving(arg0, speedDelta > gLevelMax);

    phase = *(int *)(driver + 0x260);
    switch (phase) {
    case 1:
        targetGap = *(float *)(driver + 0x264);
        targetGap = *(float *)(driver + 0x278) - targetGap;
        if ((float)__fabs((double)targetGap) < lbl_805621DC)
            *(int *)(driver + 0x260) = 2;
        break;
    case 2:
        if (*(float *)(driver + 0x270) < lbl_80562208)
            setDriverPendingAction(arg0);
        break;
    }

    if ((float)__fabs((double)*(float *)(driver + 0x278)) >
            gLevelMax + *(float *)(driver + 0x284) &&
        !(*(int *)(driver + 0x2D0) & 8))
        ((void (*)(void *, const char *))noopOffroadHook)(arg0, &lbl_8055A4B0);

    vehicle = *(void **)(driver + 0x294);
    isIdle = *(int *)((char *)vehicle + 0x2620) == 0;
    if (isIdle && !driver[0x208])
        *(float *)(driver + 0x204) = *(float *)(driver + 0x26C);
    driver[0x208] = isIdle;
}

#pragma scheduling on
void fn_80195B28(void *arg0, float arg1) {
    struct TableEntry {
        float a;
        float b;
        float c;
    };
    float *p = (float *)arg0;
    const struct TableEntry *table;
    int cond;
    int selected;

    if (p[0x234 / 4] < p[0x26C / 4] || 0.0f != arg1) {
        cond = ((int *)getRaceStateBlock())[1] != 0x180201;
        if (cond) {
            selected = *(int *)((char *)arg0 + 0x268) == 1;
            table = (const struct TableEntry *)lbl_80333308;
            if (selected)
                table += 1;
            {
                float first = table->a;
                float base = p[0x26C / 4];
                p[0x22C / 4] = base;
                p[0x234 / 4] = randFloatInRange(3, first, table->b);
            }
            if (!selected)
                p[0x234 / 4] *= lbl_8055E56C;
            {
                float saved = p[0x220 / 4];
                float sum = p[0x234 / 4] + p[0x26C / 4];
                float last = table->c;
                p[0x228 / 4] = saved;
                p[0x234 / 4] = sum;
                p[0x230 / 4] = last;
            }
            if (selected)
                p[0x224 / 4] = randFloatInRange(3, lbl_8056220C, lbl_8056215C);
            else
                p[0x224 / 4] = randFloatInRange(3, sClampMinusOne, gLevelMax);
            if (0.0f != arg1) {
                float raw = p[0x224 / 4];
                float value = (float)__fabs((double)raw);
                float scale;
                if (arg1 > 0.0f)
                    scale = gLevelMax;
                else
                    scale = sClampMinusOne;
                p[0x224 / 4] = scale * value;
            }
        } else {
            float base = p[0x26C / 4];
            float constant = 0.0f;
            p[0x234 / 4] = base;
            p[0x228 / 4] = constant;
            p[0x224 / 4] = constant;
            p[0x22C / 4] = base;
            p[0x230 / 4] = base;
        }
    }
}
extern void fn_80194324();
extern void updateDriverActiveState(void *);
extern float lbl_805621BC, lbl_80562210, lbl_80562214, lbl_80562218;
/* Periodically refreshes an object's state, updates a timed fade/state transition
 * based on threshold checks, and advances its tick counter. */
/* Update the driver's impact timer: decay it, and when it passes 100 while nearly stopped trigger the mode transition; every 0x80 ticks run the stuck-check and active-state helpers, then advance the tick counter. */ void updateDriverImpactTimer(void *driver) {
    int currentMode;
    if (!(*(int *)((char *)driver + 4) & 0x7F)) {
        fn_80194324();
        updateDriverActiveState(driver);
    }
    if (*(float *)((char *)driver + 0x270) < lbl_805621BC &&
        *(float *)((char *)driver + 0x2A0) > lbl_80562210) {
        *(float *)((char *)driver + 0x2A0) = lbl_80562214;
        if (*(int *)((char *)driver + 0x260) == 0) {
            currentMode = *(int *)((char *)driver + 0x210);
            if (currentMode != 1) {
                if (*(int *)((char *)driver + 0x214) == 2) {
                    *(int *)((char *)driver + 0x214) = currentMode;
                    *(int *)((char *)driver + 0x210) = 1;
                } else {
                    *(int *)((char *)driver + 0x210) = 1;
                }
                *(float *)((char *)driver + 0x218) = *(float *)((char *)driver + 0x26C);
            }
        } else {
            *(int *)((char *)driver + 0x260) = 2;
        }
    } else {
        *(float *)((char *)driver + 0x2A0) *= lbl_80562218;
    }
    ++*(int *)((char *)driver + 4);
}

extern int fn_801388F4(void *);
extern void pathFollowerStepThunk(void *, float *);
extern float lbl_805621C0;
struct Shape_80195D80 {
    unsigned char pad0[0x14];
    float f14;
    unsigned char pad1[0x10];
    int f28;
};
struct SnapHead_80195D80 {
    void *w0;
    unsigned int w[2];
};
struct SnapBody_80195D80 {
    unsigned int w[6];
};
struct Snap_80195D80 {
    struct SnapHead_80195D80 h;
    struct SnapBody_80195D80 body;
    unsigned char b;
    struct Shape_80195D80 *shape;
    unsigned int w2;
};
struct Obj_80195D80 {
    unsigned int pad;
    struct Snap_80195D80 snap;
};
#pragma cplusplus on
class Vt_80195D80 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4();
    virtual Obj_80195D80 *v5();
};
struct Other_80195D80 {
    unsigned char p0[0x54];
    float a54, a58, a5c;
    unsigned char p1[0x94 - 0x60];
    float a94, a98, a9c;
    unsigned char p2[0x5BC - 0xA0];
    float a5bc;
};
struct Self_80195D80 {
    unsigned char p0[0x18];
    int f18;
    unsigned char p1[0x168 - 0x1C];
    unsigned char f168[4];
    struct Snap_80195D80 prev;
    unsigned char p2[4];
    struct Snap_80195D80 cur;
    float f1d0;
    unsigned char p3[0x28C - 0x1D4];
    void *src;
    unsigned char p4[4];
    struct Other_80195D80 *other;
    unsigned char p5[0x2C8 - 0x298];
    int f2c8;
    float f2cc;
};
#pragma opt_lifetimes off
extern "C" void fn_80195D80(void *arg0, float arg1) {
    Self_80195D80 *self = (Self_80195D80 *)arg0;
    Obj_80195D80 *obj = ((Vt_80195D80 *)self->src)->v5();
    Shape_80195D80 *next;
    int changed;
    int cond;
    float vec[5];
    Other_80195D80 *o;
    Shape_80195D80 *shape;
    float dy, dz, dx, s, x, z;
    float px, py;
    self->f2cc = obj->snap.shape->f14;
    self->f2c8 = obj->snap.shape->f28;
    self->f18 = fn_801388F4(obj->snap.h.w0);
    changed = 0;
    shape = self->cur.shape;
    o = self->other;
    next = obj->snap.shape;
    if (shape != 0 && shape != next) {
        changed = 1;
    }
    if (changed) {
        self->prev.h.w0 = self->cur.h.w0;
        self->prev.h.w[0] = self->cur.h.w[0];
        self->prev.h.w[1] = self->cur.h.w[1];
        self->prev.body.w[0] = self->cur.body.w[0];
        self->prev.body.w[1] = self->cur.body.w[1];
        self->prev.body.w[2] = self->cur.body.w[2];
        self->prev.body.w[3] = self->cur.body.w[3];
        self->prev.body.w[4] = self->cur.body.w[4];
        self->prev.body.w[5] = self->cur.body.w[5];
        self->prev.b = self->cur.b;
        self->prev.shape = self->cur.shape;
        self->prev.w2 = self->cur.w2;
        self->f1d0 = sCurrentGameTime;
    }
    self->cur.h = obj->snap.h;
    self->cur.body = obj->snap.body;
    self->cur.b = obj->snap.b;
    self->cur.shape = obj->snap.shape;
    self->cur.w2 = obj->snap.w2;
    cond = arg1 - self->f1d0 < 1.5f;
    if (cond) {
        s = o->a5bc;
        dx = o->a54;
        dy = o->a58;
        dz = o->a5c;
        px = dx * s;
        py = dy * s;
        x = (px) + (o->a94);
        dx = o->a98 + py;
        vec[2] = x;
        z = o->a9c + dz * s;
        vec[0] = x;
        vec[3] = dx;
        vec[4] = z;
        vec[1] = z;
        pathFollowerStepThunk(self->f168, vec);
    }
}
#pragma opt_lifetimes reset
extern "C" void advancePathFollower(void *, void *, void *, void *, void *, float);
extern "C" int Abend_Log(const char *, ...);
void fn_80195F6C(void *arg0, void *arg1)
{
  extern float lbl_8055A488;
  extern float lbl_8055A48C;
  extern float lbl_80562210;
  extern char lbl_8033332C[];
  struct Trio
  {
    void *p;
    float f;
    unsigned int i;
  };
  char *self = (char *) arg0;
  Trio sp24;
  Trio sp18;
  float f2;
  float keep;
  float m;
  float t;
  int flag;
  char *obj;
  if ((*((unsigned char *) (self + 0x2A5))) == 0)
  {
    void *temp;
    obj = *((char **) (self + 0x164));
    temp = *((void **) (obj + 4));
    sp24.p = temp;
    sp24.f = *((float *) (obj + 8));
    sp24.i = *((int *) (obj + 0xC));
    fn_80195D80(arg0, *((float *) (self + 0x26C)));
    *((int *) ((*((char **) (self + 0x164))) + 0xC)) = 0;
    f2 = *((float *) ((*((char **) ((*((char **) (self + 0x164))) + 4))) + 0x28));
    if (!((*(((unsigned char *) sp24.p) + 0x35)) & 1))
    {
      f2 = f2 * lbl_80562210;
    }
    *((float *) (self + 0x284)) = 0.5f * f2;
    *((float *) (self + 0x274)) = (0.5f * (f2 - lbl_8055A488)) - 0.305f;
    flag = ((*((int *) (self + 0x268))) == 0) || ((*((int *) (self + 0x268))) == 3);
    if (!flag)
    {
      *((float *) (self + 0x274)) = (*((float *) (self + 0x274))) - 0.61f;
    }
    if ((*((float *) (self + 0x274))) <= 0.0f)
    {
      Abend_Log(lbl_8033332C, (double) (*((float *) (self + 0x274))), (double) f2, (double) lbl_8055A488, (double) 0.305f);
    }
    obj = *((char **) (self + 0x164));
    keep = 0.5f;
    *((float *) (self + 0x278)) = *((float *) (obj + 0x40));
    *((float *) (self + 0x280)) = *((float *) (obj + 0x48));
    *((float *) (self + 0x27C)) = *((float *) (obj + 0x44));
    *((unsigned char *) (self + 0x2FE)) = 0;
    m = (lbl_8055A48C > (0.3f * (*((float *) (self + 0x270))))) ? lbl_8055A48C : (0.3f * (*((float *) (self + 0x270))));
    sp18.p = 0;
    sp18.i = 0x2710;
    sp18.f = 0.0f;
    advancePathFollower(*((void **) (self + 0x164)), 0, 0, self + 0x50, &sp18, m);
    *((float *) (self + 0x54)) = keep;
    *((void **) (self + 0x68)) = sp18.p;
    *((float *) (self + 0x6C)) = sp18.f;
    *((int *) (self + 0x70)) = sp18.i;
    if ((*(((unsigned char *) (*((void **) (self + 0x68)))) + 0x34)) == 3)
    {
      *((float *) (self + 0x50)) = 40.0f;
    }
    if (sp18.p != 0)
    {
      char *a = (char *) sp18.p;
      char *b = *((char **) (a + 0x14));
      float v[4];
      float inv;
      v[1] = (*((float *) (a + 0xC))) + (sp18.f * ((*((float *) (b + 0xC))) - (*((float *) (a + 0xC)))));
      v[0] = (*((float *) (a + 8))) + (sp18.f * ((*((float *) (b + 8))) - (*((float *) (a + 8)))));
      v[2] = (*((float *) (a + 0))) + (sp18.f * ((*((float *) (b + 0))) - (*((float *) (a + 0)))));
      v[3] = (*((float *) (a + 4))) + (sp18.f * ((*((float *) (b + 4))) - (*((float *) (a + 4)))));
      inv = 1.0f / ((float) mslSqrt((v[0] * v[0]) + (v[1] * v[1])));
      v[0] = v[0] * inv;
      v[1] = v[1] * inv;
      *((float *) (self + 0x48)) = v[2];
      *((float *) (self + 0x4C)) = v[3];
      *((float *) (self + 0x58)) = v[1];
      *((float *) (self + 0x5C)) = -v[0];
      *((float *) (self + 0x60)) = v[0];
      *((float *) (self + 0x64)) = v[1];
    }
  }
}

#pragma cplusplus reset

/* Empty driver notification hook: invoked via function-pointer casts with (driver, 0) in updateActiveAIDriver and (driver, "i am damaged") in the truck-driver substep; does nothing. */ void noopDriverMessageHook(void) {
    /* Empty stub (no operation). */
}

/* Per-frame orbit (race-director) scaling for one AI driver, run first in the
 * driver's state-0 tick (fn_80198530, from dispatchAIDriverState case 0).
 *
 * The car's current orbit speed factor -- the rubber-band multiplier the orbit
 * automation keeps per car (computeVehicleFactor; 1.0 while the automation is off, and
 * bounded by the value file's "max_sf") -- is folded into the driver's own
 * speed scalar at +0x28.  Once the game mode's timer (updateArenaEventMode steps it by
 * one 1/60 s frame while the mode runs) has passed 4 s, the driver also forces
 * the drive word at +0x2D0 on: 0x1150 = 0x10 | 0x40 | 0x100 | 0x1000, the same
 * word computeAIDriverControls hands to the steering controller. */
void applyAIDriverOrbitScaling(void *aiDriver) {
    #define DRV_SPEED_SCALAR(d) (*(float *)((char *)(d) + 0x28))
    #define DRV_CAR_INDEX(d) (*(int *)((char *)(d) + 0x290))
    #define DRV_DRIVE_FLAGS(d) (*(int *)((char *)(d) + 0x2D0))
    #define Orbit_GetSpeedFactor computeVehicleFactor
    #define ModeTimerPastIntro modeTimerPastIntro
    extern float Orbit_GetSpeedFactor(int);
    extern int ModeTimerPastIntro(void);
    DRV_SPEED_SCALAR(aiDriver) *= Orbit_GetSpeedFactor(DRV_CAR_INDEX(aiDriver));
    if (ModeTimerPastIntro() != 0) {
        DRV_DRIVE_FLAGS(aiDriver) |= 0x1150;
    }
    #undef DRV_SPEED_SCALAR
    #undef DRV_CAR_INDEX
    #undef DRV_DRIVE_FLAGS
    #undef Orbit_GetSpeedFactor
    #undef ModeTimerPastIntro
}

extern float gLevelMax, gLevelMin;
extern const float lbl_80562230, lbl_80562234, lbl_80562238;
extern float __fabsf(float);
#pragma opt_propagation off
/* Map an AI driver's inputs (accel pedal, speed·dir dot, brake pedal) to throttle, brake and gear direction; near-zero accel coasts, opposite signs brake instead of driving. */ void computeAiThrottleBrake(float *throttleOut, float *brakeOut, int *dirOut, float accel, float speedDot, float brakeIn)
{
  float ratio;
  double accelMag;
  float ratioCopy;
  float dotCopy;
  int dir;
  ratio = (accel - speedDot) + 1.33333f;
  ratio /= brakeIn;
  accelMag = __fabs((double) accel);
  if (((float) accelMag) < 0.1f)
  {
    *brakeOut = 1.0f;
    *throttleOut = 0.0f;
    *dirOut = 0;
    return;
  }
  if (((float) __fabs((double) speedDot)) < 0.444444f)
  {
    goto direct_case;
  }
  dotCopy = speedDot;
  ratioCopy = ratio;
  {
    int s1 = (*((int *) (&dotCopy))) & 0x80000000;
    int s0 = (*((int *) (&ratioCopy))) & 0x80000000;
    if (s0 != s1)
    {
      goto different_sign;
    }
  }
  direct_case:
  *throttleOut = ((float) __fabs((double) ratio)) / 4.905f;

  *brakeOut = 0.0f;
  goto finish;
  different_sign:
  {
    double d = __fabs((double) ratio);
    *throttleOut = 0.0f;
    *brakeOut = (float) d / 11.772f;
  }
  finish:
  if (accel > 0.0f)
  {
    dir = 1;
  }
  else
  {
    dir = -1;
  }

  *dirOut = dir;
}
#pragma opt_propagation reset
  extern float computeVehicleFactor(int);
  extern int modeTimerPastIntro(void);
  extern int defaultProxer;
  extern void setTruckSteerValue(void *, float);
  extern void setTruckStateFlag260D(int, int);
  extern void sortProxerRowIndices(int, int);
  extern void setProxerRowActive(int, int, int);
#pragma scheduling invalid_target
/* Clear truck control fields and deactivate its proximity-table row for an inactive racer controller. */
/* Deactivate an inactive AI driver: reset its truck's physics/steer/control fields and clear its proximity-table row. */ void deactivateAIDriver(void *controller) {
    setTruckBrakeValue(*(int *)((char *)controller + 0x294), 1.0f);
    setTruckSteeringField25E0(*(int *)((char *)controller + 0x294), 0.0f);
    setTruckSteerValue(*(void **)((char *)controller + 0x294), 0.0f);
    setTruckStateFlag260D(*(int *)((char *)controller + 0x294), 0);
    sortProxerRowIndices(defaultProxer, *(int *)((char *)controller + 0x290));
    setProxerRowActive(defaultProxer, *(int *)((char *)controller + 0x290), 0);
}
      extern int getDeitySlotCount(void);
    extern void getDeitySlotForRank(int);
          extern int isPlayerCar();
      extern void resetAndPlaceAIDriver(void *driver);
/* Per-entry restart callback: hand an AI driver to resetAndPlaceAIDriver (one tail branch). */
/* Per-entry restart callback: hands one AI driver to resetAndPlaceAIDriver (compiles to a single tail branch). */ void restartAiDriverCallback(void *driver) {
    resetAndPlaceAIDriver(driver);
}

#pragma dont_inline on
/* One per-frame tick of an active AI driver: step its state, integrate speed*dt into the global speed accumulator, mark its proxer row active, decay the steer rate, then run the driver state and impact-timer updates. */ void updateActiveAIDriver(void *driver) {
    /* Trigger one state step, accumulate a scaled delta, notify, then run update helpers. */
    void *vehicle;
    float speed;
    float distanceThisFrame;
    ((void (*)(void *, int))noopDriverMessageHook)(driver, 0);
    vehicle = *(void **)((char *)driver + 0x294);
    speed = *(float *)((char *)vehicle + 0x25D4);
    distanceThisFrame = sSecondsPerFrame * speed;
    sAccumulatedDriverSpeed += distanceThisFrame;
    ((void (*)(int, int, int, float, float))setProxerRowActive)(defaultProxer, *(int *)((char *)driver + 0x290), 1, distanceThisFrame, speed);
    decaySteerRate(driver);
    updateDriverState(driver);
    updateDriverImpactTimer(driver);
}
#pragma dont_inline reset
/* Per-driver tail-call wrapper: hand this AI driver to the target-selection pass (fn_80196DC4). */ void selectAIDriverTarget(void *driver) {
    /* Tail-call wrapper for fn_80196DC4. */
    fn_80196DC4(driver);
}

#pragma dont_inline on
/* Normalize the controller's XY vector (updateDriverSteeringDirection), but only while its state is 0. */
/* Update the driver's steering direction only while the controller state (+0x210) is 0; the goto chain mirrors the original branch layout. */ void maybeUpdateDriverSteeringDirection(void *controller) {
    int state = *(int *)((char *)controller + 0x210);
    if (state == 1) {
        goto done;
    }
    if (state >= 1) {
        goto done;
    }
    if (state >= 0) {
        goto tail;
    }
done:
    return;
tail:
    updateDriverSteeringDirection(controller);
}

/* True when the car at carIndex in the car table carries the player-car FourCC ('PCAR') at +0x10. */ int isPlayerCar(int carIndex) {
#define CAR_TAG_PLAYER_CAR 0x50434152 /* 'PCAR' */
    /* True when the car at carIndex in the car table carries the player-car FourCC at +0x10. */
    return *(int *)(gCarTable[carIndex] + 0x10) == CAR_TAG_PLAYER_CAR;
#undef CAR_TAG_PLAYER_CAR
}

#pragma dont_inline reset
      extern int getDeitySlotCount(void);
    extern void getDeitySlotForRank(int);
    extern int isPlayerCar();
/* Iterate entries from startIndex to end and return 1 if any checked entry matches the target type. */
/* Return 1 if any car ranked at or after startRank is a player car, scanning the rank-sorted deity slot table. */ int anyPlayerCarFromRank(int startRank) {
      int lastRank = getDeitySlotCount();
      int rank = startRank;
      while (rank <= lastRank) {
          getDeitySlotForRank(rank - 1);
          if (isPlayerCar() != 0) return 1;
          rank++;
      }
      return 0;
  }

extern int randomInt(int, int);
extern void resetTruckCountdown(void *);
extern void applySpinImpulse(void *, float *, float, float);
extern float lbl_80562240;
#pragma cplusplus on
/* If a player car ranks at or after this driver's controller rank, set the driver's spin flag (+0x2A7)
 * and, half the time, reset the vehicle timer and add a random-sign angular spin (basis X at +0x3C
 * scaled by 59.94*1000*massScaleD4) to the vehicle's angular velocity at +0x13C. */
extern "C" void applyRandomSpinToVehicle(void *driver) {
    float spinImpulse[3];
    float massScale;
    float spinRate;
    float scaledMass;
    float sign;
    Vt_80194C4C *controller;

    controller = (Vt_80194C4C *)*(void **)((char *)driver + 0x28C);
    if (anyPlayerCarFromRank(*(int *)((char *)controller->v2() + 4)) != 0) {
        *((unsigned char *)driver + 0x2A7) = 1;
        if (randomInt(3, 10) < 5) {
            resetTruckCountdown(*(void **)((char *)driver + 0x294));
            if (randomInt(3, 2) != 0)
                sign = sClampMinusOne;
            else
                sign = gLevelMax;

            controller = (Vt_80194C4C *)*(void **)((char *)driver + 0x294);
            massScale = *(float *)((char *)controller + 0xD4);
            scaledMass = lbl_805621AC * massScale;
            spinRate = lbl_80562240 * scaledMass;
            spinRate *= sign;
            spinImpulse[0] = *(float *)((char *)controller + 0x3C) * spinRate;
            spinImpulse[1] = *(float *)((char *)controller + 0x40) * spinRate;
            spinImpulse[2] = *(float *)((char *)controller + 0x44) * spinRate;
            applySpinImpulse(*(void **)((char *)driver + 0x294), spinImpulse, spinRate, scaledMass);
        }
    }
}
#pragma cplusplus reset
extern float gLevelMax, gLevelMin, lbl_80562184, sClampMinusOne;
extern float lbl_805621EC, lbl_80562244, lbl_80562248;
extern void queryGroundFromPointNoContext(void *, void *, int, int, void *, float);
extern void setCarFloat2600(void *, float);
extern void setCarFloat2604(void *, float);

/* The truck's world transform in the vehicle object reached at +0x294: three
 * basis vectors followed by the translation (basis X at +0x3C, Y at +0x48, Z at
 * +0x54, translation at +0x60). Dotted with the world up vector, basis Z says how
 * far the nose is up and basis X how far the right side is up. */
typedef struct TruckXf {
    float right[3];    /* basis X */
    float up[3];       /* basis Y */
    float forward[3];  /* basis Z */
    float position[3]; /* translation */
} TruckXf;
#define TRUCK_XF(vehicle) ((TruckXf *)((char *)(vehicle) + 0x3C))

/* queryGroundFromPointNoContext is handed the point to drop to the terrain as whole words (the
 * truck's position) and writes the ground point back as floats: x, the terrain
 * height there, z.  Its second argument comes back as the terrain's surface
 * normal, so it is seeded with the world up for the case where the query finds
 * nothing (queryGroundFromPointNoContext -> resolveGroundSurface -> interpolateGroundCells -> interpolateGridHeightAndNormal). */
typedef union GroundPoint {
    int word[3];
    float f[3];
} GroundPoint;

/* The truck object this controller drives, reached through its +0x294 link. */
#define CTRL_TRUCK(controller) (*(void **)((char *)(controller) + 0x294))
/* Truck flag: non-zero while something else holds the body tilt still. */
#define TRUCK_TILT_FROZEN(truck) (*(int *)((char *)(truck) + 0x2620))
/* How far below the truck's origin its ground contact sits; negative. */
#define TRUCK_GROUND_DEPTH(truck) (*(float *)((char *)(truck) + 0x11C))
/* Controller's sprung air value at +0x23C (smoothSteeringToward springs it towards a
 * target and hands the same value to the truck). */
#define CTRL_AIR_VALUE(controller) (*(float *)((char *)(controller) + 0x23C))

#define F_ZERO gLevelMin /* 0.0f */
#define F_ONE gLevelMax /* 1.0f */
#define TILT_SCALE lbl_80562184 /* 5.0f: turns an axis/up dot into a -1..1 tilt */
#define TILT_MIN sClampMinusOne /* -1.0f: tilts are clamped to -1..1 */
#define GROUND_DEPTH_FLOOR lbl_80562244 /* -0.01f: keeps the ground depth off zero */
#define PITCH_CUTOFF lbl_805621EC /* 0.7f: nose-up wanted when off the ground */
#define PITCH_CUTOFF_SWEEP lbl_80562248 /* -1.1f: how far that cut-off falls */
/* On each grounded tick, drop the truck onto the terrain and set its pitch and roll from the surface normal (near the ground) or from a falling nose-up target (higher up). */ void updateGroundedBodyTilt(void *controller) {
    /* Body tilt tick for a truck controller in its grounded state (dispatchAIDriverState
     * case 0).  The truck's position is dropped onto the terrain, which hands
     * back the ground point and the surface normal there (normal keeps the
     * world up it is seeded with if the query finds nothing).  Close enough to
     * the ground - within the truck's own ground depth - the body's pitch and
     * roll follow that normal, so it leans with the slope.  Further up, the
     * roll goes flat and the nose is aimed up, the wanted nose-up falling from
     * 0.7 to -0.4 as the controller's air value runs from 0 to 1.  Either way
     * the tilt is scaled by 5 and clamped to -1..1 before the truck's physics
     * picks it up (setCarFloat2600 pitch, setCarFloat2604 roll).  Held still while the
     * truck's +0x2620 flag is set. */
    float normal[3];
    GroundPoint ground;
    float airHeight;
    float groundDepth;
    float amount;
    float aboveGround;
    float pitch;
    float tiltScale;
    float noseUp;
    float scaled;
    int nearGround;
    int positionX;
    int positionY;
    char *truck;

    if (TRUCK_TILT_FROZEN(CTRL_TRUCK(controller)) != 0)
        return;

    normal[0] = F_ZERO;
    normal[1] = F_ONE;
    normal[2] = F_ZERO;
    truck = (char *)CTRL_TRUCK(controller);
    positionX = *(int *)(truck + 0x60);   /* the translation, as words */
    positionY = *(int *)(truck + 0x64);
    ground.word[0] = positionX;
    ground.word[1] = positionY;
    ground.word[2] = *(int *)(truck + 0x68);
    queryGroundFromPointNoContext(&ground, normal, 0, ground.word[0], truck, F_ZERO);

    truck = (char *)CTRL_TRUCK(controller);
    airHeight = F_ZERO;
    aboveGround = TRUCK_XF(truck)->position[1] - ground.f[1];
    airHeight = airHeight > aboveGround ? airHeight : aboveGround;
    groundDepth = TRUCK_GROUND_DEPTH(truck);
    groundDepth = groundDepth < GROUND_DEPTH_FLOOR ? groundDepth : GROUND_DEPTH_FLOOR;
    amount = F_ONE;
    nearGround = (-airHeight / groundDepth) < amount;
    tiltScale = TILT_SCALE;
    if (nearGround) {
        float clamped;
        scaled = tiltScale * PSVECDotProduct(normal, TRUCK_XF(truck)->forward);
        clamped = F_ONE;
        clamped = clamped < scaled ? clamped : scaled;
        clamped = clamped > TILT_MIN ? clamped : TILT_MIN;
        setCarFloat2600(CTRL_TRUCK(controller), clamped);

        scaled = tiltScale * PSVECDotProduct(normal, TRUCK_XF(CTRL_TRUCK(controller))->right);
        clamped = F_ONE;
        clamped = clamped < scaled ? clamped : scaled;
        clamped = clamped > TILT_MIN ? clamped : TILT_MIN;
        setCarFloat2604(CTRL_TRUCK(controller), clamped);
        return;
    }

    pitch = __fabs(CTRL_AIR_VALUE(controller));
    pitch = (pitch - F_ZERO) / amount;
    amount = amount < pitch ? amount : pitch;
    amount = amount > F_ZERO ? amount : F_ZERO;
    noseUp = TRUCK_XF(truck)->forward[1] - (PITCH_CUTOFF + amount * PITCH_CUTOFF_SWEEP);
    scaled = tiltScale * noseUp;
    pitch = F_ONE;
    pitch = pitch < scaled ? pitch : scaled;
    pitch = pitch > TILT_MIN ? pitch : TILT_MIN;
    setCarFloat2600(truck, pitch);
    setCarFloat2604(CTRL_TRUCK(controller), F_ZERO);
}

extern void updateStuckDriverState(void *);
extern void fn_80198530(AIDriver *);
/* Per-tick AI driver update, dispatched on the drive-state word at +0x210: state 0 computes the driving controls and applies the grounded body tilt, state 1 runs the stuck-recovery tick (updateStuckDriverState: reverse gear, push forces, and the transition back to the pending state at +0x214). */ void dispatchAIDriverState(void *driver) {
    /* Dispatch the controller's per-tick update based on its current state. */
    int state = *(int *)((char *)driver + 0x210);
    switch (state) {
    case 0:
        fn_80198530(driver);
        updateGroundedBodyTilt(driver);
        return;
    case 1:
        updateStuckDriverState(driver);
        return;
    }
}

/* Ease an active AIDriver's blend value (+0x254) per frame: ramp it toward
 * 1.0 by 0.01, capped at 1.0, or scale it by 0.9604 while the decay flag
 * (+0x250) is set. Also resets the driver's counter at +0x300. */
void easeAIDriverBlendValue(void *driver) {
    float ramped;
    float capped;
    *(int *)((char *)driver + 0x300) = 0;
    if ((int)*(u8 *)((char *)driver + 0x250) != 0) {
        *(float *)((char *)driver + 0x254) *= lbl_8056224C;
        return;
    }
    capped = gLevelMax;
    ramped = lbl_80562148 + *(float *)((char *)driver + 0x254);
    if (capped < ramped) {
        capped = capped;
    } else {
        capped = ramped;
    }
    *(float *)((char *)driver + 0x254) = capped;
}

extern int getGlobalModeFlagPrevFrame(void);
extern int fn_80134A44(int);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling on
#pragma dont_inline on
#pragma cplusplus on
extern "C" void fn_8019684C(void) {
    struct List { int count; void *entry[8]; };
    struct Controller {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void update();
    };
    struct Controllers { Controller *entries[8]; int count; };
    List active, inactive;
    int mode, i;
    Controllers *controllers;
    Controller **iter;
    active.count = 0;
    inactive.count = 0;
    mode = getGlobalModeFlagPrevFrame();
    for (i = 0; i < 8; i++) {
        void *obj = ((void **)gAIDriverTable)[i];
        if (obj && fn_80134A44(i) && *((unsigned char *)obj + 0x2A4)) {
            if (mode || *((unsigned char *)obj + 0x2A5)) inactive.entry[inactive.count++] = obj;
            else active.entry[active.count++] = obj;
        }
    }
    for (i = 0; i < inactive.count; i++) ((void (*)(void *))restartAiDriverCallback)(inactive.entry[i]);
    for (i = 0; i < active.count; i++) ((void (*)(void *))restartAiDriverCallback)(active.entry[i]);
    for (i = 0; i < inactive.count; i++) deactivateAIDriver(inactive.entry[i]);
    for (i = 0; i < active.count; i++) updateActiveAIDriver(active.entry[i]);
    for (i = 0; i < active.count; i++) selectAIDriverTarget(active.entry[i]);
    for (i = 0; i < active.count; i++) maybeUpdateDriverSteeringDirection(active.entry[i]);
    for (i = 0; i < active.count; i++) dispatchAIDriverState(active.entry[i]);
    for (i = 0; i < active.count; i++) easeAIDriverBlendValue(active.entry[i]);
    iter = (Controller **)lbl_804349E0;
    controllers = (Controllers *)lbl_804349E0;
    for (i = 0; i < controllers->count; i++) {
        (*iter)->update();
        iter++;
    }
}
#pragma cplusplus reset
#pragma pop

/* Tail-call thunk to the per-frame AI driver update pass (fn_8019684C: active/inactive split of gAIDriverTable, driver ticks, controller updates); called from updateVehiclePhysics. */ void updateAllAIDriversThunk(void) {
    /* Update all active racer and controller objects for the current frame. */
    fn_8019684C();
}

extern float sTuning444, sClampMinusOne, sStuckPushForce, sStalledPushForce;
extern float sStuckPhaseLimits[2];
extern void applyForceAtPoint(void *, float *, void *, float);
extern void setCarGearDir(void *, int);
extern void setTruckFloat25E8(int, float);
/* Tick of AI driver state 1, the "stuck" state updateDriverImpactTimer enters
 * when the truck has been nearly stopped for a while. It buckets the gap
 * between the driver's adjustment accumulator (+0x26C) and the value saved
 * when the state began (+0x218) against sStuckPhaseLimits {0.1, 1.0}: phase 0
 * (gap < 0.1) pushes the truck along its +0x88 axis by sStuckPushForce and
 * then runs the recovery controls, phase 1 runs only the recovery controls,
 * and phase 2 hands the drive state at +0x210 back to the pending state at
 * +0x214 (arming +0x214 = 2 for the next cycle). The recovery controls put
 * the truck in reverse gear, steer it by the negated x of its normalized
 * target direction (vec40/vec44) clamped to -1..1, release the brake, set
 * +0x25E8 to 1, and while the speed at +0x270 is below 4.44444 also set
 * +0x25E0 to 1, drop +0x25E8 to 0 and push with sStalledPushForce. If either
 * context flag (truck+0x23AC at +0x17C / +0x108) is clear, the tick does
 * nothing. */
void updateStuckDriverState(void *driver)
{
  float *phaseLimits = sStuckPhaseLimits;
  volatile float clampSlots[2];
  int phase = 0;
  float adjustmentGap;
  float pushForce[3];
  float stalledForce[3];
  adjustmentGap = (*((float *) (((char *) driver) + 0x26C))) - (*((float *) (((char *) driver) + 0x218)));
  for (phase = 0; phase < 2; phase++)
  {
    if (adjustmentGap < phaseLimits[phase])
    {
      break;
    }
  }
  {
    void *contextFlags = *((void **) (((char *) driver) + 0x298));
    if (((*((unsigned char *) (((char *) contextFlags) + 0x17C))) == 0) || ((*((unsigned char *) (((char *) contextFlags) + 0x108))) == 0))
    {
      phase = -1;
    }
  }

  if (phase == 0)
  {
    goto case0;
  }
  if (phase >= 0)
  {
    goto nonnegative;
  }
  if (phase < (-1))
  {
    goto transition;
  }
  goto done;
  nonnegative:
  if (phase < 2)
  {
    goto case1;
  }

  goto transition;
  case0:
  {
    void *truck = *((void **) (((char *) driver) + 0x294));
    float pushScale = sStuckPushForce;
    pushForce[0] = (*((float *) (((char *) truck) + 0x88))) * pushScale;
    pushForce[1] = (*((float *) (((char *) truck) + 0x8C))) * pushScale;
    pushForce[2] = (*((float *) (((char *) truck) + 0x90))) * pushScale;
    applyForceAtPoint((void *) (*((void * volatile *) (((char *) driver) + 0x294))), pushForce, ((char *) (*((void **) (((char *) driver) + 0x294)))) + 0x94, pushScale);
  }

  case1:
  {
    float negZero;
    float steer;
    float clampLow;
    float targetX;
    float targetY;
    float rawSteer;
    clampLow = gLevelMin;
    steer = gLevelMax;
    negZero = -clampLow;
    targetY = *((float *) (((char *) driver) + 0x44));
    targetX = *((float *) (((char *) driver) + 0x40));
    clampSlots[0] = clampLow;
    clampSlots[1] = steer;
    rawSteer = -((steer * targetX) + (negZero * targetY));
    steer = (steer < rawSteer) ? (steer) : (rawSteer);
    steer = (steer > sClampMinusOne) ? (steer) : (sClampMinusOne);
    setTruckSteerValue(*((void **) (((char *) driver) + 0x294)), steer);
    setCarGearDir(*((void **) (((char *) driver) + 0x294)), -1);
    setTruckBrakeValue(*((int *) (((char *) driver) + 0x294)), gLevelMin);
    setTruckFloat25E8(*((int *) (((char *) driver) + 0x294)), gLevelMax);
    if (((float) __fabs(*((float *) (((char *) driver) + 0x270)))) < sTuning444)
    {
      setTruckSteeringField25E0(*((int *) (((char *) driver) + 0x294)), gLevelMax);
    }
    if ((*((float *) (((char *) driver) + 0x270))) < sTuning444)
    {
      setTruckFloat25E8(*((int *) (((char *) driver) + 0x294)), gLevelMin);
      {
        void *truck = *((void **) (((char *) driver) + 0x294));
        float pushScale = sStalledPushForce;
        void *forcePoint;
        stalledForce[0] = (*((float *) (((char *) truck) + 0x88))) * pushScale;
        stalledForce[1] = (*((float *) (((char *) truck) + 0x8C))) * pushScale;
        stalledForce[2] = (*((float *) (((char *) truck) + 0x90))) * pushScale;
        forcePoint = *((void **) (((char *) driver) + 0x294));
        applyForceAtPoint((void *) (*((void * volatile *) (((char *) driver) + 0x294))), stalledForce, ((char *) forcePoint) + 0x94, pushScale);
      }
    }
    goto done;
  }

  transition:
  *((int *) (((char *) driver) + 0x210)) = *((int *) (((char *) driver) + 0x214));

  *((int *) (((char *) driver) + 0x214)) = 2;
  done:
  ;

  ;
  ;
  ;
  ;
}

/* MSL float.h classification results (__fpclassifyf/__fpclassifyd).  The header
   itself is not included: it defines __fpclassifyf inline, and the game calls the
   library function. */
enum MslFloatClass { FP_SNAN = 0, FP_QNAN = 1, FP_INFINITE = 2, FP_ZERO = 3, FP_NORMAL = 4, FP_SUBNORMAL = 5 };

#pragma push
#pragma use_lmw_stmw off
static inline int tickDriverShake_signbit(float x) { /* MSL float.h __signbitf() */
    return (int)(*(int *)&x & 0x80000000);
}

#pragma push
#pragma dont_inline off
/* One tick of the driver's shake value at +0x144, run before the rest of the
   driver update (fn_80196DC4) clears the two side-record flags:

     - decay it by the per-instance factor at +0x14C (drawn at random by
       fn_801981A0);
            - when a new best record was just set on either side this frame (+0x9C for
       the positive side, +0x74 for the negative one, both raised by considerDriverTargetCandidate
       together with the record's signed Y at +0xCC) and that Y has the same sign
       as the shake value, damp the value further by sRecordDampFactor (0.81f);
     - when the value has lost magnitude since last frame (+0x148 holds it) and
       the time the next random shake is due at +0x150 is not a usable number
       (NaN or infinite - fn_801981A0 parks -1.0f there and fires on it), re-arm
       it to now (+0x26C) plus a random offset in [sShakeOffsetMin, sShakeOffsetMax);
     - keep the value at +0x148 for next frame's comparison. */
/* Advance the driver's shake value one tick: decay, damp on new records, re-arm the random shake timer. */ void tickDriverShake(void *driver) {
    extern float sRecordDampFactor; /* 0.81f */
    extern int __fpclassifyf(float);
    char *obj = (char *)driver;
    int recordUpdated = 0;
    double prevMagnitude;
    double curMagnitude;
    int timeIsUsable;
    int isNan;
    int isFinite;
    *(float *)(obj + 0x144) = *(float *)(obj + 0x144) * *(float *)(obj + 0x14C);
    if (*(unsigned char *)(obj + 0x9C) != 0 || *(unsigned char *)(obj + 0x74) != 0) {
        recordUpdated = 1;
    }
    if (recordUpdated != 0) {
        if (tickDriverShake_signbit(*(float *)(obj + 0xCC)) == tickDriverShake_signbit(*(float *)(obj + 0x144))) {
            *(float *)(obj + 0x144) = *(float *)(obj + 0x144) * sRecordDampFactor;
        }
    }
    prevMagnitude = __fabs(*(float *)(obj + 0x148));
    curMagnitude = __fabs(*(float *)(obj + 0x144));
    if ((float)curMagnitude < (float)prevMagnitude) {
        float nextShakeTime = *(float *)(obj + 0x150);
        timeIsUsable = 0;
        isNan = __fpclassifyf(nextShakeTime) == FP_QNAN; /* isnan() */
        if (!isNan) {
            isFinite = __fpclassifyf(nextShakeTime) > FP_INFINITE; /* isfinite() */
            if (isFinite) {
                timeIsUsable = 1;
            }
        }
        if (timeIsUsable == 0) {
            *(float *)(obj + 0x150) = *(float *)(obj + 0x26C) + randFloatInRange(3, sShakeOffsetMin, sShakeOffsetMax);
        }
    }
    *(float *)(obj + 0x148) = *(float *)(obj + 0x144);
}
#pragma pop
extern int considerDriverTargetCandidate(void *, void *);
extern int considerMovingTruckTarget(void *, void *);
extern int fn_80197FE4(void *, void *);
extern int readProxPairDelta(void *, int, float *);
extern int readProxPairSpeedDelta(void *, int, float *);
extern int lbl_802F9578[3];
#pragma push
#pragma opt_common_subs off
void fn_80196DC4(void *arg0)
{
  struct Cnt
  {
    int a;
    int b;
    int c;
  };
  struct Entry
  {
    u8 pad0[8];
    u8 b8;
    u8 pad9[3];
    int w0C;
    u8 b10;
    u8 pad11[3];
    int w14;
  };
  struct Info
  {
    struct Entry *e;
    float f[4];
    u8 b;
    int w;
  };
  struct Table
  {
    int count;
    int pad4[2];
    int stride;
    char *base;
  };
  struct Cnt cnt;
  struct Info info;
  char *obj = (char *) arg0;
  float negx;
  float x;
  int s;
  int n;
  int i;
  float zero;
  tickDriverShake(arg0);
  x = *((float *) (obj + 0x274));
  *((u8 *) (obj + 0x74)) = 0;
  *((u8 *) (obj + 0x9C)) = 0;
  negx = -x;
  *((u8 *) (obj + 0xFC)) = 0;
  *((int *) (obj + 0x100)) = 0;
  *((int *) (obj + 0x98)) = 0;
  *((float *) (obj + 0x94)) = -1000.0f;
  *((int *) (obj + 0xC0)) = 0;
  *((float *) (obj + 0xBC)) = 1000.0f;
  *((u8 *) (obj + 0x9C)) = 0;
  *((u8 *) (obj + 0x74)) = 0;
  *((float *) (obj + 0xC4)) = negx;
  *((float *) (obj + 0xD0)) = negx;
  *((float *) (obj + 0xC8)) = x;
  *((float *) (obj + 0xD4)) = x;
  *((u8 *) (obj + 0x11C)) = 0;
  *((float *) (obj + 0x120)) = 0.0f;
  ((void (*)(int, int, float, float, float, float)) sortProxerRowIndices)(defaultProxer, *((int *) (obj + 0x290)), 1000.0f, -1000.0f, x, negx);
  cnt = *(const struct Cnt *)lbl_802F9578;
  zero = 0.0f;
  n = (*((struct Table **) (&defaultProxer)))->count - 1;
  for (i = 0; i < n; i++)
  {
    struct Table *t = *((struct Table **) (&defaultProxer));
    struct Entry *e;
    s = *((int *) (obj + 0x290));
    e = *((struct Entry **) ((((i + (t->count * 2)) * 4) + (t->base + (s * t->stride))) + 0x18));
    if (e == 0)
    {
      break;
    }
    if (((s == e->w0C) ? (e->b8) : (e->b10)) == 0)
    {
      break;
    }
    info.e = e;
    if (e != 0)
    {
      readProxPairDelta(e, s, &info.f[0]);
      readProxPairSpeedDelta(e, s, &info.f[2]);
      info.b = (s == e->w0C) ? (e->b8) : (e->b10);
      info.w = (s == e->w0C) ? (e->w14) : (e->w0C);
    }
    else
    {
      info.f[0] = zero; info.f[1] = zero; info.f[2] = zero; info.f[3] = zero;
      info.b = 0; info.w = 0;
    }
    if ((*((u8 *) info.e)) != 0)
    {
      if ((cnt.a > 0) && (considerDriverTargetCandidate(arg0, &info) != 0))
      {
        cnt.a--;
      }
    }
    else
    {
      if ((cnt.c > 0) && (fn_80197FE4(arg0, &info) != 0))
      {
        cnt.c--;
      }
      if ((cnt.b > 0) && (considerMovingTruckTarget(arg0, &info) != 0))
      {
        cnt.b--;
      }
    }
  }
}
#pragma pop
/* Returns 1 when the racer registered at slotIndex is missing or inactive
 * (+0x2A4 clear) -- i.e. the slot has no live racer; 0 when one is active. */
/* Return 1 when the driver slot slotIndex holds no racer or an inactive one (live flag +0x2A4 clear), 0 when a live racer is registered. */ int isRacerSlotInactive(int slotIndex) {
    void *racer = gAIDriverTable[slotIndex];
    int isInactive = 1;
    if (!racer)
        goto done;
    if (*((u8 *)racer + 0x2A4) == 0)
        goto done;
    isInactive = 0;
done:
    return isInactive;
}

extern float gLevelMin, lbl_80562170, lbl_80562194, lbl_8055A488;
#pragma scheduling on
/* Consider a sensed candidate for an AI driver's two best-target slots. A candidate
   is eligible when the driver state value (+0x270) exceeds xLimit, |candidateY| is
   within base*(1+coefficient), and driveFlags bit 0 is clear. Positive candidateY
   competes for the "ahead" slot at +0xA0 (lowest score wins); negative for the
   "behind" slot at +0x78 (highest score wins). The winner's 7-word record is copied
   in, its valid flag set, y/z/id saved at +0xCC..+0xDC, and a per-sign count bumped. */
/* Consider a sensed candidate for an AI driver's best ahead/behind target slots; copy the winner's 7-word record and bump its per-sign count. */ int considerDriverTargetCandidate(void *driver, void *candidate) {
    float minStateValue;
    float stateValue;
    float candidateZ;
    float candidateY;
    float coefficient;
    float base;
    float absoluteY;
    float threshold;
    float score;
    unsigned int word6;
    unsigned int byte5;
    unsigned int word4, word3, word2, word1, word0;
    unsigned int candidateId;
    int updated;
    int stateOk;
    int withinRange;
    int driveFlags;

    stateValue = *(float *)((char *)driver + 0x270);
    updated = 0;
    minStateValue = lbl_80562170;
    candidateZ = *(float *)((char *)candidate + 8);
    candidateY = *(float *)((char *)candidate + 4);
    stateOk = stateValue > minStateValue;
    coefficient = lbl_80562194;
    base = lbl_8055A488;
    absoluteY = (float)__fabs((double)candidateY);
    threshold = base + coefficient * base;
    withinRange = absoluteY < threshold;
    driveFlags = *(unsigned int *)((char *)driver + 0x2D0);

    if ((driveFlags & 1) == 0 && stateOk != 0 && withinRange != 0) {
        if (candidateY > gLevelMin) {
            score = *(float *)((char *)driver + 0x278) + candidateY;
            if (score < *(float *)((char *)driver + 0xBC)) {
                word0 = *(unsigned int *)((char *)candidate + 0);
                word1 = *(unsigned int *)((char *)candidate + 4);
                word2 = *(unsigned int *)((char *)candidate + 8);
                word3 = *(unsigned int *)((char *)candidate + 0xC);
                word4 = *(unsigned int *)((char *)candidate + 0x10);
                byte5 = *(unsigned char *)((char *)candidate + 0x14);
                word6 = *(unsigned int *)((char *)candidate + 0x18);
                *(float *)((char *)driver + 0xBC) = score;
                *(unsigned int *)((char *)driver + 0xA0) = word0;
                *(unsigned int *)((char *)driver + 0xA4) = word1;
                *(unsigned int *)((char *)driver + 0xA8) = word2;
                *(unsigned int *)((char *)driver + 0xAC) = word3;
                *(unsigned int *)((char *)driver + 0xB0) = word4;
                *(unsigned char *)((char *)driver + 0xB4) = byte5;
                *(unsigned int *)((char *)driver + 0xB8) = word6;
                *(unsigned char *)((char *)driver + 0x9C) = 1;
                updated = 1;
            }
        } else {
            score = *(float *)((char *)driver + 0x278) + candidateY;
            if (score > *(float *)((char *)driver + 0x94)) {
                word6 = *(unsigned int *)((char *)candidate + 0);
                byte5 = *(unsigned int *)((char *)candidate + 4);
                word4 = *(unsigned int *)((char *)candidate + 8);
                word3 = *(unsigned int *)((char *)candidate + 0xC);
                word2 = *(unsigned int *)((char *)candidate + 0x10);
                word1 = *(unsigned char *)((char *)candidate + 0x14);
                word0 = *(unsigned int *)((char *)candidate + 0x18);
                *(float *)((char *)driver + 0x94) = score;
                *(unsigned int *)((char *)driver + 0x78) = word6;
                *(unsigned int *)((char *)driver + 0x7C) = byte5;
                *(unsigned int *)((char *)driver + 0x80) = word4;
                *(unsigned int *)((char *)driver + 0x84) = word3;
                *(unsigned int *)((char *)driver + 0x88) = word2;
                *(unsigned char *)((char *)driver + 0x8C) = word1;
                *(unsigned int *)((char *)driver + 0x90) = word0;
                *(unsigned char *)((char *)driver + 0x74) = 1;
                updated = 1;
            }
        }
    }
    if (updated) {
        candidateId = *(unsigned int *)((char *)candidate + 0x18);
        *(float *)((char *)driver + 0xCC) = candidateY;
        *(float *)((char *)driver + 0xD8) = candidateZ;
        *(unsigned int *)((char *)driver + 0xDC) = candidateId;
    }
    if (candidateY > gLevelMin)
        ++*(int *)((char *)driver + 0xC0);
    else
        ++*(int *)((char *)driver + 0x98);
    return 0;
}
/* Advance the ease factor at +0x25C by sAIEaseStep and lerp the 2D output point toward driver+0x48/0x4C plus (driver+0x58/0x5C * speed at +0x264), unless disabled (+0x260) or mode == 1 (+0x268). */
void easeAIDriverOutputPoint(void *driver, void *out) {
    extern float sAIEaseStep;
    float target[2];
    double lerped64;
    float lerped[2];
    float factor;
    float speed;
    float oldX;
    float oldY;
    float lerpedY;
    float lerpedX;
    float *outPt;
    char *drv;
    outPt = (float *)out;
    drv = (char *)driver;
    if (*(int *)(drv + 0x260) == 0) return;
    if (*(int *)(drv + 0x268) == 1) return;
    speed = *(float *)(drv + 0x264);
    factor = *(float *)(drv + 0x25C) + sAIEaseStep;
    *(float *)(drv + 0x25C) = factor;
    target[0] = *(float *)(drv + 0x48) + (*(float *)(drv + 0x58) * speed);
    oldX = outPt[0];
    target[1] = *(float *)(drv + 0x4C) + (*(float *)(drv + 0x5C) * speed);
    oldY = outPt[1];
    lerpedY = oldY + (factor * (target[1] - oldY));
    lerpedX = oldX + (factor * (target[0] - oldX));
    lerped[1] = lerpedY;
    lerped[0] = lerpedX;
    lerped64 = *(double *)lerped;
    outPt[0] = *(float *)&lerped64;
    outPt[1] = *((float *)&lerped64 + 1);
}

extern int getAutomationFlag5C(int);
extern int fn_8015FBCC(void *, float *, int, int, float, float);
extern float computeSteeringDot(float *, float *, void *);
typedef struct { float x, y; } Vec2_801973FC;
extern float sTuning444, lbl_8056222C, lbl_80562268, lbl_8056226C;
#pragma processor 750
/* Steer the output 2D vector from the object's XY direction when its speed exceeds the entry threshold: normalize, project, blend and set state flags. */
void steerAIDriverOutputVector(void *state, float *out) {
    #define driverSpeed (*(float *)((char *)state + 0x270))
    #define driverSetting (*(int *)((char *)state + 0x290))
    #define driverObject (*(void **)((char *)state + 0x294))
    #define driverAdjustment (*(float *)((char *)state + 0x26C))
    #define driverCurrent (*(float *)((char *)state + 0x1F8))
    #define driverDot (*(float *)((char *)state + 0x20C))
    #define driverFlags (*(int *)((char *)state + 0x2D0))
    #define SPEED_ENTRY_THRESHOLD (40.0f / 9.0f)
    #define FLAG_SPEED_THRESHOLD 40.0f
    float projected[2];
    float dir[2];
    float norm;
    float minLength;
    float scale;
    float adjusted;
    float upper;
    float lower;
    float diff;
    float weight;
    float factor;
    int settingIndex;
    void *obj;

    /* Steer the output 2D vector from the object's XY direction once speed passes
     * the entry threshold: normalize, project onto the driver's path, blend in the
     * projected direction and set the steering/active state flags. */
    if (driverSpeed > SPEED_ENTRY_THRESHOLD) {
        settingIndex = getAutomationFlag5C(driverSetting);
        obj = driverObject;
        dir[0] = *(float *)((char *)obj + 0x70);
        dir[1] = *(float *)((char *)obj + 0x78);
        norm = (float)mslSqrt(dir[0] * dir[0] + dir[1] * dir[1]);
        minLength = lbl_80562148;
        if (minLength > norm) {
            minLength = lbl_80562148;
        } else {
            minLength = norm;
        }
        scale = gLevelMax / minLength;
        dir[0] = dir[0] * scale;
        dir[1] = dir[1] * scale;
        if (((int (*)(void *, float *, int, int))fn_8015FBCC)(driverObject, projected, 0, settingIndex)) {
            adjusted = driverAdjustment;
            upper = lbl_8056226C + driverCurrent;
            lower = adjusted - lbl_80562268;
            adjusted = adjusted < upper ? adjusted : upper;
            adjusted = adjusted > lower ? adjusted : lower;
            driverCurrent = adjusted;
            driverDot = computeSteeringDot(dir, projected, out);
            {
                out[0] = projected[0];
                out[1] = projected[1];
                if (driverSpeed > FLAG_SPEED_THRESHOLD) {
                    driverFlags |= 0x40;
                }
                driverFlags |= 0x800;
            }
        } else {
            diff = driverAdjustment - driverCurrent;
            if (diff < lbl_80562268) {
                weight = gLevelMax - diff / lbl_80562268;
                factor = driverDot * weight;
                out[0] = out[0] + dir[0] * factor;
                out[1] = out[1] + dir[1] * factor;
            }
        }
    }
    #undef driverSpeed
    #undef driverSetting
    #undef driverObject
    #undef driverAdjustment
    #undef driverCurrent
    #undef driverDot
    #undef driverFlags
    #undef SPEED_ENTRY_THRESHOLD
    #undef FLAG_SPEED_THRESHOLD
}

static inline void sub_801973FC(Vec2_801973FC *out, float *a, float *b) {
    out->x = a[0] - b[0];
    out->y = a[1] - b[1];
}
static inline float dot_801973FC(float *a, Vec2_801973FC *b) {
    return a[0] * b->x + a[1] * b->y;
}
/* Returns dir . (projected - current): the 2D dot product of a steering direction with the offset of the projected point from the current output vector. */
float computeSteeringDot(float * __restrict dir, float * __restrict projected, void * __restrict current) {
    volatile float d[2];
    float dotY;
    float dotX;
    float offsetY;
    float offsetX;
    float dirY;
    float dirX;
    offsetX = projected[0] - ((float *)current)[0];
    offsetY = projected[1] - ((float *)current)[1];
    dirX = dir[0];
    dirY = dir[1];
    dotX = dirX * offsetX;
    d[0] = offsetX;
    dotY = dirY * offsetY;
    d[1] = offsetY;
    return dotX + dotY;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern float lbl_80562270,lbl_80562274,lbl_80562278;
extern void handleSlotCountOverflow(void *);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
void fn_8019743C(AIDriver *o, void *arg1) {
    float *out = (float *)arg1;
    float diff = 0.0f, scale, limit, f, t, v;
    AISideData *side;
    int decay = 1, active = 0, fw, sw, md;
    if (o->secondarySide.active || o->primarySide.active) active = 1;
    if (active) {
        unsigned char temp;
        handleSlotCountOverflow(o);
        temp = o->primarySide.active;
        if (temp) {
            {
                float a = o->primarySide.data.vel;
                float m = 0.5f * a;
                float pos = o->primarySide.data.pos + m;
                float margin = 0.61f + lbl_8055A488;
                float pp = o->baseHeight + pos;
                limit = margin + pp;
            }
            f = o->leftBound;
            f = f > limit ? f : limit;
            o->leftBound = f;
        }
        if (o->secondarySide.active) {
            {
                float a = o->secondarySide.data.vel;
                float m = 0.5f * a;
                float pos = o->secondarySide.data.pos + m;
                float pp = o->baseHeight + pos;
                float margin = 0.61f + lbl_8055A488;
                limit = pp - margin;
            }
            f = o->rightBound;
            f = f < limit ? f : limit;
            o->rightBound = f;
        }
        t = o->avoidDelta;
        if (t > 0.0f) {
            limit = o->baseHeight + t;
            f = o->leftBound;
            f = f > limit ? f : limit;
            o->leftBound = f;
        } else if (t < 0.0f) {
            limit = o->baseHeight + t;
            f = o->rightBound;
            f = f < limit ? f : limit;
            o->rightBound = f;
        }
        side = 0;
        fw = 0;
        scale = 2.0f;
        if (o->rightBound < o->leftBound) {
            if (o->primarySide.active && o->secondarySide.active) {
                int a, b;
                fw = o->primarySide.data.carId;
                a = (unsigned char)releaseCarFromDriverSlot(o, o->secondarySide.data.carId);
                b = (unsigned char)releaseCarFromDriverSlot(o, fw);
                sw = (b << 1) | a;
                if (sw && sw != 3) {
                    sw = (sw >> 1) & 1;
                    if (sw) side = &o->secondarySide.data;
                    else side = &o->primarySide.data;
                    fw = side->carId;
                    md = ((int (*)(void *, int))getSlotDriverMode)(o, fw);
                    fw = ((int (*)(void *, int, int))assignCarToDriverSlot)(o, fw, md) == 0;
                } else {
                    if ((sw & 2) && ((int (*)(void *, int))getSlotDriverMode)(o, o->primarySide.data.carId)) {
                        sw = 1;
                        md = 1;
                    } else if ((sw & 1) && ((int (*)(void *, int))getSlotDriverMode)(o, o->secondarySide.data.carId)) {
                        sw = 0;
                        md = 1;
                    } else {
                        sw = 1;
                        md = 0;
                    }
                    if (sw) side = &o->secondarySide.data;
                    else side = &o->primarySide.data;
                    fw = ((int (*)(void *, int, int))assignCarToDriverSlot)(o, side->carId, md) == 0;
                }
            } else {
                sw = !o->primarySide.active;
                if (o->primarySide.active) side = &o->primarySide.data;
                else side = &o->secondarySide.data;
                fw = ((int (*)(void *, int, int))assignCarToDriverSlot)(o, side->carId, 1) == 0;
            }
            if (sw) o->rightBound = o->leftBound;
            else o->leftBound = o->rightBound;
        } else {
            if (o->primarySide.active && (unsigned char)releaseCarFromDriverSlot(o, o->primarySide.data.carId)) scale *= 2.0f;
            if (o->secondarySide.active && (unsigned char)releaseCarFromDriverSlot(o, o->secondarySide.data.carId)) scale *= 2.0f;
        }
        if (fw) {
            t = side->dist;
            if (o->unk2FD || t < 0.61f) o->flags |= 0x40;
        }
        t = o->baseHeight + 0.5f * o->heightRate;
        f = o->leftBound;
        if (t < f) diff = f - t;
        else {
            f = o->rightBound;
            if (t > f) diff = f - t;
        }
        if ((float)__fabs(diff) > 0.01f) {
            if (isRacerSlotInactive(o->sideCarId)) {
                o->flags |= 0x40;
                out[2] -= 2.2222223f;
            }
            o->avoidOffset = o->baseHeight + diff;
            o->avoidDelta = 0.0f;
            t = (float)__fabs(diff) / 0.61f;
            f = 1.0f;
            f = f < t ? f : t;
            f = f > 0.0f ? f : 0.0f;
            v = o->avoidBlend;
            if (v < f) {
                t = 1.0f - 0.01f * scale;
                o->avoidBlend = f + t * t * (v - f);
            } else {
                o->avoidBlend = f + lbl_80562270 * (v - f);
            }
            decay = 0;
        } else o->avoidDelta = 0.0f;
    } else o->avoidDelta = 0.0f;
    if (o->avoidBlend > 0.05f) {
        volatile int blending = (o->currentTime - o->crossStartTime) < 1.5f;
        float ef = o->avoidOffset;
        float xx = o->originX + o->rightDirX * ef;
        o->steeringOverride = 1;
        {
            float yy = o->originY + o->rightDirY * ef;
            float ee = o->avoidBlend;
            float o0 = out[0];
            float o1 = out[1];
            float n1 = o1 + ee * (yy - o1);
            float n0 = o0 + ee * (xx - o0);
            float buf[2];
            double dd;
            volatile float va0, va1, vb0, vb1;
            va0 = xx; va1 = yy; vb0 = xx; vb1 = yy;
            buf[0] = n0; buf[1] = n1;
            dd = *(double *)buf;
            out[0] = ((float *)&dd)[0];
            out[1] = ((float *)&dd)[1];
        }
    }
    if (decay) o->avoidBlend *= 0.972196f;
}
#pragma pop

#pragma processor reset
int considerMovingTruckTarget(void *driver, void *candidate) {
    /* Consider a sensed proximity candidate as a moving-truck target for this
     * driver: gate the candidate's raw lateral offset (candidate word4, sign
     * flipped) against two thresholds -- a weak candidate only passes when it
     * is the driver's currently recorded target (+0x114) -- then predict the
     * truck's future lateral offset and, when its magnitude clamped by the
     * candidate's Y stays under the limit, record the hit via
     * recordTruckTargetHit and return 1. Returns 0 when rejected/filtered out. */
    int candidateId;
    int recorded = 0;
    int valid;
    int allow;
    double absolute;
    float offset;
    float distance;
    float bound;
    float limit;
    /* Shared tuning constants: sTuning444 = 4.44444f, lbl_80562170 = 2.22222f,
       lbl_80562184 = 5.0f (also used as TILT_SCALE elsewhere in this file). */
    extern float sTuning444, lbl_80562170, lbl_80562184;
    extern float predictTruckFutureX(void *);
    extern double __fabs(double);
    extern void recordTruckTargetHit(void *, int, float, float, float);

    if (*(int *)((char *)driver + 0x2D0) & 2) return 0;
    allow = 1;
    offset = -*(float *)((char *)candidate + 0x10);
    candidateId = *(int *)((char *)candidate + 0x18);
    if (!(offset > sTuning444)) {
        valid = 0;
        if (candidateId == *(int *)((char *)driver + 0x114) && offset > lbl_80562170)
            valid = 1;
        if (!valid) allow = 0;
    }
    if (allow && candidateId != *(int *)((char *)driver + 0x2C4)) {
        offset = predictTruckFutureX(candidate);
        absolute = __fabs((double)offset);
        bound = *(float *)((char *)driver + 0x278) + *(float *)((char *)candidate + 4);
        distance = (float)absolute;
        limit = lbl_80562184 + *(float *)((char *)driver + 0x274);
        distance = distance < bound ? distance : bound;
        if (distance < limit) {
            recordTruckTargetHit(driver, candidateId, *(float *)((char *)(*(void **)candidate) + 4), offset,
                *(float *)((char *)candidate + 0x10));
            recorded = 1;
        }
    }
    return recorded;
}

typedef struct Obj Obj;
extern void *getRegisteredObject(int);
extern Obj *getDeitySlotThunk(int);
extern float lbl_80562194;
#pragma scheduling invalid_target
#pragma cplusplus on
/* Record a hit on this driver's truck target: bump the hit counter and, when the
 * hit is newer than the one recorded (or the first one), resolve the target's
 * position through getRegisteredObject/getDeitySlotThunk and, if the target
 * transform comes back, store the target id, the predicted and raw lateral
 * offsets, the ramp height (baseHeight + heightRate * hitTime) and the 1.1-scaled
 * position projected onto the transform's x/y axes. */
extern "C" void recordTruckTargetHit(void *driverObject, int targetId, float hitTime, float predictedOffset, float rawOffset) {
    class VObj {
    public:
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void *call();
    };
    AIDriver *driver = (AIDriver *)driverObject;
    float objectPos[2];
    float heightRate;
    float heightRise;
    float axisY;
    float axisX;
    float termY;
    float scale;
    float termX;
    float height;
    float projected;
    float output;
    int update;
    void *object;
    void *transform;
    driver->targetHitCount += 1;
    update = 1;
    if (driver->hasTargetHit != 0)
        update = driver->targetHitTime > hitTime;
    if (update) {
        driver->targetHitTime = hitTime;
        object = getRegisteredObject(targetId);
        objectPos[0] = *(float *)((char *)object + 0x88);
        objectPos[1] = *(float *)((char *)object + 0x90);
        object = getDeitySlotThunk(targetId);
        transform = ((VObj *)object)->call();
        if (transform) {
            float pos0, pos1;
            driver->hasTargetHit = 1;
            heightRate = driver->heightRate;
            heightRise = heightRate * hitTime;
            pos1 = objectPos[1];
            axisY = *(float *)((char *)transform + 0x3C);
            axisX = *(float *)((char *)transform + 0x38);
            pos0 = objectPos[0];
            termY = axisY * pos1;
            termX = axisX * pos0;
            height = driver->baseHeight + heightRise;
            projected = termX + termY;
            driver->targetHitOffset = predictedOffset;
            driver->targetHitId = targetId;
            scale = 1.1f;
            output = scale * projected;
            driver->targetHitHeight = height;
            driver->targetHitArg2 = rawOffset;
            driver->targetHitOutput = output;
        }
    }
}
#pragma cplusplus reset
#pragma scheduling on
extern float lbl_8055A48C, lbl_80562194, lbl_8056227C, lbl_80562280, gLevelMax, gLevelMin, sClampMinusOne, lbl_8056215C, lbl_80562284, lbl_80562288, lbl_80562268, lbl_80562274, lbl_8056228C;
extern void incrementSlotDriverCounter(void *, int);
extern int assignCarToDriverSlot(void *, int, signed char);
#pragma cplusplus on
void fn_80197BD0(AIDriver *o, AIDriverControlOut *out)
{
  float f31 = lbl_8055A488;
  float f30 = 1.1f * lbl_8055A48C;
  int done = 1;

  if (o->hasTargetHit)
  {
    if ((o->targetHitTime < 4.0f) || (o->targetHitCount > 1))
    {
      int i;
      AIDriver *other;
      int special;
      int cmp;
      float diff;
      float curX;
      float lerpWidth;
      float temp;
      float absDiff;
      float limit;

      incrementSlotDriverCounter(o, o->targetHitId);
      i = o->targetHitId;
      other = (AIDriver *)gAIDriverTable[i];
      lerpWidth = f31 + (((float) __fabs((double) o->targetHitOutput)) * (f30 - f31));
      special = other && (o->carIndex == other->targetHitId);
      curX = o->targetHitOffset;
      temp = o->targetHitHeight;
      diff = curX - temp;
      cmp = ((float) __fabs((double) curX)) > (o->trackHalfWidth - (0.6f * (lbl_8055A488 + lerpWidth)));
      if (cmp)
      {
        float s2;
        float s1;
        s1 = curX;
        s2 = diff;
        if ((((*((int *) (&s1))) & ((int) 0x80000000U)) != ((*((int *) (&s2))) & ((int) 0x80000000U))) && (!special))
        {
          diff = (curX > 0.0f) ? 1.0f : -1.0f;
        }
      }
      if (((o->targetHitId != o->prevTargetHitId) || (o->targetHitTime > 1.1f)) != 0)
      {
        o->targetHitSign = diff;
      }
      absDiff = (float) __fabs((double) diff);
      limit = 0.915f + (0.5f * (lerpWidth + lbl_8055A488));
      if (absDiff < limit)
      {
        float d54;
        float sign;
        float targetX;
        float t;
        float baseX;
        float u;
        float curBlend;

        if ((o->secondarySide.active || o->primarySide.active) != 0)
        {
          float s3 = diff;
          float s4 = o->sideBias;
          if (((*((int *) (&s4))) & ((int) 0x80000000U)) != ((*((int *) (&s3))) & ((int) 0x80000000U)))
          {
            assignCarToDriverSlot(o, o->sideCarId, 0);
          }
        }
        d54 = o->lookaheadTime;
        sign = (o->targetHitSign > 0.0f) ? 1.0f : -1.0f;
        targetX = o->targetHitOffset - (limit * sign);
        t = (d54 - gLevelMin) / (o->targetHitTime - gLevelMin);
        baseX = o->baseHeight;
        t = (gLevelMax < t) ? gLevelMax : t;
        t = (t > gLevelMin) ? t : gLevelMin;
        o->targetHitDist = baseX + (t * (targetX - baseX));
        u = (o->targetHitTime - 4.0f) / -3.3f;
        u = (1.0f < u) ? 1.0f : u;
        u = (u > 0.0f) ? u : 0.0f;
        curBlend = o->targetHitBlend;
        o->targetHitBlend = curBlend + (0.5f * ((gLevelMin + (u * gLevelMax)) - curBlend));
        if (!((int (*)(void *, int)) getSlotDriverHitFlag)(o, o->targetHitId))
        {
          float z = out->speedOrThrottle;
          float b;
          float targetZ;
          targetZ = o->speed + o->targetHitArg2;
          b = o->targetHitBlend;
          out->speedOrThrottle = z + (b * ((targetZ + ((0.9f / o->targetHitCount) * (z - targetZ))) - z));
        }
        done = 0;
      }
    }
  }
  else
  {
    o->targetHitId = -1;
    o->prevTargetHitId = -1;
  }

  {
    float blend = o->targetHitBlend;
    if (blend > 0.05f)
    {
      union V2 { float f[2]; double d; };
      union V2 t;
      union V2 q;
      union V2 r;
      union V2 *v;
      float dist = o->targetHitDist;
      float ty;
      float tx;
      o->steeringOverride = 1;
      tx = o->originX + (o->rightDirX * dist);
      ty = o->originY + (o->rightDirY * dist);
      t.f[1] = ty;
      t.f[0] = tx;
      v = (union V2 *) out;
      {
        float vx = v->f[0];
        float vy = v->f[1];
        float ry = vy + (blend * (t.f[1] - vy));
        float rx = vx + (blend * (t.f[0] - vx));
        r.f[0] = rx;
        r.f[1] = ry;
      }
      q.d = r.d;
      out->targetX = q.f[0];
      out->targetY = q.f[1];
    }
  }

  if (done)
  {
    o->targetHitBlend *= 0.972196f;
  }
}
#pragma cplusplus reset
extern float lbl_80562184, lbl_80562290, lbl_80562294;
extern float lbl_8055A48C;
extern void setAiCarSteerTarget(void *, void *, float, float);
#pragma scheduling on
int fn_80197FE4(void * __restrict arg0, void * __restrict arg1)
{
  int special;
  int mode;
  int between;
  int x_ok;
  int in_range;
  int allowed;
  void *entry;
  int result = 0;
  int angle_ok;
  float z_limit;
  float upper;
  float speed;
  float projected_x;
  float projected_z;
  float lower;
  extern float lbl_8055A48C;
  extern float lbl_8055A488;
  extern float lbl_80562184;
  extern float lbl_8056215C;
  extern float gLevelMax;
  extern float lbl_80562290;
  extern float lbl_80562294;
  extern void *gAIDriverTable[];
  if (!((*((int *) (((char *) arg0) + 0x2D0))) & 4))
  {
    special = 1;
    z_limit = lbl_80562290 * lbl_8055A488;
    upper = lbl_8055A48C + (lbl_80562184 * lbl_8055A48C);
    mode = *((int *) (((char *) arg0) + 0x268));
    if ((mode != 0) && (mode != 3))
    {
      special = 0;
    }
    if (special)
    {
      speed = lbl_8056215C;
    }
    else
    {
      speed = gLevelMax;
    }
    *((float *) (((char *) arg0) + 0x134)) = speed;
    projected_x = speed * (*((float *) (((char *) arg1) + 0x10)));
    projected_x += *((float *) (((char *) arg1) + 8));
    projected_z = speed * (*((float *) (((char *) arg1) + 0x0C)));
    projected_z = projected_z + (*((float *) (((char *) arg1) + 4)));
    x_ok = (*((float *) (((char *) arg1) + 8))) > (lbl_8056215C * lbl_8055A48C);
    in_range = 0;
    between = 0;
    if (projected_x < upper)
    {
      lower = lbl_80562294 * lbl_8055A48C;
      if (projected_x > lower)
      {
        between = 1;
      }
    }
    if (between && x_ok)
    {
      in_range = 1;
    }
    angle_ok = ((float) __fabs((double) projected_z)) < z_limit;
    entry = gAIDriverTable[*((int *) (((char *) arg1) + 0x18))];
    allowed = 1;
    if (entry && (*(((unsigned char *) entry) + 0x2A5)))
    {
      allowed = 0;
    }
    if ((allowed && in_range) && angle_ok)
    {
      setAiCarSteerTarget(arg0, arg1, *((float *) (((char *) arg1) + 8)), projected_x);
      result = 1;
    }
  }
  return result;
}
#pragma push
#pragma scheduling gekko
/* Record a moving truck's steer target on an AI driver: skip when a target is
   already active and the new targetX (+0x124) is larger, otherwise latch the
   target fields (+0x11C..+0x138) and an end time blended from the driver's
   speed (+0x270), the target's time (+0x10) and the constant 0.888889. */
void setAiCarSteerTarget(void * __restrict driver, void * __restrict target, float targetX, float projectedX) {
    int should_update = 1;
    float target_time;
    float end_time;
    float weight;
    int target_index; /* dead load, but the match needs it live */

    if (*((u8 *)driver + 0x11C) != 0 && targetX > *((float *)((char *)driver + 0x124))) {
        should_update = 0;
    }
    if (should_update == 0) {
        return;
    }
    target_time = *((float *)((char *)target + 0x10));
    weight = *((volatile float *)((char *)target + 4));
    target_index = *((int *)((char *)target + 0x18));
    end_time = (*(float *)((char *)driver + 0x270) + target_time) - *((volatile float *)&lbl_805621E4);

    *((u8 *)driver + 0x11C) = 1;
    *((float *)((char *)driver + 0x128)) = projectedX;
    *((float *)((char *)driver + 0x124)) = targetX;
    *((float *)((char *)driver + 0x12C)) = weight;
    *((float *)((char *)driver + 0x130)) = end_time;
    *((int *)((char *)driver + 0x138)) = *((int *)((char *)target + 0x18));
}
#pragma pop
extern float lbl_80562298, lbl_8056229C, lbl_805622A0, lbl_805622A4, lbl_8056227C, lbl_8056221C;
#pragma push
#pragma opt_common_subs off
void fn_801981A0(void *arg0, void *arg1) {
    AIDriver *o = (AIDriver *)arg0;
    AIDriverControlOut *p = (AIDriverControlOut *)arg1;
    float temp_f3, c;
    float var_f4, var_f5, temp_f6, temp_f7, temp_f2, temp_f0, temp_f0_2, temp_f0_3;
    float var_f0, var_f1, temp_f3b, temp_f3c, one;
    int temp_r5, var_r0, var_r4;

    temp_r5 = o->followCooldown;
    if (temp_r5 > 0) {
        o->followCooldown = temp_r5 - 1;
    }
    if (o->followActive != 0) {
        if (o->followCarId != o->prevFollowCarId) {
            o->followRand = randFloatInRange(3, lbl_8055E55C, lbl_8055E560);
            o->prevFollowCarId = o->followCarId;
        }
        var_r4 = 1;
        c = lbl_8055A48C;
        {
            float scaled = lbl_80562298 * o->followRangeScale;
            temp_f6 = c + (scaled * c);
        }
        if (o->hasTargetHit != 0 && o->targetHitId == o->followCarId) {
            var_r4 = 0;
        }
        if (o->followCarId != o->ignoreCarId && var_r4 != 0 &&
            (float)__fabs(o->followLateral) < lbl_8055E570 * lbl_8055A488) {
            var_f4 = gLevelMax;
            temp_f7 = p->speedOrThrottle;
            temp_f3 = o->followTargetX;
            temp_f0 = (o->followDist - c) / (temp_f6 - c);
            var_f4 = (var_f4 < temp_f0) ? var_f4 : temp_f0;
            var_f4 = (var_f4 > gLevelMin) ? var_f4 : gLevelMin;
            var_f5 = gLevelMax;
            temp_f3c = temp_f3 + var_f4 * (temp_f7 - temp_f3);
            p->speedOrThrottle = temp_f3c;
            o->followBlendX = temp_f3c;
            temp_f0_2 = (o->followDist - c) / (temp_f6 - c);
            temp_f2 = o->followTargetY;
            temp_f3b = p->steerOrTarget;
            var_f5 = (var_f5 < temp_f0_2) ? var_f5 : temp_f0_2;
            var_f5 = (var_f5 > gLevelMin) ? var_f5 : gLevelMin;
            p->steerOrTarget = temp_f2 + var_f5 * (temp_f3b - temp_f2);
            if (o->secondarySide.active != 0) {
                o->followCooldown = 0x1E;
            }
            if (o->followCooldown == 0 && o->aiMode != 3) {
                {
                    float base = lbl_8056227C * lbl_8055A488;
                    var_f4 = base * lbl_8055E564;
                }
                var_f5 = lbl_8056217C - gLevelMax;
                temp_f0_3 = (var_f5 * ((temp_f7 - o->followTargetX) - lbl_8056229C)) / lbl_805622A0;
                var_f5 = (var_f5 < temp_f0_3) ? var_f5 : temp_f0_3;
                var_f5 = (var_f5 > gLevelMin) ? var_f5 : gLevelMin;
                var_f5 = gLevelMax + var_f5;
                var_r0 = 0;
                if (o->followTimer < gLevelMin || o->currentTime > o->followTimer) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    one = sClampMinusOne;
                    o->followTimer = one;
                    var_f1 = (o->laneSide == 1) ? one : gLevelMax;
                    var_f0 = ((o->followLateral - (lbl_8056221C * (lbl_80562174 * var_f1))) > gLevelMin) ? gLevelMax : sClampMinusOne;
                    var_f0 = -var_f0;
                    var_f1 = o->followBias + ((lbl_805622A4 * var_f5) * var_f0);
                    var_f1 = (var_f4 < var_f1) ? var_f4 : var_f1;
                    temp_f0_3 = -var_f4;
                    var_f1 = (var_f1 > temp_f0_3) ? var_f1 : temp_f0_3;
                    o->followBias = var_f1;
                }
            }
        }
    }
    o->followFlag = 0;
}
#pragma pop
/* If the combined side counts exceed AIDriver.maxSlotCount (+0x2F4), pick the side
   by laneSide (+0x18) and reset that racer slot's throttle hold. */
void handleSlotCountOverflow(void *arg0) {
    AIDriver *driver = (AIDriver *)arg0;
    int isLanePrimary;
    int primaryCarId;
    int secondaryCarId;
    unsigned char primaryActive, secondaryActive;
    volatile unsigned char *primaryFlag = &driver->primarySide.active;
    volatile unsigned char *secondaryFlag = &driver->secondarySide.active;
    secondaryActive = *secondaryFlag;
    primaryActive = *primaryFlag;
    if ((int)(primaryActive + secondaryActive + 1) > (int)driver->maxSlotCount) {
        isLanePrimary = driver->laneSide == 0;
        if ((isLanePrimary != 0) && ((int)primaryActive != 0)) {
            if ((int)*primaryFlag != 0) primaryCarId = driver->primarySide.data.carId;
            else primaryCarId = -1;
            ((void (*)(void *, int))resetSlotThrottleHold)(arg0, primaryCarId);
            return;
        }
        if ((isLanePrimary == 0) && ((int)secondaryActive != 0)) {
            if ((int)*secondaryFlag != 0) secondaryCarId = driver->secondarySide.data.carId;
            else secondaryCarId = -1;
            ((void (*)(void *, int))resetSlotThrottleHold)(arg0, secondaryCarId);
        }
    }
}

extern float lbl_805621A0, lbl_80562268, lbl_80562274;
extern float lbl_805622A8, lbl_805622AC, lbl_805622B0, lbl_805622B4, lbl_805622B8, lbl_805622BC, lbl_805622C4, lbl_805622C8;
extern void resetCarStateRecordField8(void *);
extern void setTruckFloat25EC(void *, float);
extern char s_floatEpsilon[];
extern float lbl_805622B4, lbl_805622C0, lbl_805622C4, lbl_805622C8;
extern void PSVECCrossProduct(void *, void *, void *);
extern float PSVECMag(const void *);
extern void getGroundHeightAndNormal(float *, float, float);
extern int getAutomationByte5E(int), getAutomationEntryByte5F(int), getAutomationEntryByte60(int), isRacerProgressBelowThreshold(int);
extern int getOrbitTuningFlag(void), throttleExceedsTurboThreshold(float);
void fn_80198530(AIDriver *o)
{
  float throttle;
  float brake;
  int gearDir;
  float pushImpulse[3];
  float normalVec[3];
  float dirVec[3];
  float crossVec[3];
  float vec18[2];
  int c4;
  int c0;
  float f30;
  float f31;
  float f29;
  throttle = gLevelMax;
  brake = gLevelMin;
  c4 = o->input28 < brake;
  if (c4)
  {
    c0 = o->input24 < sClampMinusOne;
  }
  else
  {
    c0 = o->input24 > throttle;
  }
  if (c0)
  {
    float f2 = gLevelMin;
    float f4 = gLevelMax;
    float f3 = (f4 * o->vec40) + ((-f2) * o->vec44);
    vec18[0] = f2;
    vec18[1] = f4;
    if (c4)
    {
      float t = (((float) __fabs(brake)) - f2) / lbl_80562274;
      f4 = f4 < t ? f4 : t;
      f4 = f4 > gLevelMin ? f4 : gLevelMin;
      f30 = gLevelMax;
      throttle = f30 + (f4 * sClampMinusOne);
      {
        float t2 = (f3 + (lbl_80562268 * o->vehicle->speed128)) / o->scale24C;
        f30 = f30 < t2 ? f30 : t2;
        f30 = f30 > sClampMinusOne ? f30 : sClampMinusOne;
      }
    }
    else
    {
      f30 = f3 / o->scale24C;
    }
  }
  else
  {
    float t = o->input20;
    f30 = gLevelMax;
    f30 = f30 < t ? f30 : t;
    f30 = f30 > sClampMinusOne ? f30 : sClampMinusOne;
    o->unk1D4 = o->currentTime;
    if (o->baseHeight > gLevelMin)
    {
      o->timer1E0 = lbl_805621A0;
    }
    o->flags |= 0x800;
  }
  applyAIDriverOrbitScaling(o);
  if (gLevelMin != o->followBlendX)
  {
    float v = o->input28;
    v = v < o->followBlendX ? v : o->followBlendX;
    o->input28 = v;
  }
  gearDir = 1;
  computeAiThrottleBrake(&throttle, &brake, &gearDir, o->input28, PSVECDotProduct(o->vehicle->dir, o->vehicle->vel), o->input2C);
  f31 = gLevelMin;
  if ((o->aiMode == 1) && (getEventDeadline() < o->currentTime))
  {
    float dot;
    float hi;
    float lo;
    float f4_2;
    float t;
    brake = gLevelMin;
    dot = PSVECDotProduct(o->vehicle->dir, o->vehicle->vel);
    hi = lbl_805622A8 + o->input28;
    f4_2 = gLevelMax;
    lo = lbl_80562230 + o->input28;
    t = (dot - lo) / (hi - lo);
    f4_2 = f4_2 < t ? f4_2 : t;
    f4_2 = f4_2 > gLevelMin ? f4_2 : gLevelMin;
    f31 = gLevelMin + (f4_2 * gLevelMax);
    if ((float)__fabs(o->input28) <= (*((float *) s_floatEpsilon)))
    {
      brake = gLevelMax;
    }
  }
  {
    u8 c = o->throttleHoldFrames;
    if (c != 0)
    {
      u8 c2 = c - 1;
      o->throttleHoldFrames = c - 1;
      if (c2 > 10)
      {
        float v2 = (o->maxSlotCount < lbl_80562174) ? (lbl_8056229C) : (sTuning444);
        if ((o->input28 - o->speed) < v2)
        {
          throttle = gLevelMin;
        }
      }
    }
  }
  if (o->flags & 0x40)
  {
    throttle = gLevelMin;
  }
  if (((u32)o->flags & 0x1150u) == 0x1150u)
  {
    f30 = gLevelMin;
    brake = gLevelMax;
  }
  if (o->aiMode != 3)
  {
    float t = o->brakeDecay;
    float v = brake;
    v = v > t ? v : t;
    brake = v;
  }
  switch (o->brakeMode)
  {
  case 2:
    brake = lbl_8056215C;
    throttle = gLevelMin;
    break;
  case 1:
    if (o->speed > lbl_805622AC)
    {
      float v = throttle;
      v = v < lbl_805621B0 ? v : lbl_805621B0;
      throttle = v;
    }
    break;
  }
  o->brakeDecay = o->brakeDecay * lbl_805622B0;
  f29 = gLevelMax;
  if (brake > lbl_80562148)
  {
    throttle = gLevelMin;
  }
  if (o->vehicle->wheelContactCount == 0)
  {
    f30 = f30 * lbl_8056227C;
  }
  smoothSteeringToward(o, f30);
  setThrottleLevel(o, throttle);
  setDriverBrake(o, brake);
  if (gearDir == 1)
  {
    resetCarStateRecordField8(o->vehicle);
  }
  else
  {
    setCarGearDir(o->vehicle, gearDir);
  }
  setTruckFloat25E8((int) o->vehicle, f29);
  if (gearDir == (-1))
  {
    AIVehicle *veh = o->vehicle;
    if ((veh->wheelContactCount >= 3) && (veh->metric25D4 < lbl_805622B4))
    {
      float f2_2 = gLevelMax;
      float f1;
      f2_2 = f2_2 < throttle ? f2_2 : throttle;
      f2_2 = f2_2 > gLevelMin ? f2_2 : gLevelMin;
      f1 = lbl_805622B8 * f2_2;
      pushImpulse[0] = veh->dir[0] * f1;
      pushImpulse[1] = veh->dir[1] * f1;
      pushImpulse[2] = veh->dir[2] * f1;
      applyForceAtPoint(o->vehicle, pushImpulse, veh->pos, f1);
    }
  }
  if (((u32)o->flags & 0x140u) == 0x140u)
  {
    updateVehicleAIDriving(o, 0);
    setTruckFloat25EC(o->vehicle, gLevelMax);
  }
  else
  {
    setTruckFloat25EC(o->vehicle, f31);
  }
  {
    int v = 0;
    if ((o->vehicle->state1F0 == 0x50) && ((o->currentTime - o->vehicle->lastState50Time) < lbl_805621D4))
    {
      v = 1;
    }
    if (v != 0)
    {
      o->flags |= 0x800;
    }
  }
  if (!(o->flags & 0x800))
  {
    float f29;
    int r28;
    int r4;
    if (getAutomationByte5E(o->carIndex) != 0)
    {
      o->vehicle->turboMeter25A0 = gLevelMin;
    }
    f29 = lbl_8056227C;
    r28 = 0;
    r4 = (((u32 *) getRaceStateBlock())[1] >> 19) & 1;
    if ((o->currentTime > o->boostCooldownTime) && (o->vehicle->state1F0 != 0x50))
    {
      r28 = 1;
    }
    if (r4 && ((o->currentTime - o->boostWaitTime) > f29))
    {
      int r29 = getOrbitTuningFlag();
      int r30 = 0;
      if ((throttleExceedsTurboThreshold(o->boostThreshold) != 0) && ((r29 == 0) || ((o->currentTime - o->boostCheckTime) > lbl_805622BC)))
      {
        r30 = 1;
      }
      {
        int turboReady = o->vehicle->turboMeter25A0 >= lbl_805622C0;
        if (r30 != 0)
        {
          if (!turboReady || r28)
          {
            o->flags |= 0x400;
            o->boostWaitTime = lbl_805621A0;
          }
          else if (o->boostWaitTime < gLevelMin)
          {
            o->boostWaitTime = o->currentTime;
          }
        }
      }
      {
        int hasTurbo = o->vehicle->turboTimer2588 > gLevelMin;
        if (hasTurbo)
        {
          float cooldown = getAiBoostCooldownTime();
          float t = o->currentTime;
          o->boostWaitTime = t;
          o->boostCooldownTime = t + cooldown;
        }
      }
    }
  }
  setTruckStateFlag260D((int) o->vehicle, ((unsigned int) o->flags >> 10) & 1);
  if (getAutomationEntryByte5F(o->carIndex) != 0)
  {
    o->vehicle->field24 = 0;
  }
  else
  {
    o->vehicle->field24 = o->vehicle->field28;
  }
  if (getAutomationEntryByte60(o->carIndex) != 0)
  {
    o->vehicle->boostScale5F0 = gLevelMin;
  }
  else
  {
    o->vehicle->boostScale5F0 = gLevelMax;
  }
  if (o->speed > lbl_805622C4)
  {
    float v = lbl_805622C8;
    float diff = o->input28 - o->speed;
    v = v < diff ? v : diff;
    v = v > gLevelMin ? v : gLevelMin;
    if (((v > gLevelMin) && ((float)__fabs(f30) < lbl_80562274)) && (isRacerProgressBelowThreshold(o->carIndex) != 0))
    {
      AIVehicle *veh = o->vehicle;
      float *a5;
      float mag;
      getGroundHeightAndNormal(normalVec, veh->pos[0], veh->pos[2]);
      a5 = o->currPathTangent;
      dirVec[0] = a5[2];
      dirVec[1] = gLevelMin;
      dirVec[2] = a5[3];
      PSVECCrossProduct(normalVec, dirVec, crossVec);
      PSVECCrossProduct(crossVec, normalVec, dirVec);
      mag = PSVECMag(dirVec);
      {
        float f2 = lbl_80562148;
        float inv;
        f2 = f2 > mag ? f2 : mag;
        inv = gLevelMax / f2;
        dirVec[0] = dirVec[0] * inv;
        dirVec[2] = dirVec[2] * inv;
        dirVec[1] = (dirVec[1] * inv) * lbl_80562194;
        {
          float scale = (v * o->vehicle->massScaleD4) / lbl_805622BC;
          dirVec[0] = dirVec[0] * scale;
          dirVec[1] = dirVec[1] * scale;
          dirVec[2] = dirVec[2] * scale;
          applyForceAtPoint(o->vehicle, dirVec, veh->pos, dirVec[1]);
        }
      }
    }
  }
}

#pragma opt_common_subs off
/* Controller deleting destructor: restore the Controller vtable, unregister the
 * object from the global controller list (moving the last entry into its slot),
 * and free it when `deleteFlag` asks for deletion. */
/* Controller scalar deleting destructor: restore the vtable, unregister from the global controller list, free when deleteFlag > 0. */ void *deleteController(void *controller, int deleteFlag) {
    #define controllerVtable lbl_80333390  /* Controller vtable (slot 0 = this destructor) */
    #define controllerList lbl_804349E0    /* Controllers { entries[8]; count; } */
    #define MemFreeObject fn_80128668
    int slot;
    void **entry;
    int remaining;
    int lastSlot;
    if (controller != 0) {
        *(void **)controller = &controllerVtable;
        entry = (void **)controllerList;
        slot = 0;
        remaining = *(int *)((char *)controllerList + 0x20);
        for (; remaining > 0; remaining--, entry++, slot++) {
            if (*entry == controller) {
                lastSlot = *(int *)((char *)controllerList + 0x20) - 1;
                *(int *)((char *)controllerList + 0x20) = lastSlot;
                ((void **)controllerList)[slot] = ((void **)controllerList)[lastSlot];
                break;
            }
        }
        if (deleteFlag > 0) MemFreeObject(controller);
    }
    #undef controllerVtable
    #undef controllerList
    #undef MemFreeObject
    return controller;
}
#pragma opt_common_subs reset
/* If the racer registered at slotIndex is active, apply a random directional impulse to it. */
/* If the driver at slotIndex is active (flag at +0x2A4), apply a random spin impulse to them. */ void maybeSpinSlotDriver(int slotIndex) {
    void *racer = gAIDriverTable[slotIndex];
    if (*((u8 *)racer + 0x2A4) != 0)
        applyRandomSpinToVehicle(racer);
}
#pragma dont_inline reset

  void maybeSpinSlotDriver(int index);
/* Tail-call wrapper that invokes maybeSpinSlotDriver for the given racer slot. */
/* Tail-call alias for maybeSpinSlotDriver; called by updateBonusTracker to spin the slot's driver. */ void spinSlotDriverAlias(int slotIndex) {
    maybeSpinSlotDriver(slotIndex);
}

  
    typedef unsigned char u8;
    extern void *gAIDriverTable[];
    extern void *lbl_804349E0[];
      void applyRandomSpinToVehicle(void *);
      void fn_80128668(void *);
    void resetSlotThrottleHold(void *, int);
      void applyRandomSpinToVehicle(void *);
      void fn_80128668(void *);
    void resetSlotThrottleHold(void *, int);
  extern float computeVehicleFactor(int);
  extern int modeTimerPastIntro(void);
  extern int defaultProxer;
  extern void setTruckBrakeValue(int, float);
  extern void setTruckSteeringField25E0(int, float);
  extern void setTruckStateFlag260D(int, int);
  extern void sortProxerRowIndices(int, int);
  extern void setProxerRowActive(int, int, int);
/* Interface stub for a callback that has no value to report: always returns 0. */
int alwaysZeroIntStub(void) { return 0; }
extern void fn_801958D8();
extern void fn_80195F6C(void *, void *);
extern void updateAiTuningBlend(void *);
extern void fn_80195654(void *, void *);
extern void transformPointToVehicleLocal(void *, void *);
extern double mslSqrt(float);
extern float sCurrentGameTime, gLevelMin, gLevelMax, lbl_80562148, sSteerRateDecay;
#pragma cplusplus on
struct Dummy_8019684C {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void f16(); virtual void f17();
};
#pragma cplusplus reset
void applyCarBoostWhenFar(void *driver, void *distanceVec, float *impulsePoint, int unusedArg, void *car) {
    /* Driver boost lock: when the event object is a PCAR car and boosting is enabled, a distance
       vector longer than carBoostMinDistSq either locks onto the car (first call, driver+0x2C4) or
       applies a distance-scaled impulse via applyPhysicsImpulse and releases the lock. */
    extern float PSVECDotProduct(const void *, const void *);
    float impulse[3];
    float distSq, boost;
    float minDistSq;
    int isCar = 0;
    int carIndex;
    void *carObject;

    if (car != 0 && *(unsigned int *)((char *)car + 0x10) + 0xAFBD0000U == 0x4152U) isCar = 1;
    if (isCar != 0) {
        int gate = 0;
        *(float *)((char *)driver + 0x1F4) = *(float *)((char *)driver + 0x26C);
        if ((s_optionFlags & 1) && (s_optionFlags & 0x20)) gate = 1;
        if (gate != 0) {
            distSq = PSVECDotProduct(distanceVec, distanceVec);
            minDistSq = carBoostMinDistSq;
            if (distSq > minDistSq) {
                carIndex = *(int *)((char *)car + 0x1EC);
                if (*(int *)((char *)driver + 0x2C4) == carIndex) {
                    carObject = getRegisteredObject(*(int *)((char *)driver + 0x2C4));
                    boost = carBoostBase + distSq / carBoostScale;
                    boost = (boost > carBoostScale) ? boost : carBoostScale;
                    impulse[1] = boost;
                    impulse[0] = carBoostSide;
                    impulse[2] = carBoostSide;
                    applyPhysicsImpulse(carObject, impulse, impulsePoint, gLevelMax);
                    *(int *)((char *)driver + 0x2C4) = -1;
                } else {
                    *(int *)((char *)driver + 0x2C4) = carIndex;
                }
            }
        }
    }
}
