#include <types.h>

extern void *operatorNew(u32, const void *);
extern f32 aiRateScale;
extern void *aiCarInfoSlots[]; // 8 "AI::AICarInfo" slots: { s32 carIndex; u8 needsReset; }, built by fn_8013477C
extern void *currentProxer;   // global "Proxer" object (createProxer/buildProxerTable): +0 car count, +8 pair table, +C entry stride, +10 per-car entries, +14 time
extern f32 BASE_AI_LIST_LENGTH;
extern void *aiCarCount;
extern f32 lbl_80560108, lbl_8056010C;
extern f64 lbl_80561308, lbl_80561310;
extern void *getContestSlotEntry(s32);
extern s32 *getSceneState(void);
extern u32 lbl_80559BD8;
extern const char lbl_8032BC84[], sNullDriverName[], sParkDriverName[];
extern const char NullDriverVtable[], ParkDriverVtable[];
extern void *getRaceStateBlock(void);
extern void *getCurrentModeObject(void);
  extern s32 getExtraAiLayoutUnits(void);
  extern f32 calcFallbackAiListLength(void);
  extern f32 getBaseAiListLength(void);
  extern s32 getActivePhysicsCommandFlags(void);
  extern void *allocAIDriver(void);
      /* getAiDriver takes bits arg; see definition */
  extern void *allocNullDriver(void);
  extern void *createActiveParkDriver(void);
  extern void *constructLocalCar(void *, void *);
  extern void *getArenaMaster(void);
  extern void *constructAIDriver(void *);
  extern void Abend_Log(const char *, ...);
  extern const char sAIDriverName[];
  extern const char sNoArenaDriverMsg[];
  
  extern s32 fn_80128668(void);
  extern f32 lbl_805612F4;
extern f32 lbl_80561318;
  extern const char strIdriverSetCarNotOverridden[];
  extern s32 Abend_Panic(const char *, ...);
  
  // Code of main that had no source file yet: decomp.wtf gave it this one.
  // split_file divides it into the game's real files (file_status shows its range).
  
  extern void *lbl_8055E0AC;
  extern void *getContestSlotEntry(s32);
  extern s32 *getSceneState(void);
  extern u32 lbl_80559BD8;
/* Build one "AI::AICarInfo" slot (8 bytes, allocated by the AI car init pass):
 * it records which car the slot belongs to and starts flagged for a reset. */
void constructAiCarInfo(void *carInfo, s32 carIndex) {
    typedef struct {
        s32 carIndex;
        u8 needsReset;
    } AICarInfo;
    AICarInfo *info = (AICarInfo *)carInfo;

    info->carIndex = carIndex;
    info->needsReset = 1;
}
  
#pragma dont_inline cacheAiServiceInterface
#pragma push
  #pragma cplusplus on
/* Cache the AI service interface for the current scene in lbl_8055E0AC. */
/* Cache the AI service interface for the current scene in lbl_8055E0AC. */ extern "C" void cacheAiServiceInterface(void) {
    struct SceneService {
        virtual void f0();
        virtual void f2();
        virtual void f1();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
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
        virtual void f21();
        virtual void *getService(u32 *);
        virtual void f20();
    };
    register void *service = *(void **)((u8 *)getContestSlotEntry(*getSceneState()) + 0x20);
    lbl_8055E0AC = ((SceneService *)service)->getService(&lbl_80559BD8);
}
#pragma cplusplus reset
#pragma pop
  #pragma dont_inline __AXDSPInitCallback_80134770
/* DSP init callback: clear the cached AI service interface for the current
 * scene, which cacheAiServiceInterface re-fetches via getService. */
void __AXDSPInitCallback_80134770(void) {
    #define s_aiService lbl_8055E0AC
    s_aiService = 0;
    #undef s_aiService
}

