#pragma push
#pragma cplusplus on
struct Entry8016707C {
    int unk0;                /* +0x00: racer/role id, marked into the claimed role entry */
    unsigned char unk4;      /* +0x04: skip-update flag */
    char pad5[0x17];
    float unk1C;             /* +0x1C: random event timer, rescheduled by the caller */
    float unk20;             /* +0x20: second random timer, rescheduled by the caller */
    char pad24[0x34];
    void *unk58;             /* +0x58: claimed role entry (see initRoleEntries), or 0 */
};

struct DummySub8016707C {
    char pad[0x24];
    int unk24;
};

class Dummy8016707C {
public:
    virtual void v0();
    virtual void v1();
    virtual DummySub8016707C *v2();
    virtual void v3();
    virtual void *get();
    virtual void v5(int, int);
    virtual void v6();
    virtual void run(int, int);
};
extern "C" {
    double atof(const char *);
    char *strchr(const char *, int);
    float getDifficultySettingFloat(const char *);
    extern char strConfigKey, strRjPlonKey, strMinSfKey, strMaxSfKey;
    extern float kCrazylineWidDefault, kLonMinus100Default, kLonMinus1000Default, kPlonMinus250Default, kTurboThrottleDefault;
    extern float kMaxCloseLonDefault, kMinCloseSfDefault, kMaxCloseSfDefault, kTurtleEnableTimeDefault, kTurtleSpeedMphDefault, kTurtleSpeedScale;
}
class Dummy80165B78 {
public:
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual char *getString(const char *);
    virtual void d4(); virtual void d5(); virtual void d6();
    virtual float getFloat(const char *);
    virtual float getFloatDefault(const char *, float);
    virtual void d9();
    virtual unsigned char getFlag(const char *, int);
    virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual Dummy80165B78 *getObject(const char *);
};
class Dummy80165B78D {
public:
    virtual void d0(); virtual void d1(); virtual void d2();
    virtual char *getString(const char *);
    virtual void d4(); virtual void d5(); virtual void d6();
    virtual float getFloat(const char *);
    virtual double getFloatDefaultDouble(const char *, float);
    virtual void d9();
    virtual unsigned char getFlag(const char *, int);
    virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual Dummy80165B78D *getObject(const char *);
};
#pragma cplusplus off
#pragma pop
extern float GetPlayerProgressTimer(void);
extern int *getRaceStateBlock(void);
extern void *getContestSlotEntry(int);
extern void loadOrbitTuning(void);
extern void *getValueFile(void *);
extern void releaseValueFile(void *);
extern int getDifficultySettingString(const char *);
extern void Abend_Log(char *, ...);
extern void recordTutorialProgress(int);
extern void *operatorNew(int, void *);
extern void *operatorNewArray(int, void *);
extern void *constructNewArray(void *, void (*)(void *), void *, int, int);
extern float gContestTotalTime;
extern unsigned char gRegionContainer;
extern char lbl_8055A190;
extern char lbl_8032FCC0[];

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma push
#pragma small_data off
__declspec(section ".data") extern float s_floatEpsilon;
#pragma pop
extern void fn_80128668(void *);
extern void freeNewArrayBlock(void *);
extern void destroyResourceContainer();
extern void *memset(void *, int, unsigned int);
extern unsigned char gAutomationList;
extern float lbl_805618F0;
#define FRAME_TIME_STEP lbl_805618F0 /* ~0.0167s, one 60 Hz frame */
extern float gameClock;
extern float randFloatInRange(int, float, float, float);

extern unsigned char gAutomationEnabled;
extern unsigned char gFinishWarningShown;
struct OrbitTuningParams {
    float minLon;      /* +0x00: "min_lon" */
    float maxLon;      /* +0x04: "max_lon" */
    float minSf;       /* +0x08: speedfactor "min_sf" */
    float maxSf;       /* +0x0C: speedfactor "max_sf" */
    float setFreq;
    float setSpeed;
    float minCloseLon;
    float maxCloseLon;
    float minCloseSf;
    float maxCloseSf;
    float switchlineLon;
    float crazylineLon;
    float suicideLon;
    float parkLon;
    float infiniteTurboLon;
    float crazylineWid;
    float treeDestroyLon;
    float lowGravityLon;
    float freezeOrbitLon;
    unsigned char holdCycleWhenDeviant;
    unsigned char trackPlayerSpeed;
    unsigned char turboTapEnabled;
    unsigned char pad4F;
    float turboEnabledThrottle;
    float orbitSpeedAdjust;
    float orbitPlayerDistAdjust;
    float turtleEnableTime;
    float turtlePlayerSpeedMph;
    float speedboostPlon;
    float rjPlon;
};
#pragma push
#pragma small_data off
__declspec(section ".data") extern struct OrbitTuningParams gTuningParams;
extern unsigned char roleEntryTable;
#pragma pop
extern float lbl_8056189C;
extern double lbl_80561890;
extern float sPlayerProgressTimer;
extern float getPathProgress(int);
extern int getVehicleSlotIndex(int);
extern int getDeitySlot();
extern int getVehicleSlotIndex(int);
extern int getDeitySlot();
extern float getPathProgress(int);
extern float lbl_8056189C;
extern double lbl_80561890;
__declspec(section ".data") extern unsigned char roleEntryTable;
extern float sPlayerProgressTimer;
#pragma push
#pragma small_data off
/* fn_80128668 = C++ "new" deallocator: MemFreeRing(object, 3); project-wide name freeCppObject
   is blocked (rename would rebuild 260 units), so alias it locally as elsewhere. */
#define freeCppObject fn_80128668
/* Scalar deleting-destructor helper: clears the entry's three word fields, frees it via the ring allocator when deleteEntry > 0, and returns the entry. */ void *destroyItemRegistryObject(void *entry, int deleteEntry) {
    /* Scalar deleting destructor-like helper: clear the entry's three word fields, then free
       the object through the ring allocator when deleteEntry is positive; returns the entry. */
    if (entry == 0) goto done;
    if (entry == 0) goto after_clear;
    *(int *)entry = 0;
    *((int *)entry + 1) = 0;
    *((int *)entry + 2) = 0;
after_clear:
    if (deleteEntry > 0) freeCppObject(entry);
done:
    return entry;
}
#undef freeCppObject

/* This-adjusting thunk: recover the owning TutorialLevel from its +0x56C sub-object pointer and forward to recordTutorialProgress. */ void adjustThisMinus56CCallRecordTutorialProgress(int subObjectThis) {
    /* Adjust a +0x56C subobject pointer back to its owning TutorialLevel and forward the tutorial-event arguments. */
    recordTutorialProgress(subObjectThis - 0x56C);
}