extern char lbl_8032BBE8[];
extern f32 lbl_805612E8, lbl_805612EC, lbl_805612F0, lbl_805612F8, lbl_805612FC, lbl_80561300;
extern f32 aiBaseDistance, aiBaseDistanceAlt;
extern f32 getAiConfigFloat(s32, f32);
extern void buildAiSkillSpeedTable(void*, void*);
extern f32 getPathProgress(void);
extern void createProxer(s32);
extern void initAiCatchupHook(void);
extern void setupCatchupParams(s32);
extern void fn_801663C8(s32, void*, void*);
extern void aiCarSetupNoopHook(void);
extern void aiCarSetupNoopHookSecond(void);
extern void initGradeSchedule(void);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
#pragma inline_depth(0)
void fn_8013477C(void *arg0) {
    static char kFlagOffset[] = "flag_offset";
    register unsigned char *entry;
    register void **out;
    register unsigned char *obj = (unsigned char *)arg0 + 0x20;
    register s32 i;
    register s32 count;
    register unsigned char *end;
    void *slot;
    f32 value;
    f32 temp;
    f32 f0;
    f32 f1;
    f32 f2;

    cacheAiServiceInterface();
    count = *(s32 *)(obj + 0x3C0);
    *(volatile s32 *)&aiCarCount = count;
    end = obj + count * 0x78;
#pragma scheduling invalid_target
    while (count > 0 && *(s32 *)(end - 0x78) == 0x53) {
        count--;
        *(volatile s32 *)&aiCarCount = count;
        end -= 0x78;
    }
#pragma scheduling on
    buildAiSkillSpeedTable(obj, arg0);
    value = getAiConfigFloat((s32)"greenflag_lon", lbl_805612F0);
    aiBaseDistance = value;
    if (value < lbl_805612F4) {
        temp = lbl_805612E8 * getAiConfigFloat((s32)kFlagOffset, lbl_805612EC);
        aiBaseDistance = getPathProgress() - temp;
    }
    f1 = getAiConfigFloat((s32)"pit_speed", lbl_805612FC);
    f2 = lbl_805612F8;
    Abend_Log("ai: pit_speed = %1.1f mph", (aiRateScale = f0 = f2 * f1, f0 / f2), f2);
    f1 = getPathProgress();
    f0 = f1 * lbl_80561300;
    aiBaseDistanceAlt = getAiConfigFloat((s32)"rtt_greenflag_lon", f0);
    createProxer(*(s32 *)&aiCarCount);
    getSceneState();
    initAiCatchupHook();
    setupCatchupParams(*(s32 *)&aiCarCount);
    fn_801663C8(*(s32 *)&aiCarCount, obj, (unsigned char *)arg0 + 0x3E4);
#pragma scheduling invalid_target
    entry = obj;
    out = aiCarInfoSlots;
    i = 0;
    goto check_loop;
loop_body:
        if (*(s32 *)entry != 0x53) {
            slot = operatorNew(8, "AI::AICarInfo");
            if (slot != 0) {
                slot = ((void *(*)(void *, s32))constructAiCarInfo)(slot, i);
            }
            *out = slot;
        }
        entry += 0x78;
        out++;
        i++;
check_loop:
    { register s32 n = *(s32 *)(obj + 0x3C0); if (i < n) goto loop_body; }
#pragma scheduling on
    aiCarSetupNoopHook();
    aiCarSetupNoopHookSecond();
    initGradeSchedule();
}
#pragma pop
extern void releaseGradeHandlerAlias(void);
extern void releaseObstacleParamData(void);
extern void aiShutdownNoopHook(void);
extern void clearAiSkillSpeedTableBuilt(void);
extern void shutdownAutomationSystem(void);
extern void shutdownProxer(void);
extern void __AXDSPInitCallback_80134770(void);
#pragma scheduling invalid_target
#pragma dont_inline on
/* Shuts down the AI car subsystem: stops the AX/DSP drivers, frees and clears the 8 tracked AI car info slots, then resets the DSP callback and the Proxer globals. */ void shutdownAiCarInfo(void) {
    register void **slotPtr;
    register s32 slotIndex;
    register s32 nullValue;
    void *slotItem;

    /* Shut down AX/DSP-related subsystems, free/clear 8 tracked resource slots in aiCarInfoSlots, then reset DSP callback/state. */
    releaseGradeHandlerAlias();
    releaseObstacleParamData();
    aiShutdownNoopHook();
    clearAiSkillSpeedTableBuilt();
    shutdownAutomationSystem();
    slotPtr = aiCarInfoSlots;
    slotIndex = 0;
    nullValue = 0;
    do {
        slotItem = *slotPtr;
        if (slotItem == 0)
            goto skip_clear;
        if (slotItem == 0)
            goto clear_item;
        ((void (*)(void *))fn_80128668)(slotItem);
clear_item:
        *slotPtr = (void *)nullValue;
skip_clear:
        slotIndex++;
        slotPtr++;
    } while (slotIndex < 8);
    __AXDSPInitCallback_80134770();
    shutdownProxer();
}
#pragma dont_inline off
#pragma scheduling on

  
/* No-op AI hook: called once per frame from updateFrameData; reserved, does nothing. */
/* Reserved no-op AI hook (bare return) just before updateAIProximity. */ void updateAiFrameHook(void) {
}
  
/* Resets the AI subsystem: clears per-car state, reinitializes the AI car-info and
 * proximity tables, then resets the Proxer tracker (the last hook is a no-op). */
/* Resets the AI subsystem: clears per-car state, reinitializes the AI car-info and proximity tables, then resets the Proxer tracker (whose last hook is a no-op). */ void resetAiSubsystem(void) {
    resetCatchupStatus();
    fn_80166898();
    relinkCurrentProxer();
    resetProxerNoopHook();
}

/* Re-arms the AI cars' proximity records after a restart: for each of the eight
 * "AI::AICarInfo" slots in aiCarInfoSlots (allocated by fn_8013477C, one per AI car,
 * holding its car/actor index and a reset flag), resets its entry in the global
 * "Proxer" object currentProxer (resetProxerCarEntry = updateProxerCarEntry update + zero its smoothed
 * values), runs the per-car hook rearmAiCarProximityHook (an empty stub) and sets the flag so the
 * next flush (updateAIProximity) re-initializes that car again. */
void rearmAiCarProximityRecords(void) {
    extern void resetProxerCarEntry(void *, s32);
    extern void rearmAiCarProximityHook(s32);
    struct AICarInfo { s32 carIndex; u8 needsReset; };
    struct AICarInfo **slotCursor = (struct AICarInfo **)aiCarInfoSlots;
    struct AICarInfo *carInfo;
    s32 slotIndex = 0;
    do {
        carInfo = *slotCursor;
        if (carInfo != 0) {
            resetProxerCarEntry(currentProxer, carInfo->carIndex);
            rearmAiCarProximityHook(carInfo->carIndex);
            carInfo->needsReset = 1;
        }
        slotIndex++;
        slotCursor++;
    } while (slotIndex < 8);
}