#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
/* Estimated total time of a contest: the course's per-lap time times its lap count. */
float computeContestTotalTime(int contestConfig) {
    float lapTime;
    lapTime = getPathProgress(contestConfig);
    return lapTime * (float)getContestLapCount(contestConfig);
}
#pragma pop
extern int strcmp(const char *, const char *);
extern float lbl_80561898;
extern float lbl_805618A0;
__declspec(section ".sdata") extern char strRoleKey[];
__declspec(section ".sdata") extern char strCycleTKey[];
#pragma push
#pragma small_data on
__declspec(section ".sdata") extern char strMaxLonKey[];
__declspec(section ".sdata") extern char strMinLonKey[];
#pragma pop
#pragma push
#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" void initRoleEntries(void *roleList, int unused) {
    /* Build the global role table: walk the parameter list, and for every object
       named "role" append a 0x14-byte entry with its min_lon, max_lon and half
       cycle_t values, a random start time inside the current game-clock cycle,
       and the unused id -1. */
    struct List {
        virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
        virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
        virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
        virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
        virtual void d20(); virtual void d21();
        virtual void *getAt(int);
    };
    struct Entry {
        virtual const char *getName();
        virtual void d1(); virtual void d2(); virtual void d3();
        virtual void d4(); virtual void d5(); virtual void d6();
        virtual float getValue(const char *);
    };
    struct RoleEntry {
        float minLon;     /* +0x00: from the "min_lon" value */
        float maxLon;     /* +0x04: from the "max_lon" value */
        float halfCycle;  /* +0x08: "cycle_t" / 2 */
        float startTime;  /* +0x0C: gameClock - rand(0..cycle_t) */
        int id;           /* +0x10: -1 = unused */
    };
    float cycleT;
    float maxLon;
    float halfCycle;
    RoleEntry *entry = 0;
    Entry *item = 0;
    int j, count, minusOne;
    List *list;
    *(int *)((char *)&roleEntryTable + 4) = 0;
    list = (List *)roleList;
    j = 0;
    minusOne = -1;
    while ((item = (Entry *)list->getAt(j)) != 0) {
        if (strcmp(item->getName(), strRoleKey) == 0) {
            count = *(int *)((char *)&roleEntryTable + 4);
            void *entries = *(void **)&roleEntryTable;
            *(int *)((char *)&roleEntryTable + 4) = count + 1;
            entry = (RoleEntry *)((char *)entries + count * 0x14);
            cycleT = item->getValue(strCycleTKey);
            maxLon = item->getValue(strMaxLonKey);
            entry->minLon = item->getValue(strMinLonKey);
            halfCycle = cycleT / 2.0f;
            entry->maxLon = maxLon;
            entry->halfCycle = halfCycle;
            entry->id = minusOne;
            entry->startTime =
                gameClock - ((float (*)(int, float, float))randFloatInRange)(3, 0.0f, 2.0f * halfCycle);
        }
        j++;
    }
}
#pragma cplusplus reset
#pragma pop
extern double atof(const char *);
extern char *strchr(const char *, int);
extern float getDifficultySettingFloat(const char *);
extern float kCrazylineWidDefault;
extern float kLonMinus100Default;
extern float kLonMinus1000Default;
extern float kPlonMinus250Default;
extern float kTurboThrottleDefault;
extern float kMaxCloseLonDefault;
extern float kMinCloseSfDefault;
extern float kMaxCloseSfDefault;
extern float kTurtleEnableTimeDefault;
extern float kTurtleSpeedMphDefault;
extern float kTurtleSpeedScale;
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma small_data on
#pragma scheduling invalid_target
#pragma pool_strings off
#pragma readonly_strings off
#pragma cplusplus on
extern "C" void loadTuningParams(void **arg0) {
    char *text;
    char *match;
    Dummy80165B78 *obj2;
    Dummy80165B78 *obj;
    float scale;
    float value;

    obj = ((Dummy80165B78 *)arg0)->getObject(&strConfigKey);
    value = obj->getFloat("switchline_lon");
    *(float *)((char *)&gTuningParams + 0x28) = value;
    value = obj->getFloat("crazyline_lon");
    *(float *)((char *)&gTuningParams + 0x2c) = value;
    value = obj->getFloatDefault("crazyline_wid", kCrazylineWidDefault);
    *(float *)((char *)&gTuningParams + 0x3c) = value;
    value = obj->getFloat("park_lon");
    *(float *)((char *)&gTuningParams + 0x34) = value;
    value = obj->getFloatDefault("infinite_turbo_lon", kLonMinus100Default);
    *(float *)((char *)&gTuningParams + 0x38) = value;
    value = obj->getFloatDefault("suicide_lon", *(float *)((char *)&gTuningParams + 0x2c));
    *(float *)((char *)&gTuningParams + 0x30) = value;
    value = obj->getFloatDefault("low_gravity_lon", kLonMinus1000Default);
    *(float *)((char *)&gTuningParams + 0x44) = value;
    value = obj->getFloatDefault("tree_destroy_lon", kLonMinus1000Default);
    *(float *)((char *)&gTuningParams + 0x40) = value;
    value = obj->getFloat("freeze_orbit_lon");
    *(float *)((char *)&gTuningParams + 0x48) = value;
    value = obj->getFloatDefault("speedboost_plon", kPlonMinus250Default);
    *(float *)((char *)&gTuningParams + 0x64) = value;
    value = obj->getFloatDefault(&strRjPlonKey, kPlonMinus250Default);
    *(float *)((char *)&gTuningParams + 0x68) = value;
    value = obj->getFloatDefault("turbo_enabled_throttle", kTurboThrottleDefault);
    *(float *)((char *)&gTuningParams + 0x50) = value;

    text = obj->getString("freeze_orbit_lon");
    match = strchr(text, 0x4C);
    if (match != 0) {
        scale = getPathProgress((int)match);
        { float parsed = (float)atof(text); value = parsed * scale; }
    } else {
        value = (float)atof(text);
    }
    *(volatile float *)((volatile char *)&gTuningParams + 0x48) = gContestTotalTime - value;

    *((volatile unsigned char *)&gTuningParams + 0x4C) =
        obj->getFlag("hold_cycle_when_deviant", 1);
    *((volatile unsigned char *)&gTuningParams + 0x4D) =
        obj->getFlag("track_player_speed", 1);
    *((volatile unsigned char *)&gTuningParams + 0x4E) =
        obj->getFlag("turbo_tap_enabled", 0);

    obj2 = obj->getObject("speedfactor");
    *(float *)((char *)&gTuningParams + 0x0) = obj2->getFloat(strMinLonKey);
    *(float *)((char *)&gTuningParams + 0x8) = obj2->getFloat(&strMinSfKey);
    *(float *)((char *)&gTuningParams + 0x4) = obj2->getFloat(strMaxLonKey);
    *(float *)((char *)&gTuningParams + 0xc) = obj2->getFloat(&strMaxSfKey);
    *(float *)((char *)&gTuningParams + 0x10) = obj2->getFloat("set_freq");
    *(float *)((char *)&gTuningParams + 0x14) = obj2->getFloat("set_speed");
    *(float *)((char *)&gTuningParams + 0x18) = obj2->getFloatDefault("min_close_lon", kLonMinus100Default);
    *(float *)((char *)&gTuningParams + 0x1c) = obj2->getFloatDefault("max_close_lon", kMaxCloseLonDefault);
    *(float *)((char *)&gTuningParams + 0x20) = obj2->getFloatDefault("min_close_sf", kMinCloseSfDefault);
    *(float *)((char *)&gTuningParams + 0x24) = obj2->getFloatDefault("max_close_sf", kMaxCloseSfDefault);
    *(float *)((char *)&gTuningParams + 0x54) = getDifficultySettingFloat("orbit_speed_adjust");
    *(float *)((char *)&gTuningParams + 0x58) = getDifficultySettingFloat("orbit_player_dist_adjust");
    *(float *)((char *)&gTuningParams + 0x5c) = obj->getFloatDefault("turtle_enable_time", kTurtleEnableTimeDefault);
    value = (float)((Dummy80165B78D *)obj)->getFloatDefaultDouble("turtle_player_speed_mph", kTurtleSpeedMphDefault);
    *(float *)((char *)&gTuningParams + 0x60) = value * kTurtleSpeedScale;
}

#pragma push
#pragma dont_inline on
#pragma cplusplus on
/* Load orbit.val, resolve its "orbit_table" subtable for the current difficulty (logging the chosen id), rebuild the role entries, load the tuning params from the subtable, and release the value file. */ extern "C" void loadOrbitTuning(void) {
    /* Load the orbit value file, resolve the active orbit subtable, then load its parameters. */
    class Obj {
    public:
        virtual void **method(int) = 0;
    };
    Obj *orbitValueFile;
    int orbitSubtableId;
    void **orbitParams;

    orbitValueFile = (Obj *)getValueFile(lbl_8032FCC0 + 0x1C0);
    orbitSubtableId = getDifficultySettingString(lbl_8032FCC0 + 0x1CC);
    Abend_Log(lbl_8032FCC0 + 0x1D8, orbitSubtableId);
    orbitParams = orbitValueFile->method(orbitSubtableId);
    ((void (*)(void))initRoleEntries)();
    loadTuningParams(orbitParams);
    releaseValueFile(orbitValueFile);
}
#pragma cplusplus reset
#pragma pop

#pragma cplusplus off
#pragma scheduling on
#pragma pop
#pragma dont_inline on
#pragma scheduling invalid_target
/* Finds the first free slot (0x14-byte entries at roleEntryTable, field +0x10 == -1),
 * marks it with the given id, and returns a pointer to that slot, or NULL if none. */
/* Finds the first free role entry (field +0x10 == -1), stamps it with id, and returns it, or NULL if none. */ void *claimFreeRoleEntry(int id) {
    void *table;
    void *entry;
    void *slot;
    int entryCount;
    int i;
    table = *(void **)&roleEntryTable;
    entryCount = *(int *)((char *)&roleEntryTable + 4);
    entry = table;
    slot = 0;
    i = 0;
    while (entryCount > 0) {
        if (*(int *)((char *)entry + 0x10) == -1) {
            slot = (char *)table + i * 0x14;
            *(int *)((char *)slot + 0x10) = id;
            break;
        }
        entry = (char *)entry + 0x14;
        i++;
        entryCount--;
    }
    return slot;
}
#pragma scheduling on
#pragma dont_inline reset
#pragma pop
void GetPlayerRacerObject(void) {
    /* Fetch the reference racer object used for relative progress: resolve
     * player 0's vehicle index (-1 clamps to 0), then index the 0x80-byte
     * racer-object table. The object comes back in r3 from the second call,
     * so callers cast this to a void**-returning getter. */
    getVehicleSlotIndex(-1);
    getDeitySlot();
}

#pragma push
#pragma dont_inline on
#pragma cplusplus on
#pragma processor 750
#pragma ppc_psq_save off
#pragma scheduling invalid_target
float GetPlayerProgressTimer(void) {
    class RacerObject {
    public:
        virtual void v0();
        virtual void v1();
        virtual void *getProgressInfo(); /* slot 0x10: +0x10 = completed-lap count */
        virtual void unused();
        virtual void *getProgressState(); /* slot 0x18: +0x48 = progress along the current lap */
    };
    /* Player progress timer: (lap count - 1) laps scaled by the course length
     * (getPathProgress), plus progress along the current lap, clamped to a
     * minimum of zero (lbl_8056189C). Callers store this in sPlayerProgressTimer and
     * compare it against the session timing thresholds at gTuningParams. */
    RacerObject *racer = (RacerObject *)((void *(*)(void))GetPlayerRacerObject)();
    int completedLaps = *(int *)((char *)racer->getProgressInfo() + 0x10) - 1;
    float courseLength = ((float (*)(void))getPathProgress)();
    float timer = (float)completedLaps * courseLength + *(float *)((char *)racer->getProgressState() + 0x48);
    if (lbl_8056189C > timer) {
        return lbl_8056189C;
    }
    return timer;
}
#pragma cplusplus reset
#pragma pop

/* Return whether the player progress timer has passed the session time-limit threshold at gTuningParams+0x48. */ int hasExceededTimeLimit(void) {
    /* Return whether the current progress timer (sPlayerProgressTimer) has exceeded
     * this session's timing threshold at gTuningParams+0x48. */
    return sPlayerProgressTimer > *(float *)((char *)&gTuningParams + 0x48);
}

#pragma push
#pragma cplusplus on
#pragma processor 750
extern "C" float GetRacerProgressTime(void *racer);
extern "C" float GetRacerProgressTime(void *racer) {
    /* Course-progress time of `racer` relative to the player's racer: reads both
     * racers' progress floats (getProgressState() + 0x48) and racer indices
     * (getProgressInfo() + 4). When the index order and the progress order
     * disagree, the trailing racer's progress is wrapped by one course length
     * (getPathProgress()), so the difference counts lapped cars correctly.
     * Returns relativeProgress plus the difficulty-setting time offset at
     * gTuningParams + 0x58. */
    class RacerObject {
    public:
        virtual void unused0();
        virtual void unused1();
        virtual void *getProgressInfo(); /* slot 0x10: +4 = racer index, +0x10 = progress count */
        virtual void unused3();
        virtual void *getProgressState(); /* slot 0x18: +0x48 = course-progress float */
        virtual void unused5();
        virtual void unused6();
    };
    float relativeProgress;
    float playerProgress;
    float racerProgress;
    int racerIndex;
    RacerObject *playerRacer;

    playerRacer = (RacerObject *)((void *(*)(void))GetPlayerRacerObject)();
    playerProgress = *(float *)((char *)playerRacer->getProgressState() + 0x48);
    racerProgress = *(float *)((char *)((RacerObject *)racer)->getProgressState() + 0x48);
    racerIndex = *(int *)((char *)((RacerObject *)racer)->getProgressInfo() + 4);
    if (*(int *)((char *)playerRacer->getProgressInfo() + 4) < racerIndex) {
        if (playerProgress < racerProgress) playerProgress += ((float (*)(void))getPathProgress)();
        relativeProgress = racerProgress - playerProgress;
    } else {
        if (racerProgress < playerProgress) racerProgress += ((float (*)(void))getPathProgress)();
        relativeProgress = racerProgress - playerProgress;
    }
    return relativeProgress + *(float *)((char *)&gTuningParams + 0x58);
}
#pragma cplusplus reset
#pragma processor reset
#pragma pop

extern void fn_80128668(void *);
extern void recordTutorialProgress(int);
extern int getContestLapCount(int);
extern int getDeitySlot(void);
extern void *getRegisteredObject(void);
extern float lbl_805618D0;
extern float lbl_805618D4;
#pragma push
#pragma dont_inline on
#pragma cplusplus on
/* Player-0 speed ratio: the deity slot's vehicle state gives a speed limit (max with 1.0), the registered vehicle's speed25CC is divided by it, and the result is floored at 0.7. Slot lookups chain r3 from getVehicleSlotIndex(-1) into the no-argument getDeitySlot/getRegisteredObject calls. */ extern "C" float getSpeedRatio(void) {
    /* Computes a clamped ratio from a virtual object's value and a global scale. */
    class Obj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void *get(void);
    };
    Obj *object;
    void *data;
    getVehicleSlotIndex(-1);
    object = (Obj *)getDeitySlot();
    data = object->get();
    getVehicleSlotIndex(-1);
    {
        void *scaleData = getRegisteredObject();
        float limit = *(float *)((char *)*(void **)((char *)data + 4) + 0x20);
        float value = *(float *)((char *)scaleData + 0x25CC);
        float minLimit = lbl_805618D0;
        minLimit = (minLimit > limit) ? minLimit : limit;
        float ratio = value / minLimit;
        float minRatio = lbl_805618D4;
        minRatio = (minRatio > ratio) ? minRatio : ratio;
        return minRatio;
    }
}
#pragma cplusplus reset
#pragma pop
extern void Abend_Log(char *, ...);
extern int __cntlzw(unsigned int);
extern int lbl_8055E330;
extern unsigned char lbl_8055E329;
extern unsigned char lbl_8055E328;
extern float lbl_8055E31C;
extern char lbl_8032FEC0[];
extern char lbl_8032FF08[];
#pragma push
void fn_801662FC(void)
{
  unsigned char count;
  unsigned char flag;
  count = lbl_8055E330;
  flag = count == 255;
  lbl_8055E330 = count + 1;
  lbl_8055E329 = flag;
  if (flag && lbl_8055E328)
  {
    if (!(((float) __fabs(lbl_8055E31C - lbl_805618D0)) <= s_floatEpsilon))
    {
      Abend_Log(lbl_8032FEC0, lbl_8055E31C, sPlayerProgressTimer, *((float *) (((char *) (&gTuningParams)) + 0x48)), getSpeedRatio());
    }
    else
    {
      Abend_Log(lbl_8032FF08, sPlayerProgressTimer, *((float *) (((char *) (&gTuningParams)) + 0x48)), getSpeedRatio());
    }
  }
}