extern s32 gFrameCount;
#pragma dont_inline on
s32 fn_80134A44(s32 arg0) {
    s32 mode;
    switch (mode) {
    case 0:
        if (arg0 >= 0) {
            return (arg0 + gFrameCount) & 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        break;
    case -1:
        return gFrameCount & 1;
    }
}
#pragma dont_inline reset

  
/* No-op AI hook: reserved stub immediately before the per-entry change flush. */
/* Reserved no-op AI hook (bare return) just before updateAIProximity. */ void noopAiHook(void) {
}

#pragma scheduling invalid_target
void updateAIProximity(void) {
    /* Per-frame AI proximity update: for every AI car slot, re-initialize its
     * Proxer entry when it was re-armed (needsReset) or smooth-update it otherwise,
     * clear the flag and notify the hook; then recompute the pairwise predictions
     * on alternating frames, run the periodic tick and the effect-automation update. */
    extern void *aiCarInfoSlots[];
    extern void *currentProxer;
    extern void *aiCarCount;
      extern void resetProxerCarEntry(void *, s32);
      extern void updateProxerCarEntry(void *, s32);
    extern s32 fn_80134A44(s32);
    extern void updateProxerPairPredictions(void *);
    extern void proxEntryNotifyHook(s32);
    extern void updatePeriodicTick(void);
    extern void fn_80166A24(void);
    struct AICarInfo { s32 carIndex; u8 needsReset; };
    struct AICarInfo *carInfo;
    s32 index;
    struct AICarInfo **slots = (struct AICarInfo **)aiCarInfoSlots;
    for (index = 0; index < *(s32 *)&aiCarCount; index++) {
        carInfo = slots[index];
        if (carInfo != 0) {
            if (carInfo->needsReset != 0)
                resetProxerCarEntry(currentProxer, carInfo->carIndex);
            else
                updateProxerCarEntry(currentProxer, carInfo->carIndex);
            carInfo->needsReset = 0;
            proxEntryNotifyHook(carInfo->carIndex);
        }
    }
    if (fn_80134A44(-1) != 0)
        updateProxerPairPredictions(currentProxer);
    updatePeriodicTick();
    fn_80166A24();
}
#pragma scheduling on
  
/* Refresh the global Proxer proximity tracker: re-read every tracked car's
 * data and recompute the pairwise deltas. */
void updateProxer(void) {
    extern void *currentProxer;
    extern void refreshProxerTable(void *proxer);
    refreshProxerTable(currentProxer);
}
  
#pragma push
#pragma processor 750
/* Returns the float value for the given AI config key, parsed from its value
 * string with atof; returns defaultValue when the key is absent. */
float getAiConfigFloat(s32 key, float defaultValue) {
    extern s32 getAiConfigString(s32, s32);
    extern double atof(const char *);
    s32 valueString = getAiConfigString(key, 0);
    float value = defaultValue;
    if (valueString != 0) {
        value = (float)atof((const char *)valueString);
    }
    return value;
}
#pragma push
#pragma cplusplus on
/* Look up a config key in the AI service interface cached in lbl_8055E0AC (set by
 * cacheAiServiceInterface): hasConfig() reports whether the key exists and getConfig() returns
 * its value string; the fallback is returned when the service is missing or the
 * key is unknown. */
extern "C" s32 getAiConfigString(s32 configKey, s32 fallback) {
    struct AIServiceInterface {
        virtual s32 f0();
        virtual s32 hasConfig(s32);
        virtual s32 f2();
        virtual s32 getConfig(s32);
    };
    s32 value;
    if (lbl_8055E0AC != 0 && ((AIServiceInterface *)lbl_8055E0AC)->hasConfig(configKey) != 0) {
        value = ((AIServiceInterface *)lbl_8055E0AC)->getConfig(configKey);
    } else {
        value = fallback;
    }
    return value;
}
#pragma cplusplus reset
#pragma pop
  
/* Returns the global AI rate scale (aiRateScale), derived from track data
 * during AI setup and used as a multiplier in AI driver math. */
f32 getAiRateScale(void) {
    return aiRateScale;
}
  
/* Return the label value at +0x258 of the player slot's registered object, or -1 when the slot is out of range. */
s32 getSlotLabelValue(s32 playerIndex) {
    extern void *getRegisteredObject(s32);
    if (playerIndex >= 0 && playerIndex < 8)
        return *(s32 *)((char *)getRegisteredObject(playerIndex) + 0x258);
    return -1;
}
  
s32 formatHashLabel(s32 value, char *dst)
{
    /* Format a "#"-prefixed label into dst: "#%3d" for a nonnegative value,
     * "#GST" for -20, "#---" for any other negative value; return dst. */
    extern s32 sprintf(char *, const char *, ...);
    extern char *strcpy(char *, const char *);
    extern u8 strHashNumber, strHashGst, strHashDashes;
    if (value >= 0) {
        sprintf(dst, (const char *)&strHashNumber, value);
    } else {
        switch (value) {
        case -0x14:
            strcpy(dst, (const char *)&strHashGst);
            break;
        default:
            strcpy(dst, (const char *)&strHashDashes);
            break;
        }
    }
    return (s32)dst;
}
  
#pragma dont_inline on
s32 formatDriverLabel(s32 slot, s32 dst) {
    extern s32 formatHashLabel(s32, char *);
    s32 value;
    /* Format the driver-number label for slot into dst: slot's label value via
     * formatHashLabel, or the "#---" placeholder (-0x28) when slot < 0. */
    if (slot >= 0) {
        value = getSlotLabelValue(slot);
        formatHashLabel(value, (char *)dst);
    } else {
        formatHashLabel(-0x28, (char *)dst);
    }
    return dst;
}
#pragma dont_inline reset
/* Pick the AI-driver base amount consumed by aiCountToDistance: the alternate value
 * when the physics command carries flag 0x800, otherwise the normal value. Both floats
 * are computed when the AI driver is initialized. */
f32 getAiBaseDistance(void) {
    extern f32 aiBaseDistance;
    extern f32 aiBaseDistanceAlt;
    if (getActivePhysicsCommandFlags() & 0x800) {
        return aiBaseDistanceAlt;
    }
    return aiBaseDistance;
}
  
/* Report extra layout units: this build always answers 0; the config word read via getActivePhysicsCommandFlags is ignored. */
/* Report extra layout units: this build always answers 0; the config word read via getActivePhysicsCommandFlags is ignored. */ s32 getExtraAiLayoutUnits(void) {
    getActivePhysicsCommandFlags();
    return 0;
}

/* Number of AI cars in the fn_8013477C table (aiCarInfoSlots); kept in sync by fn_8013477C. */
#define AI_CAR_COUNT ((s32)aiCarCount)
/* Layout steps of calcFallbackAiListLength / getBaseAiListLength; every one of them holds 4.0f in this build. */
#define LAYOUT_BASE  BASE_AI_LIST_LENGTH /* the list's own share */
#define LAYOUT_EXTRA lbl_80560108 /* per unit answered by getExtraAiLayoutUnits */
#define LAYOUT_PAIR  lbl_8056010C /* per pair of AI cars */

#pragma dont_inline on
/* Fallback list length for getAiListLength (taken when the physics command carries flag 0x100):
   LAYOUT_BASE + LAYOUT_EXTRA * getExtraAiLayoutUnits() + LAYOUT_PAIR * ((carCount + 1) / 2), i.e. one
   share for the list itself plus one for every pair of AI cars.  getExtraAiLayoutUnits always answers 0,
   and the two integer->float conversions go through the 2^52 / 2^52+2^31 magic doubles. */
/* Compute the fallback AI car list length: one layout share for the list itself plus one for every pair of AI cars, scaled by the (currently zero) extra layout units. */ f32 calcFallbackAiListLength(void) {
    unsigned long carCountPlusOne;
    s32 aiCarPairs;
    f32 extraUnits;
    extraUnits = (f32)((u32 (*)(void))getExtraAiLayoutUnits)();
    carCountPlusOne = AI_CAR_COUNT + 1;
    aiCarPairs = (s32)(((u32)carCountPlusOne >> 31) + carCountPlusOne) >> 1;
    return LAYOUT_BASE + (LAYOUT_EXTRA * extraUnits) + ((f32)aiCarPairs * LAYOUT_PAIR);
}
#pragma dont_inline reset

#pragma dont_inline on
/* Fixed AI list length used by getAiListLength's non-flag path: just the list's
 * own layout share (LAYOUT_BASE = 4.0f). Kept non-inlined for the direct call. */
/* Returns the fixed base AI list length (4.0f) used by getAiListLength. */ f32 getBaseAiListLength(void) {
    return LAYOUT_BASE;
}
#pragma dont_inline reset

/* Pick the list length used by aiCountToDistance: when the physics command's 0x100 flag is set,
   use the computed fallback length (calcFallbackAiListLength), otherwise the fixed base (getBaseAiListLength). */
/* Pick the AI list length used by aiCountToDistance: when the active physics command's 0x100 flag is set, use the computed fallback length, otherwise the fixed base length. */ f32 getAiListLength(void) {
    if ((getActivePhysicsCommandFlags() >> 8) & 1) {
        return calcFallbackAiListLength();
    }
    return getBaseAiListLength();
}

extern f32 getAiRateScale(void);
extern f32 getAiBaseDistance(void);
extern f32 getAiListLength(void);
#pragma dont_inline on
extern void *aiCarCount;
extern f32 lbl_80560108;
extern f32 lbl_8056010C;
extern f32 BASE_AI_LIST_LENGTH;
extern f64 lbl_80561308;
extern f64 lbl_80561310;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Turn an AI count into a distance from the AI base distance: base - count * rate scale, with a negative count standing for "one default AI list length". */ f32 aiCountToDistance(f32 count) {
    /* Compute a base amount minus value scaled by a rate; uses a fallback value when below zero. */
    f32 effectiveCount;
    f32 rateScale;
    if (count < lbl_805612F4) {
        effectiveCount = getAiListLength();
    } else {
        effectiveCount = count;
    }
    rateScale = getAiRateScale();
    return getAiBaseDistance() - effectiveCount * rateScale;
}
#pragma scheduling on
#pragma pop
/* Allocates a 0x30C-byte AIDriver object, constructs it, and returns it (0 if allocation fails). */ void *allocAIDriver(void) {
    /* Allocates a 0x30C-byte "AIDriver" object, initializes it, and returns it (0 if allocation fails). */
    void *driver = operatorNew(0x30C, sAIDriverName);
    if (driver != 0) {
        driver = constructAIDriver(driver);
    }
    return driver;
}

#pragma push
#pragma cplusplus on
/* Return the AI driver for arenaType: use the arena master's driver when it has one; type 0x180201 allocates an AIDriver, any other type warns and returns a NullDriver. */ extern "C" void *getAiDriver(s32 arenaType)
{
    /* Get an arena/driver object for arenaType: query current provider's slot 57,
       return its result if nonzero; otherwise handle 0x180201 or warn and return default. */
    struct ArenaProviderVTable {
        virtual void vfunc0();
        virtual void vfunc1();
        virtual void vfunc2();
        virtual void vfunc3();
        virtual void vfunc4();
        virtual void vfunc5();
        virtual void vfunc6();
        virtual void vfunc7();
        virtual void vfunc8();
        virtual void vfunc9();
        virtual void vfunc10();
        virtual void vfunc11();
        virtual void vfunc12();
        virtual void vfunc13();
        virtual void vfunc14();
        virtual void vfunc15();
        virtual void vfunc16();
        virtual void vfunc17();
        virtual void vfunc18();
        virtual void vfunc19();
        virtual void vfunc20();
        virtual void vfunc21();
        virtual void vfunc22();
        virtual void vfunc23();
        virtual void vfunc24();
        virtual void vfunc25();
        virtual void vfunc26();
        virtual void vfunc27();
        virtual void vfunc28();
        virtual void vfunc29();
        virtual void vfunc30();
        virtual void vfunc31();
        virtual void vfunc32();
        virtual void vfunc33();
        virtual void vfunc34();
        virtual void vfunc35();
        virtual void vfunc36();
        virtual void vfunc37();
        virtual void vfunc38();
        virtual void vfunc39();
        virtual void vfunc40();
        virtual void vfunc41();
        virtual void vfunc42();
        virtual void vfunc43();
        virtual void vfunc44();
        virtual void vfunc45();
        virtual void vfunc46();
        virtual void vfunc47();
        virtual void vfunc48();
        virtual void vfunc49();
        virtual void vfunc50();
        virtual void vfunc51();
        virtual void vfunc52();
        virtual void vfunc53();
        virtual void vfunc54();
        virtual void vfunc55();
        virtual void vfunc56();
        virtual s32 GetArenaDriver();
    };
    void *provider = getArenaMaster();
    s32 driver = ((ArenaProviderVTable *)provider)->GetArenaDriver();
    if (driver == 0) {
        switch (arenaType) {
        case 0x180201:
            return allocAIDriver();
        default:
            Abend_Log(sNoArenaDriverMsg, (void *)arenaType);
            return allocNullDriver();
        }
    }
    return (void *)driver;
}
#pragma cplusplus reset
#pragma pop
/* Unused no-op stub: always returns 0. */
s32 alwaysReturnZero(void) {
    return 0;
}

// Select an AX/effect factory implementation from global state/config, then allocate and construct an object with it.
/* Create the AI "LocalCar (ai)" object: pick the driver (park if the current mode's flags bit 4 is set, else AI/arena/null from the default driver's type bits), allocate 0x2844 bytes and construct the car bound to it. */ void *createAiLocalCar(void) {
    void *driver = getRaceStateBlock();
    s32 useParkDriver = 0;
    void *car;
    u32 driverBits;
    if (*((u8*)getCurrentModeObject() + 0xD8) & 4) useParkDriver = 1;
    if (useParkDriver) driver = createActiveParkDriver();
    else {
        driverBits = *((u32*)driver + 1);
        if (driverBits & 0x100) driver = allocAIDriver();
        else if (driverBits & 0x200) driver = ((void *(*)(s32))getAiDriver)(driverBits);
        else driver = allocNullDriver();
    }
    {
        register const void *name = lbl_8032BC84;
        register u32 id = 0x2844;
        car = operatorNew(id, name);
    }
    if (car != 0) car = constructLocalCar(car, driver);
    return car;
}
#pragma scheduling invalid_target
/* Allocate a NullDriver instance (4 bytes) with operatorNew and point it at NullDriverVtable. */ void *allocNullDriver(void) {
    void **driver = operatorNew(4, sNullDriverName);
    /* Allocate a NullDriver instance and point it at its vtable. */
    if (driver != 0) {
        *driver = (void *)NullDriverVtable;
    }
    return driver;
}
#pragma scheduling on
/* CodeWarrior deleting-destructor helper copy: free the ring-3 C++ object (fn_80128668) when deleteFlag > 0, then return it. */ s32 freeRing3CppObjectIfDeletingFlagged(s32 object, s32 deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Construct a 0xC-byte ParkDriver object: allocate, set its vtable, clear the flag at +4. */
void *createParkDriver(void) {
    void *parkDriver = operatorNew(12, sParkDriverName);
    if (parkDriver != 0) {
        *(const void **)parkDriver = ParkDriverVtable;
        *((u8 *)parkDriver + 4) = 0;
    }
    return parkDriver;
}

/* Construct a 0xC-byte ParkDriver object: allocate, set its vtable, set the flag at +4 (active, unlike createParkDriver). */
void *createActiveParkDriver(void) {
    void *parkDriver = operatorNew(12, sParkDriverName);
    if (parkDriver != 0) {
        *(const void **)parkDriver = ParkDriverVtable;
        *((u8 *)parkDriver + 4) = 1;
    }
    return parkDriver;
}

s32 getAiCarCount(void) {
    /* Number of AI cars currently in the AI list (aiCarCount), kept in sync as cars are added. */
    return (s32)aiCarCount;
}

/* Free ptr via operator delete (fn_80128668, mode-3 pool) when it is non-null and count is positive; return ptr unchanged. */
s32 freeCppObjectWhenCountPositive(s32 ptr, s32 count) {
    if (ptr != 0 && count > 0) {
        fn_80128668();
    }
    return ptr;
}

/* CodeWarrior deleting-destructor helper: free the object with operator delete (fn_80128668, MemFreeRing mode 3)
 * when deleteFlag > 0, then return the object pointer. */
s32 freeRing3CppObjectOnDeleteFlagged(s32 object, s32 deleteFlag) {
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* No-op default implementation of an AI driver-interface virtual (vtable stub). */
/* No-op default for an unused AIDriver virtual (NullDriver vtable offset 0x20). */ void nullDriverStub0x20(void) {
}

/* No-op default implementation of an AI driver-interface virtual (vtable stub). */
/* NullDriver no-op default virtual at vtable slot 7 (+0x24), like the other unused NullDriver virtuals. */ void nullDriverNoopSlot0x24(void) {
}

/* NullDriver AIDriver virtual slot 8 (vtable offset 0x28) default implementation: a no-op, like the
 * other unused virtuals in this NullDriver vtable (nullDriverStub0x20/0x24). */
/* NullDriver AIDriver virtual slot 8 (vtable offset 0x28): no-op default, like the other unused NullDriver/ParkDriver virtuals in this file. */ void nullDriverNoopSlot0x28(void) {
}

#pragma scheduling invalid_target
/* Panics with "idriver: SetCar not overridden" when the callback is missing. */ int panicIdriverSetCarNotOverridden(void) {
#define kSetCarNotOverriddenMsg strIdriverSetCarNotOverridden
    /* Panic with the message that the idriver SetCar callback is not overridden. */
    return Abend_Panic(kSetCarNotOverriddenMsg);
#undef kSetCarNotOverriddenMsg
}
extern const char strIdriverSetCarNotOverridden[];
extern s32 Abend_Panic(const char *, ...);
/* Null-driver default for this driver-interface virtual (vtable slot +0x14): reports no capability flags, i.e. 0. */
/* NullDriver default for the driver-interface virtual at vtable +0x14 (ParkDriver's isParkCarBound): reports the car as not bound, 0. */ s32 nullDriverGetBoundStatus(void) {
    return 0;
}

#pragma push
#pragma cplusplus on
/* C-linkage thunk: dispatch the AIDriver virtual at vtable offset 0x10 on the driver object. */ extern "C" void dispatchAIDriverSlot10(void* driver) {
    /* C-linkage adapter: dispatch virtual slot f2 (vtable offset 0x10) on obj. */
    struct VtableInterface {
        virtual void f0();
        virtual void f1();
        virtual void f2();
    };
    ((VtableInterface*)driver)->f2();
}
#pragma cplusplus reset
#pragma pop
/* Driver-interface setter: stores the bound truck/car handle at offset +8 of the AI driver object. */
void setDriverCarHandle(void *driver, s32 truck) {
    ((s32 *)driver)[2] = truck;
}

extern void setTruckBrakeValue(void *, f32);
extern void setTruckSteeringField25E0(void *, f32);
extern void setTruckFloat25DC(void *, f32);
/* ParkDriver virtual: zero the parked truck's steering fields (+0x25DC/+0x25E0) and force the rate at +0x25E4 to 1.0 so it snaps to the parked pose. */ void parkBoundCar(void *driver) {
    setTruckBrakeValue(*(void **)((u8 *)driver + 8), 1.0f);
    setTruckSteeringField25E0(*(void **)((u8 *)driver + 8), lbl_805612F4);
    setTruckFloat25DC(*(void **)((u8 *)driver + 8), lbl_805612F4);
}
/* ParkDriver AIDriver virtual slot 8 (vtable offset 0x28) default implementation: a no-op, the
 * park-driving counterpart to NullDriver's no-op stub for the same slot. */
/* ParkDriver vtable slot 8 (+0x28) no-op default, counterpart to NullDriver's nullDriverNoopSlot0x28. */ void parkDriverNoopSlot0x28(void) {
}


/* ParkDriver virtual: returns 0x100 if the driver's bound-car flag at +4 is nonzero, else 0 (branchless test). */ s32 isParkCarBound(void *driver) {
    u8 boundFlag;
    /* Branchless test: returns 0x100 when the byte flag at +0x4 of object is nonzero, else 0. */
    boundFlag = *(u8 *)((u8 *)driver + 4);
    return ((s32)(-(s32)boundFlag | boundFlag) >> 0x1F) & 0x100;
}

/* Shared AIDriver virtual slot 6 (vtable offset 0x18), used by both NullDriver and
 * ParkDriver: default implementation reporting a zero result. */
s32 aiDriverStubZeroSlot18(void) {
    return 0;
}

/* Default AIDriver virtual (NullDriver/ParkDriver vtable): the real implementations
 * fill the two result words, this one reports nothing by zeroing both of them. */
void aiDriverStubZeroOutputs(void *self, void *arg1, void *arg2, s32 *outA, s32 *outB) {
    *outB = 0;
    *outA = 0;
}

/* Default/stub implementation: reports no result (zero). */
/* Shared NullDriver/ParkDriver vtable +0x20 default: reports a zero result. */ s32 aiDriverStubZeroResult(void) {
    return 0;
}

/* Shared AIDriver virtual slot 9 (vtable offset 0x2C) default implementation: a no-op used by both
 * NullDriver and ParkDriver. */
/* AIDriver virtual slot 9 (vtable offset 0x2C): no-op default shared by the NullDriver and ParkDriver vtables. */ void sharedAiDriverNoopSlot0x2C(void) {
}

/* Shared AIDriver virtual slot 10 (vtable offset 0x30) default implementation: a no-op used by both
 * NullDriver (NullDriverVtable) and ParkDriver (ParkDriverVtable). */
/* No-op default for AIDriver virtual slot 10 (+0x30), shared by NullDriverVtable and ParkDriverVtable. */ void sharedAiDriverNoopSlot0x30(void) {
}

/* Shared AIDriver virtual slot 11 (vtable offset 0x34) default implementation: a no-op used by both
 * NullDriver (NullDriverVtable) and ParkDriver (ParkDriverVtable). */
/* No-op default for AIDriver virtual slot 11 (vtable offset 0x34), shared by NullDriver and ParkDriver. */ void sharedDriverStub0x34(void) {
}

/* Shared AIDriver virtual slot 12 (vtable offset 0x38) default implementation: a no-op used by both
 * NullDriver (NullDriverVtable) and ParkDriver (ParkDriverVtable). */
/* No-op default for AIDriver virtual slot 12 (vtable offset 0x38), shared by NullDriver and ParkDriver. */ void sharedDriverStub0x38(void) {
}

/* Shared AIDriver virtual slot 13 (vtable offset 0x3C) default implementation: a no-op used by both
 * NullDriver (NullDriverVtable) and ParkDriver (ParkDriverVtable). */
/* No-op default for AIDriver virtual slot 13 (+0x3C), shared by NullDriverVtable and ParkDriverVtable. */ void sharedAiDriverNoopSlot0x3C(void) {
}

/* Shared AIDriver virtual slot 14 (vtable offset 0x40) default implementation: a no-op used by both
 * NullDriver (NullDriverVtable) and ParkDriver (ParkDriverVtable). */
/* No-op default for AIDriver virtual slot 14 (vtable offset 0x40), shared by NullDriver and ParkDriver. */ void sharedDriverStub0x40(void) {
}

/* Shared AIDriver virtual slot 15 (vtable offset 0x44) default implementation: a no-op used by both
 * NullDriver (NullDriverVtable) and ParkDriver (ParkDriverVtable). */
/* No-op default for AIDriver virtual slot 15 (+0x44), shared by NullDriverVtable and ParkDriverVtable. */ void sharedAiDriverNoopSlot0x44(void) {
}