#pragma push
extern void *initAutomationEntry(void *);
#pragma push
#pragma processor gekko
#pragma use_lmw_stmw off
#pragma scheduling 603
#pragma cplusplus on
extern "C" void fn_801663C8(int count, const void *records, const void *config)
{
  struct Entry
  {
    int id;
    bool flag;
    char pad[0x83];
  };
  struct Holder
  {
    Entry *entries;
    int used;
    int count;
    Entry *base;
  };
  struct Record
  {
    int type;
    char pad[0x74];
  };
  char *strings = lbl_8032FCC0;
  Dummy80165B78 *obj;
  Holder *holder;
  void *array;
  int i;
  float value;
  int notDefault;
  Entry *p;
  gContestTotalTime = computeContestTotalTime((int) config);
  loadOrbitTuning();
  obj = *((Dummy80165B78 **) (((char *) getContestSlotEntry(*getRaceStateBlock())) + 0x20));
  value = obj->getFloatDefault(strings + 0x270, *((float *) (((char *) (&gTuningParams)) + 0xC)));
  *((float *) (((char *) (&gTuningParams)) + 0xC)) = value;
  Abend_Log(strings + 0x280, *((float *) (((char *) (&gTuningParams)) + 8)), (float) ((double) value), *((float *) (((char *) (&gTuningParams)) + 4)), *((float *) (&gTuningParams)));
  holder = (Holder *)(0, operatorNew(16, 0x2A0 + strings));
  if (holder)
  {
    void **temp;
    array = constructNewArray(operatorNewArray((count * 0x88) + 16, &lbl_8055A190), (void (*)(void *)) initAutomationEntry, 0, 0x88, count);
    temp = (void **) holder;
    *temp = array;
    *((int *) (((char *) holder) + 8)) = count;
    *((int *) (((char *) holder) + 4)) = 0;
    *((void **) (((char *) holder) + 12)) = array;
  }
  *((void **) (&gAutomationList)) = holder;
  *((int *) (((char *) holder) + 4)) = 0;
  for (i = 0; i < count; i++)
  {
    bool isSpecial = ((const Record *) records)[i].type == 0x50;
    p = &((Holder *)((0, *((Holder **) (&gAutomationList)))))->entries[((Holder *)((0, *((Holder **) (&gAutomationList)))))->used++];
    p->id = i;
    p->flag = isSpecial;
  }

  gAutomationEnabled = (notDefault = (*((const int *) (((const char *) config) + 4))) != 0x180304);
  gFinishWarningShown = 0;
  *((int *) (&gRegionContainer)) = 0;
}
#pragma cplusplus off
/* Clear one 0x88-byte automation (LFO) entry, copy the tuning parameter's
 * initial value and randomise its half period from RNG slot 3, then set the
 * LFO range from the tuning amplitude.  The unused max value and pad locals are
 * kept because they hold the compiler's FPR/GPR allocation. */
void *initAutomationEntry(void *entry)
{
  char *params = (char *) (&gTuningParams);
  float maxPeriod;
  float periodScale;
  float halfPeriod;
  float lfoAmplitude;
  unsigned int pad;
  *((float *) (((char *) entry) + 0x18)) = *((float *) (params + 0x14));
  maxPeriod = 15.0f;
  *((float *) (((char *) entry) + 0x0C)) = 0.0f;
  *((float *) (((char *) entry) + 0x08)) = 0.0f;
  *((float *) (((char *) entry) + 0x14)) = 0.0f;
  *((float *) (((char *) entry) + 0x10)) = 0.0f;
  *((float *) (((char *) entry) + 0x44)) = 0.4f;
  *((float *) (((char *) entry) + 0x38)) = 0.0f;
  *((float *) (((char *) entry) + 0x34)) = 0.0f;
  *((float *) (((char *) entry) + 0x40)) = 0.0f;
  *((float *) (((char *) entry) + 0x3C)) = 0.0f;
  halfPeriod = ((float (*)(int, float, float)) randFloatInRange)(3, 8.0f, 15.0f);
  lfoAmplitude = *((float *) (params + 0x3C));
  periodScale = 0.5f;
  *((float *) (((char *) entry) + 0x4C)) = lfoAmplitude;
  *((float *) (((char *) entry) + 0x48)) = -lfoAmplitude;
  *((float *) (((char *) entry) + 0x50)) = halfPeriod * periodScale;
  return entry;
}
#pragma processor gekko
/* IsSystemReady gate: returns 1 when the config-driven enable flag is set and
 * the one-shot status latch is still clear, 0 otherwise. */
/* Automation-system gate: 1 when gAutomationEnabled is set and the one-shot gFinishWarningShown latch is still clear, else 0. */ int isSystemReady(void) {
    int ready = 0;
    if (gAutomationEnabled) {
        if (!gFinishWarningShown) ready = 1;
    }
    return ready;
}

/* Frees and clears the global resources tracked by gRegionContainer and
 * gAutomationList, releasing any embedded buffer before freeing the object. */
/* Release the AI effect system: destroy the course region container, then free the automation list's entry array and the list holder itself, clearing both globals. */ void shutdownAutomationSystem(void) {
    int entryArray;
    void *holder;

    if (*(void **)&gRegionContainer != 0) {
        destroyResourceContainer(*(void **)&gRegionContainer);
        *(void **)&gRegionContainer = 0;
    }
    holder = *(void **)&gAutomationList;
    if (holder != 0) {
        entryArray = *(int *)((char *)holder + 0xC);
        if (entryArray != 0) {
            freeNewArrayBlock((char *)(entryArray - 0x10));
        }
        if (holder != 0) {
            *(int *)((char *)holder + 0) = 0;
            *(int *)((char *)holder + 4) = 0;
            *(int *)((char *)holder + 8) = 0;
        }
        fn_80128668(holder);
    }
    *(void **)&gAutomationList = 0;
}

extern float lbl_805618A0, lbl_805618D0, lbl_805618E4, lbl_805618E8;
extern void *memset(void *, int, unsigned int);
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
void fn_80166898(void) {
    register float scale;
    float height;
    register float zero;
    register int zeroInt;
    register int i;
    register int j;
    register unsigned int offset;
    unsigned char *p1;
    register unsigned char *p2;
    register unsigned int minusOne;
    register char *countPtr;
    register unsigned char *holder;
    float arg1;
    float arg2;
    float callArg;
    unsigned char *temp;
    zero = lbl_8056189C;
    zeroInt = 0;
    gFinishWarningShown = zeroInt;
    i = 0;
    height = lbl_805618D0;
    gameClock = zero;
    offset = 0;
    scale = lbl_805618A0;
    sPlayerProgressTimer = zero;
    lbl_8055E31C = zero;
    while (i < *(int *)((char *)*(unsigned char * volatile *)&gAutomationList + 4)) {
        temp = *(unsigned char * volatile *)&gAutomationList;
        holder = temp;
        p1 = *(unsigned char **)holder + offset;
        arg1 = lbl_805618E4;
        arg2 = lbl_805618E8;
        *(float *)(p1 + 0xC) = height;
        *(float *)(p1 + 8) = height;
        *(float *)(p1 + 0x14) = zero;
        *(float *)(p1 + 0x10) = zero;
        *(float *)(p1 + 0x1C) = gameClock + ((float (*)(int, float, float))randFloatInRange)(3, arg1, arg2);
        *(float *)(p1 + 0x20) = zero;
        *(float *)(p1 + 0x24) = height;
        *(float *)(p1 + 0x28) = zero;
        *(float *)(p1 + 0x38) = zero;
        *(float *)(p1 + 0x34) = zero;
        *(float *)(p1 + 0x40) = zero;
        *(float *)(p1 + 0x3C) = zero;
        *(float *)(p1 + 0x54) = gameClock - ((float (*)(int, float, float))randFloatInRange)(3, zero, scale * *(float *)(p1 + 0x50));
        *(int *)(p1 + 0x58) = zeroInt;
        p1[0x5C] = zeroInt; p1[0x5E] = zeroInt; p1[0x5D] = zeroInt; p1[5] = zeroInt; p1[0x5F] = zeroInt; p1[0x60] = zeroInt; p1[0x2C] = zeroInt;
        *(float *)(p1 + 0x30) = zero;
        memset(p1 + 0x64, zeroInt, 0x24);
        offset += 0x88;
        i += 1;
    }
    scale = lbl_805618A0;
    minusOne = -1;
    countPtr = (char *)&roleEntryTable + 4;
    offset = zeroInt;
    j = (short)zeroInt;
    while (j < *(int *)countPtr) {
        callArg = lbl_8056189C;
        p2 = *(unsigned char **)&roleEntryTable + offset;
        *(int *)(p2 + 0x10) = minusOne;
        *(float *)(p2 + 0xC) = gameClock - ((float (*)(int, float, float))randFloatInRange)(3, callArg, scale * *(float *)(p2 + 8));
        j++;
        offset += 0x14;
    }
}
#pragma pop
extern char lbl_8032FF6C[];
extern float sCurrentGameTime;
extern float floatMax(float, float);
extern float remapRange(float, float, float, float, float);
extern float clampFloat(float, float);
extern void *getSceneCallbackSingleton(void);
extern void fn_801662FC(void);
extern float evalFloatRamp(void *);
extern void advanceStateElapsed(void *);
extern void retargetFloatRamp(float *, float);
extern void setRandomGateTime(float *);
extern int hasTimeElapsed(float *);
extern float samplePingPongLfo(float *);
extern void updateEffectEntry(void *, void **);
extern float sCurrentGameTime, lbl_80561898, lbl_805618D0, lbl_805618E0, lbl_805618EC;
#pragma push
#pragma cplusplus on
#pragma processor 750
#pragma dont_inline on
#pragma use_lmw_stmw off
#pragma scheduling 603
extern "C" void fn_80166A24(void)
{
  unsigned char *object;
  int wasActive;
  unsigned char *var_r27;
  int var_r28;
  int var_r29;
  int var_r30;
  unsigned char *temp_r31;
  unsigned char *params;
  float time;
  float delta;
  float emptyValue;
  float previous;
  float firstValue;
  float amount;
  float stateValue;
  unsigned char active;
  if (!((int (*)(void)) isSystemReady)())
  {
    return;
  }
  wasActive = ((int (*)(void)) hasExceededTimeLimit)();
  gameClock = sCurrentGameTime;
  lbl_8055E31C = lbl_805618D0;
  if ((*(((unsigned char *) (&gTuningParams)) + 0x4D)) != 0)
  {
    lbl_8055E31C *= getSpeedRatio();
  }
  sPlayerProgressTimer = GetPlayerProgressTimer();
  if (((int (*)(void)) hasExceededTimeLimit)() && (!wasActive))
  {
    if (lbl_8055E328 != 0)
    {
      Abend_Log(lbl_8032FF6C);
    }
    for (var_r28 = 0, var_r27 = 0; var_r28 < (*((int *) (((unsigned char *) (*((unsigned char * volatile *) (&gAutomationList)))) + 4))); var_r27 += 0x88, var_r28++)
    {
      object = (*((unsigned char * volatile *) (*((unsigned char * volatile *) (&gAutomationList))))) + ((int) var_r27);
      time = GetRacerProgressTime((void *) ((int (*)(int)) getDeitySlot)(*((int *) object)));
      object[0x2C] = 1;
      *((float *) (object + 0x30)) = time;
    }

  }
  ((void (*)(void)) fn_801662FC)();
  params = (unsigned char *) (&gTuningParams);
  previous = lbl_80561898;
  emptyValue = lbl_805618D0;
  for (var_r30 = 0, var_r29 = 0; var_r30 < (*((int *) (((unsigned char *) (*((unsigned char * volatile *) (&gAutomationList)))) + 4))); var_r29 += 0x88, var_r30++)
  {
    temp_r31 = (*((unsigned char * volatile *) (*((unsigned char * volatile *) (&gAutomationList))))) + var_r29;
    object = (unsigned char *) ((int (*)(int)) getDeitySlot)(*((int *) temp_r31));
    updateEffectEntry(temp_r31, (void **) object);
    if ((*((void **) (temp_r31 + 0x58))) != 0)
    {
      time = GetRacerProgressTime(object);
      *((float *) (temp_r31 + 0x28)) = time;
      stateValue = samplePingPongLfo(*((float **) (temp_r31 + 0x58)));
      if (temp_r31[0x2C] != 0)
      {
        stateValue = *((float *) (temp_r31 + 0x30));
      }
      delta = time - stateValue;
      if (hasTimeElapsed((float *) (temp_r31 + 0x1C)))
      {
        firstValue = floatMax(lbl_8056189C, (*((float *) (params + 0x10))) - previous);
        ((void (*)(float *, float, float)) setRandomGateTime)((float *) (temp_r31 + 0x1C), firstValue, previous + (*((float *) (params + 0x10))));
        amount = remapRange(*((float *) (&gTuningParams)), *((float *) (params + 4)), *((float *) (params + 0xC)), *((float *) (params + 8)), delta);
        active = (time > (*((float *) (params + 0x18)))) && (time < (*((float *) (params + 0x1C))));
        temp_r31[5] = active;
        if (active)
        {
          amount = ((float (*)(float, float, float)) clampFloat)(amount, *((float *) (params + 0x20)), *((float *) (params + 0x24)));
        }
        retargetFloatRamp((float *) (temp_r31 + 8), (*((float *) (params + 0x54))) + (amount * lbl_8055E31C));
      }
      active = 0;
      if ((params[0x4C] != 0) && ((delta < (*((float *) (&gTuningParams)))) || (delta > (*((float *) (params + 4))))))
      {
        active = 1;
      }
      if (active)
      {
        advanceStateElapsed(*((void **) (temp_r31 + 0x58)));
      }
      active = delta > (*((float *) (params + 0x2C)));
      if ((delta > (*((float *) (params + 0x28)))) && hasTimeElapsed((float *) (temp_r31 + 0x20)))
      {
        if (active)
        {
          ((Dummy8016707C *) getSceneCallbackSingleton())->v5(*((int *) temp_r31), 1);
        }
        else
        {
          ((Dummy8016707C *) getSceneCallbackSingleton())->v5(*((int *) temp_r31), 0);
        }
        ((void (*)(float *, float, float)) setRandomGateTime)((float *) (temp_r31 + 0x20), lbl_805618EC, lbl_805618E0);
      }
      if (active)
      {
        retargetFloatRamp((float *) (temp_r31 + 0x34), lbl_805618D0);
      }
      else
      {
        retargetFloatRamp((float *) (temp_r31 + 0x34), lbl_8056189C);
      }
      *((float *) (temp_r31 + 0x24)) = evalFloatRamp(temp_r31 + 8);
      temp_r31[0x5D] = delta > (*((float *) (params + 0x34)));
      temp_r31[0x5C] = delta > (*((float *) (params + 0x30)));
      temp_r31[0x5E] = delta < (*((float *) (params + 0x38)));
      temp_r31[0x5F] = delta < (*((float *) (params + 0x40)));
      temp_r31[0x60] = delta < (*((float *) (params + 0x44)));
    }
    else
    {
      temp_r31[0x5C] = 0;
      temp_r31[0x5E] = 0;
      temp_r31[0x5D] = 0;
      temp_r31[0x5F] = 0;
      temp_r31[0x60] = 0;
      *((float *) (temp_r31 + 0x24)) = emptyValue;
      memset(temp_r31 + 0x64, 0, 0x24);
    }
  }

}
#pragma pop
/* Evaluate a float ramp at the current game clock: map the clock from the entry's input range into its output range with the normalized position clamped to [0,1]; return the output start if the input range is degenerate. */ float evalFloatRamp(void *entry) {
    float inputStart;
    float inputEnd;
    float outputStart;
    float outputEnd;
    float normalized;
    float t;
    /* Remap the global input from this entry's input range into its output range, clamping t to [0,1]; a degenerate range returns outStart. */
    inputEnd = *(float *)((char *)entry + 0xC);
    inputStart = *(float *)((char *)entry + 8);
    if ((float)__fabs(inputStart - inputEnd) <= s_floatEpsilon) return *(float *)entry;
    normalized = (gameClock - inputStart) / (inputEnd - inputStart);
    outputEnd = *(float *)((char *)entry + 4);
    outputStart = *(float *)entry;
    t = lbl_805618D0;
    t = (t < normalized) ? t : normalized;
    t = (t > lbl_8056189C) ? t : lbl_8056189C;
    return outputStart + t * (outputEnd - outputStart);
}

/* Advance this state object's elapsed time (+0xC) by one frame step. */
/* Advance the state object's elapsed-time field (+0xC) by one 60 Hz frame step. */ void advanceStateElapsed(void *state) {
    *(float *)((char *)state + 0xC) += FRAME_TIME_STEP;
}

/* Floats the LFO and the ramp helpers take from the small-data pool. */
#define CYCLE_FACTOR lbl_805618A0     /* 2.0f: up+down cycle = 2 * lfoPeriod */
#define FLOAT_ONE lbl_805618D0        /* 1.0f */
#define FLOAT_ZERO lbl_8056189C       /* 0.0f */
#define FLOAT_NEG_ONE lbl_805618F4    /* -1.0f */
#define SMOOTHSTEP_C1 lbl_805618F8    /* -2.0f / 3.0f: smoothstep(t) = -2t^3 + 3t^2 */
#define SMOOTHSTEP_C2 lbl_805618FC
#define CLOCK_EPSILON s_floatEpsilon    /* 2^-15: a time span at or below this is empty */

/* Retarget a time-based float ramp. The ramp stores {value, target, startTime, endTime, rate}
   in ramp[0..4]. If the target changes, advance toward it from the current interpolated
   value and recompute the end time from the remaining distance and rate. */
/* Retarget a {value,target,start,end,rate} float ramp, resuming from the current interpolated value. */ void retargetFloatRamp(float *ramp, float newTarget)
{
  float value;
  float startTime;
  float endTime;
  float oldValue;
  float oldTarget;
  float clampedT;
  float elapsedFrac;
  if (((float) __fabs(newTarget - ramp[1])) <= s_floatEpsilon)
  {
    return;
  }
  startTime = ramp[2];
  endTime = ramp[3];
  if (((float) __fabs(ramp[2] - endTime)) <= s_floatEpsilon)
  {
    value = ramp[0];
  }
  else
  {
    oldTarget = ((volatile float *) ramp)[1];
    oldValue = ramp[0];
    elapsedFrac = (gameClock - ramp[2]) / (endTime - ramp[2]);
    clampedT = FLOAT_ONE;
    clampedT = (clampedT < elapsedFrac) ? (clampedT) : (elapsedFrac);
    clampedT = (clampedT > FLOAT_ZERO) ? (clampedT) : (FLOAT_ZERO);
    value = oldValue + (clampedT * (oldTarget - oldValue));
  }
  ramp[1] = newTarget;
  ramp[0] = value;
  ramp[2] = gameClock;
  {
    double targetD = newTarget;
    double currentD = value;
    newTarget = ((float)currentD) - ((float)targetD);
    ramp[3] = gameClock + ((float)__fabs(newTarget) / ramp[4]);
  }
}

/* Arm a random future gate time: store the global clock plus a slot-3 random offset (range in the caller's float argument registers); hasTimeElapsed gates on it. */ void setRandomGateTime(float *outTime) {
#define gClock gameClock
    /* Store the global clock plus a slot-3 random offset; the caller passes the offset range in the incoming float argument registers. */
    *outTime = gClock + ((float (*)(int))randFloatInRange)(3);
#undef gClock
}

/* True once the global clock (gameClock) has passed the deadline stored at *time. */ int hasTimeElapsed(float *time) {
    /* True once the global clock (gameClock) has passed *time. */
    return gameClock > *time;
}

extern double fmodThunk(float, float, float);
extern float lbl_805618A0, lbl_805618F4, lbl_805618F8, lbl_805618FC;
#pragma push
#pragma optimization_level 2
#pragma scheduling on
float samplePingPongLfo(float * __restrict params) {
    /* Compute a smooth ping-pong interpolation between params[0] and params[1]
     * over time, using params[2] as the half-period and params[3] as the phase offset. */
    float period = 2.0f * params[2];
    float elapsed = gameClock - params[3];
    float phase;
    float eased;
    float start;
    float end;
    float cubicTerm;
    float quadraticTerm;
    phase = (float)fmodThunk(elapsed, period, 2.0f);
    if (phase > params[2]) {
        phase = 2.0f * params[2] - phase;
    }
    phase /= params[2];
    if (phase < lbl_805618F4) {
        eased = lbl_805618F4;
    } else if (phase > lbl_805618D0) {
        eased = lbl_805618D0;
    } else if (phase > lbl_8056189C) {
        cubicTerm = lbl_805618F8 * phase;
        quadraticTerm = lbl_805618FC * phase;
        cubicTerm *= phase;
        quadraticTerm *= phase;
        cubicTerm = phase * cubicTerm;
        eased = cubicTerm + quadraticTerm;
    } else {
        cubicTerm = lbl_805618F8 * phase;
        quadraticTerm = lbl_805618FC * phase;
        cubicTerm *= phase;
        quadraticTerm *= phase;
        cubicTerm = phase * cubicTerm;
        eased = cubicTerm - quadraticTerm;
    }
    end = params[1];
    start = params[0];
    return start + eased * (end - start);
}

#pragma push
#pragma cplusplus on
extern int isArenaSlotAvailable(void);
extern void *claimFreeRoleEntry(int);
extern float lbl_805618A0, lbl_805618DC, lbl_805618E0, lbl_805618E4;
extern "C" void updateEffectEntry(void *effectEntry, register void **racerObject) {
    /* Update this effect entry's active slot and schedule its next event times:
       release and randomize when inactive, or claim a free slot (when allowed)
       and randomize its times. */
    Entry8016707C *entry = (Entry8016707C *)effectEntry;
    void *slot;
    float randMin;
    float randMax;
    float randValue;
    float scheduledTime;
    float nextRandValue;

    if (entry->unk4 != 0) {
        return;
    }

    getVehicleSlotIndex(-1);
    if (isArenaSlotAvailable() == 0) {
        slot = entry->unk58;
        if (slot != 0) {
            *(int *)((char *)slot + 0x10) = -1;
        }
        entry->unk58 = (void *)0;
        randValue = ((float (*)(int, float, float))randFloatInRange)(3, 2.0f, 5.0f);
        randMax = lbl_805618E0;
        scheduledTime = gameClock + randValue;
        randMin = lbl_805618DC;
        entry->unk1C = scheduledTime;
        nextRandValue = ((float (*)(int, float, float))randFloatInRange)(3, randMin, randMax);
        entry->unk20 = gameClock + nextRandValue;
        return;
    }

    if (entry->unk58 != 0) {
        return;
    }

    if (((Dummy8016707C *)racerObject)->v2()->unk24 != 0) {
        return;
    }

    slot = claimFreeRoleEntry(entry->unk0);
    {
        void *oldSlot = entry->unk58;
        if (oldSlot != 0) {
            *(int *)((char *)oldSlot + 0x10) = -1;
        }
    }
    entry->unk58 = slot;
    randValue = ((float (*)(int, float, float))randFloatInRange)(3, lbl_805618A0, lbl_805618E4);
    randMax = lbl_805618E0;
    scheduledTime = gameClock + randValue;
    randMin = lbl_805618DC;
    entry->unk1C = scheduledTime;
    nextRandValue = ((float (*)(int, float, float))randFloatInRange)(3, randMin, randMax);
    entry->unk20 = gameClock + nextRandValue;
}

#pragma pop
/* RealName: Unknown_GetByte5C
 * If the global state is valid, returns the byte at offset +0x5C of the
 * arg0-th 0x88-byte entry in the array pointed to by gAutomationList->items;
 * otherwise returns 0. */
unsigned char getAutomationFlag5C(int index) {
    void *holder;
    if (!((int (*)(void))isSystemReady)()) {
        return 0;
    }
    holder = *(void **)&gAutomationList;
    return *((unsigned char *)((char *)*(void **)holder + index * 0x88 + 0x5C));
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
#pragma optimization_level 2
/* Computes a per-vehicle adjustment factor from the entry's physics record: when the system is ready and both gates pass it derives a delta from the registered vehicle or the AI truck slot, adds it to the record's value and stores it at +0x74; otherwise it stores 0 and returns 1.0. */ extern "C" float computeVehicleFactor(int arg0) {
    /* Compute and return a per-entry value: adjust by a context-dependent delta when gates pass, else store 0 and return base. */
    extern int pointInContainer(void *, float, float);
    extern float lbl_80561900;
    extern float lbl_80561904;
    extern float lbl_80561908;
    extern float lbl_8056190C;
    extern double lbl_80561910;
    class Obj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void *getData();
    };
    register int offset;
    int result;
    float gate1;
    float gate2;
    register void *record;
    void *state;
    void *other;
    void *object;
    float threshold;
    float value;
    float f2;
    float f1;
    float f0;
    float delta;

    if (((int (*)(void))isSystemReady)() != 0) {
        record = *(void **)&gAutomationList;
        threshold = *(float *)((char *)&gTuningParams + 0x0c) - lbl_80561900;
        offset = arg0 * 0x88;
        record = (char *)(*(void **)record) + offset;
        value = *(float *)((char *)record + 0x24);
        gate1 = (float)(value > threshold);
        f0 = *(float *)((char *)&gTuningParams + 0x64);
        f1 = *(float *)((char *)record + 0x28);
        gate2 = (float)(f1 < f0);
        delta = lbl_8056189C;
        if (gate1 != delta && gate2 != delta) {
            if (*(void **)&gRegionContainer != 0) {
                other = ((void *(*)(int))getRegisteredObject)(arg0);
                if (*(void **)&gRegionContainer != 0) {
                    result = pointInContainer(*(void **)&gRegionContainer,
                                         *(float *)((char *)other + 0x60),
                                         *(float *)((char *)other + 0x68));
                    if (result != 0)
                        delta = lbl_80561898;
                }
            } else {
                object = (void *)((int (*)(int))getDeitySlot)(arg0);
                other = ((Obj *)object)->getData();
                other = *(void **)((char *)other + 4);
                f2 = *(float *)((char *)other + 0x24);
                f1 = lbl_8056189C;
                f0 = (f2 - f1) / lbl_80561904;
                f2 = lbl_805618D0;
                f2 = (f2 < f0) ? f2 : f0;
                f0 = lbl_8056189C;
                f2 = (f2 > f0) ? f2 : f0;
                delta = lbl_80561908 + f2 * lbl_8056190C;
            }
            value += delta;
            state = *(void **)&gAutomationList;
            *(float *)((char *)(*(void **)state) + offset + 0x74) = delta;
        } else {
            *(float *)((char *)record + 0x74) = lbl_8056189C;
        }
        return value;
    }
    return lbl_805618D0;
}
#pragma pop

extern float lbl_805618A0, lbl_8056189C, lbl_805618D0;
extern float lbl_805618F4, lbl_805618F8, lbl_805618FC;

/* One automation entry of the effect list whose holder is gAutomationList (0x88 bytes
 * each; fn_801663C8 allocates the list, initAutomationEntry fills the fields below).
 * Only the fields read here are named. */
typedef struct LfoEntry {
    char pad_00[0x34];
    float fadeStartValue; /* +0x34 value before / without the fade */
    float fadeEndValue;   /* +0x38 value once the fade is over */
    float fadeStartTime;  /* +0x3C fade start on the gameClock clock */
    float fadeEndTime;    /* +0x40 fade end; equal to the start means no fade */
    float unk44;          /* +0x44 */
    float lfoMin;         /* +0x48 LFO output at its lowest point */
    float lfoMax;         /* +0x4C LFO output at its highest point */
    float lfoPeriod;      /* +0x50 length of one ramp; a full cycle is twice this */
    float lfoPhase;       /* +0x54 clock the LFO was started at */
} LfoEntry;

#pragma push
#pragma scheduling invalid_target
#pragma processor 750
#pragma use_lmw_stmw off
/* Sample an automation entry's triangle LFO into *lfoOut and return its fade weight, both zero while the automation list is off. */ float sampleAutomationEntry(int entryIndex, float *lfoOut) {
    /* Sample automation entry `entryIndex` on the gameClock clock: *lfoOut gets
     * its triangle LFO, smoothed with smoothstep and scaled into [+0x48, +0x4C],
     * and the return value is the entry's fade weight, interpolated from +0x34 to
     * +0x38 across +0x3C..+0x40. Both are 0 while the automation list is off. */
    void *holder;
    LfoEntry *entry;
    float ramp, shape, cycleFactor, fadeStart, fadeEnd, fadeFrom, fadeTo;
    float mix, elapsed, phaseStart, period2, clock, term1, term2, lfoFrom, lfoTo, idleValue;

    if (((int (*)(void))isSystemReady)()) {
        holder = *(void **)&gAutomationList;
        entry = (LfoEntry *)((char *)*(void **)holder + entryIndex * 0x88);
        cycleFactor = CYCLE_FACTOR;
        clock = gameClock;
        period2 = entry->lfoPeriod;
        phaseStart = entry->lfoPhase;
        period2 = cycleFactor * period2;
        clock -= phaseStart;
        ramp = fmodThunk(clock, period2, cycleFactor); /* fmod into one up/down cycle */

        if (ramp > entry->lfoPeriod)
            ramp = CYCLE_FACTOR * entry->lfoPeriod - ramp; /* second half ramps back down */
        ramp /= entry->lfoPeriod;

        shape = FLOAT_NEG_ONE;
        if (ramp < shape) {
            shape = FLOAT_NEG_ONE;
        } else if (ramp > FLOAT_ONE) {
            shape = FLOAT_ONE;
        } else if (ramp > FLOAT_ZERO) {
            term1 = SMOOTHSTEP_C1 * ramp;
            term2 = SMOOTHSTEP_C2 * ramp;
            term1 *= ramp;
            term2 *= ramp;
            term1 = ramp * term1;
            shape = term1 + term2;
        } else {
            term1 = SMOOTHSTEP_C1 * ramp;
            term2 = SMOOTHSTEP_C2 * ramp;
            term1 *= ramp;
            term2 *= ramp;
            term1 = ramp * term1;
            shape = term1 - term2;
        }

        lfoTo = entry->lfoMax;
        lfoFrom = entry->lfoMin;
        *lfoOut = lfoFrom + shape * (lfoTo - lfoFrom);

        fadeEnd = entry->fadeEndTime;
        fadeStart = entry->fadeStartTime;
        if ((float)__fabs(fadeStart - fadeEnd) <= CLOCK_EPSILON)
            return entry->fadeStartValue;

        fadeTo = entry->fadeEndValue;
        fadeFrom = entry->fadeStartValue;
        mix = FLOAT_ONE;
        elapsed = (gameClock - fadeStart) / (fadeEnd - fadeStart);
        if (mix < elapsed) {
            mix = FLOAT_ONE;
        } else {
            mix = elapsed;
        }
        if (mix > FLOAT_ZERO) {
            mix = mix;
        } else {
            mix = FLOAT_ZERO;
        }
        return fadeFrom + mix * (fadeTo - fadeFrom);
    }

    idleValue = FLOAT_ZERO;
    *lfoOut = idleValue;
    return idleValue;
}
#pragma pop
/* Returns byte +0x5D of automation entry `index`, or 0 while the automation
 * system is not ready. */
unsigned char getAutomationEntryByte5D(int index) {
    void *state;
    if (!((int (*)(void))isSystemReady)())
        return 0;
    state = *(void **)&gAutomationList;
    return *((unsigned char *)((char *)*(void **)state + index * 0x88 + 0x5D));
}

/* Returns the byte at offset 0x5E of the indexed 0x88-byte entry, or 0 if unavailable. */
unsigned char getAutomationByte5E(int index) {
    void *list;
    if (!((int (*)(void))isSystemReady)())
        return 0;
    list = *(void **)&gAutomationList;
    return *((unsigned char *)((char *)*(void **)list + index * 0x88 + 0x5E));
}

/* Returns byte +0x5F of automation entry `index` -- the entry's "delta below
 * the tree_destroy_lon tuning threshold" gate flag -- or 0 while the automation
 * system is not ready. */
unsigned char getAutomationEntryByte5F(int index) {
    void *entry;
    if (!((int (*)(void))isSystemReady)()) {
        return 0;
    }
    entry = *(void **)&gAutomationList;
    return *((unsigned char *)((char *)*(void **)entry + index * 0x88 + 0x5F));
}

/* Returns byte +0x60 of automation entry `index` -- the entry's fifth "below
 * gate" flag, set by initAutomationEntries when delta < tuning param +0x44 -- or 0
 * while the automation system is not ready. */
unsigned char getAutomationEntryByte60(int index) {
    void *state;
    if (!((int (*)(void))isSystemReady)())
        return 0;
    state = *(void **)&gAutomationList;
    return *((unsigned char *)((char *)*(void **)state + index * 0x88 + 0x60));
}

extern float gContestTotalTime;

extern char lbl_8032FF8C[];
extern char lbl_8032FFC4[];
#pragma push
#pragma processor 750
/* Once per session, log an "orbit" warning when the remaining time is under the turtle threshold and the projected finish time (target progress minus current, over the rate threshold) exceeds it. */ void warnPlayerCannotFinish(float remainingTime) {
    /* Warn once if the player cannot possibly finish within the given remaining time
     * (based on orbit/turtle timing thresholds in gTuningParams and current progress). */
    float projectedFinishTime;
    if (!gFinishWarningShown && remainingTime < *(float *)((char *)&gTuningParams + 0x5C)) {
        projectedFinishTime = (gContestTotalTime - GetPlayerProgressTimer()) / *(float *)((char *)&gTuningParams + 0x60);
        if (projectedFinishTime > remainingTime) {
            Abend_Log(lbl_8032FF8C);
            Abend_Log(lbl_8032FFC4, remainingTime, projectedFinishTime);
            gFinishWarningShown = 1;
        }
    }
}
#pragma pop
/* Returns whether the +0x28 float of the indexed 0x88-byte automation entry
 * (from the gAutomationList effect list) is below the timing threshold at
 * gTuningParams+0x68. */
/* Returns whether automation entry `entryIndex` is falling behind: its last known progress time (+0x28) is under the "rj_plon" tuning threshold at gTuningParams+0x68. Gates the path-following assist for a lagging racer. */ int isRacerProgressBelowThreshold(int entryIndex) {
    unsigned char **list = *(unsigned char ***)&gAutomationList;
    int entryOffset = entryIndex * 0x88;
    unsigned char *entries = *list;
    return *(float *)(entries + entryOffset + 0x28) <
           *(float *)((char *)&gTuningParams + 0x68);
}
#pragma pop
/* Return the orbit-config flag byte at gTuningParams+0x4E, just before the turbo-enabled throttle threshold. */
/* Return the orbit-config tuning flag byte at gTuningParams+0x4E. */ unsigned char getOrbitTuningFlag(void) { return *((unsigned char *)&gTuningParams + 0x4E); }
/* Return whether the given throttle exceeds the turbo_enabled_throttle tuning threshold at gTuningParams+0x50 (turbo engages). */ int throttleExceedsTurboThreshold(float throttle) {
    /* Return whether the given throttle exceeds the orbit config's
     * "turbo_enabled_throttle" threshold at gTuningParams+0x50 (turbo engages). */
    return throttle > *(float *)((char *)&gTuningParams + 0x50);
}
#pragma pop
extern float lbl_805618EC;
extern float lbl_805618D8;
extern float lbl_805618DC;
extern float lbl_805618E0;
extern float gameClock;

extern float randFloatInRange(int, float, float, float);
extern void freeNewArrayBlock(void *);
extern void destroyResourceContainer(void);
extern unsigned char gAutomationList;
extern unsigned char gRegionContainer;
