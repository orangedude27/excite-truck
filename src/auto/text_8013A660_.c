// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char gAiSkillSpeedTableBuilt;
extern int difficultyPrefixes[3];
extern char gAiSkillSpeedTable[];
typedef struct { int row; float frac; } StageTableRow;
extern char STR_UNRECOGNIZED_AI_STRENGTH[];
extern char lbl_8032C364[];
extern const float DEFAULT_ELEMENT_VALUE;
extern float aiDefaultSpeedBase;
extern float lbl_80561448;
extern float aiDefaultSpeedStep;
extern float aiSpeedFactor;
extern char aiSpeedUseFallback;
extern float getAiConfigFloat(float *, float);
extern float getJitteredElementTime(int, int);
extern int gameStrcat(char *, const char *);
extern int getDifficultyPrefix(int);
extern int Abend_Panic(char *, ...);
extern char STR_AI_TABLE_MISSING_ELEMENT[];
extern char speedFactorKey[];
extern char skillRangeKey[];
extern void *getContestSlotEntry(int);
extern void *getEveRecord(int);
extern float defaultSkillRange;
extern float defaultSpeedFactor;
extern char srdElementSuffix;
extern char sfdElementSuffix;
extern int readInterpolatedSkillSpeed(void *, void *, void *, void *);
extern int isAlternateModeEnabled(void);
extern void Abend_Log(char *, ...);
extern float getStageElementDelta(void *, void *, void *, void *);
extern int *getSceneState(void);
extern int getAiCarCount(void);
extern void getGhostState(void);
extern void *getCarDef(int);
extern int getCarDefCount(void *);
extern int randomIntInRange(int, int, int);
extern void qsort(void *, int, int, int (*)(void *, void *));
typedef struct { int pad[3]; int (*m_fn)(void); } unkVtable;
typedef struct { int pad[7]; int (*m_fn)(void); } unkVtable7;
typedef struct { int pad[9]; float (*m_float)(char *); } unkVtableFloat;
#pragma scheduling invalid_target
#pragma cplusplus on
/* Warn (Abend_Panic) that table tableName has no element elementName when the AI table's f1 vslot check returns 0. */ extern "C" void reportMissingElement(void *aiTable, char *elementName, char *tableName) {
    struct Dummy {
        virtual int f0();
        virtual int f1();
    };
    /* Reports an error if the vtable check fails (f1 returns 0). */
    if (((Dummy *)aiTable)->f1() == 0) {
        Abend_Panic(STR_AI_TABLE_MISSING_ELEMENT, tableName, elementName);
    }
}
#pragma cplusplus reset
#pragma scheduling on
/* qsort comparator for 12-byte {idx, carId, jitter} entries: order by the jitter score at +8. */ int compareAiCarJitterScore(void *a, void *b) {
    /* qsort comparator for 12-byte rank entries: order by the int score at +8. */
    return *(int *)((char *)a + 8) - *(int *)((char *)b + 8);
}

int getDifficultyPrefix(int difficultyIndex) {
    int prefixes[3];
    int *cursor = difficultyPrefixes;
    /* Returns the difficulty prefix string ("easy_", "medium_" or "hard_") for the given index. */
    prefixes[0] = *cursor++;
    prefixes[1] = *cursor++;
    prefixes[2] = *cursor;
    return prefixes[difficultyIndex];
}

#pragma push
#pragma inline_depth(0)
char *buildDifficultyElementName(char *dest, int difficultyIndex, const char *elementName) {
    /* Write the difficulty prefix for difficultyIndex ("easy_", "medium_" or "hard_")
       followed by the element name into dest; return dest. */
    strcpy(dest, (char *)getDifficultyPrefix(difficultyIndex));
    gameStrcat(dest, elementName);
    return dest;
}
#pragma pop

#pragma dont_inline buildDifficultyElementName
#pragma cplusplus on
/* Return 1 if the parameter table `table` holds any of the three difficulty-
 * prefixed variants ("easy_", "medium_", "hard_", built by buildDifficultyElementName) of
 * `elementSuffix`, or 0 when none of the three exists. */
/* Returns 1 when the parameter table has any difficulty-prefixed variant of the element suffix, or 0 if none exists. */ extern "C" int hasDifficultyElement(unkVtable **parameterTable, int suffixId) {
    struct ParamTable {
        virtual int f0();
        virtual int hasElement(char *);
    };
    char candidateName[0x20];
    int prefixIndex = 0;
    do {
        char *name = ((char *(*)(char *, int, int))buildDifficultyElementName)(candidateName, prefixIndex, suffixId);
        if (((ParamTable *)parameterTable)->hasElement(name) != 0)
            return 1;
        prefixIndex++;
    } while (prefixIndex < 3);
    return 0;
}
#pragma cplusplus reset
#pragma push
#pragma scheduling invalid_target
/* Report each of the three difficulty name variants (easy_/medium_/hard_ + nameSuffix) as missing elements of tableName's AI table. */
void reportMissingDifficultyElements(unkVtable **aiTable, char *nameSuffix, char *tableName) {
    char buffer[0x20];
    int i = 0;
    do {
        char *name = ((char *(*)(char *, int, int))buildDifficultyElementName)(buffer, i, (int)nameSuffix);
        ((void (*)(unkVtable **, char *, char *))reportMissingElement)(aiTable, name, tableName);
        i++;
    } while (i < 3);
}
#pragma pop
extern char speedFactorKey[];
extern char skillRangeKey[];
#pragma cplusplus on
extern "C" int readPlainSkillSpeed(float *outValues, void *reader) {
    /* Skill-table reader: slot 0x0C = has-key, slot 0x24 = get-float-by-key. */
    class SkillTableReader {
    public:
        virtual void v1();
        virtual int check(char *);
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual float get(char *);
    };
    /* Read "skill_range" and "speed_factor" for the current difficulty into outValues[0..1]; return nonzero if "speed_factor" is present. */
    int hasValue = ((SkillTableReader *)reader)->check(speedFactorKey);
    if (hasValue != 0) {
        outValues[0] = ((SkillTableReader *)reader)->get(skillRangeKey);
        outValues[1] = ((SkillTableReader *)reader)->get(speedFactorKey);
    }
    return hasValue;
}

#pragma push
#pragma processor 750
#pragma cplusplus on
extern "C" float getInterpolatedElement(void *table, int elementName, int difficultyIndex, float fraction) {
    /* Interpolate a table float between two difficulty levels: build the
     * "easy_"/"medium_"/"hard_" names for elementName at difficultyIndex and
     * difficultyIndex + 1 (via buildDifficultyElementName), read both through the
     * table's vtable slot 0x24 (get float by name), then lerp:
     * lower + fraction * (upper - lower). */
    class LocalVtable {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual float get(char *);
    };
    char lowerName[0x20];
    char upperName[0x20];
    float lowerValue;
    float upperValue;
    upperValue = ((LocalVtable *)table)->get(
        ((char *(*)(char *, int, int))buildDifficultyElementName)(upperName, difficultyIndex + 1, elementName));
    lowerValue = ((LocalVtable *)table)->get(
        ((char *(*)(char *, int, int))buildDifficultyElementName)(lowerName, difficultyIndex, elementName));
    return lowerValue + fraction * (upperValue - lowerValue);
}
#pragma pop

/* Offsets of the strings in the block at STR_AI_TABLE_MISSING_ELEMENT (the first one is the
   warning reportMissingElement prints when a table has no element). */
#define AI_STR_NO_ELEMENT 0x00 /* "AI: Warning: table \"%s\" has no element \"%s\"" */
#define AI_STR_NO_GHOST 0x40   /* "AI: Warning: No ghost data." */
#define AI_STR_SPEED_FACTOR 0x48 /* "speed_factor" */
#define AI_STR_SKILL_RANGE 0x58  /* "skill_range" */
#define AI_STR_EASY_SKILL_RANGE 0x64 /* "easy_skill_range" */
#define AI_STR_CONTEST_TABLE 0x78 /* "Contest Table" */
#define AI_STR_EVE_TABLE 0x88     /* "Eve Table" */
#define AI_STR_NO_SKILL 0x94 /* "skill: !! !! no skill for this contest !! !!" */
/* The three difficulty prefixes buildDifficultyElementName puts in front of an element name:
   difficultyPrefixes = {"easy_", "medium_", "hard_"}. */
#pragma push
#pragma scheduling invalid_target
extern "C" void getContestSkillSpeed(float *skillSpeed, int *entry) {
    /* AI skill and speed for one opponent: skillSpeed[0] = skill_range and
     * skillSpeed[1] = speed_factor, read from the contest/event tables.
     *
     * entry[0] indexes the scene records (getContestSlotEntry, 0x28 bytes each); the id
     * at +4 of that record picks an event record (getEveRecord, 0x84 or 0x88
     * bytes each).  The contest table is the scene record's +0x20 and the event
     * table the event record's +0x80.  Each can supply the pair two ways:
     * readPlainSkillSpeed reads the plain "speed_factor"/"skill_range" elements, and
     * readInterpolatedSkillSpeed interpolates them when the table has "easy_skill_range"
     * (getStageTableRow turns entry[3], the race stage, into the row/fraction pair
     * that lerps between the "easy_"/"medium_"/"hard_" elements - getInterpolatedElement).
     * If none of the four lookups finds anything, fall back to the defaults
     * (skill_range 0.05, speed_factor 1.5) and print the "no skill for this
     * contest" warning.  Then, unless the isAlternateModeEnabled mode flag is set, the
     * stage-scaled "srd" and "sfd" adjustments (skill-range and speed-factor
     * deltas, 0.0 when the contest table has none) are added on. */
    char *strings = STR_AI_TABLE_MISSING_ELEMENT;
    void *contestRecord = getContestSlotEntry(*entry);
    void *eventRecord = getEveRecord(*(int *)((char *)contestRecord + 4));

    if (((int (*)(float *, void *, void *))readPlainSkillSpeed)(skillSpeed, *(void **)((char *)contestRecord + 0x20), strings + AI_STR_CONTEST_TABLE) == 0 &&
        ((int (*)(float *, void *, void *))readPlainSkillSpeed)(skillSpeed, *(void **)((char *)eventRecord + 0x80), strings + AI_STR_EVE_TABLE) == 0 &&
        readInterpolatedSkillSpeed(skillSpeed, *(void **)((char *)contestRecord + 0x20), entry, strings + AI_STR_CONTEST_TABLE) == 0 &&
        readInterpolatedSkillSpeed(skillSpeed, *(void **)((char *)eventRecord + 0x80), entry, strings + AI_STR_EVE_TABLE) == 0) {
        float factor;
        float range;
        range = defaultSkillRange;
        factor = defaultSpeedFactor;
        skillSpeed[0] = range;
        skillSpeed[1] = factor;
        Abend_Log(strings + AI_STR_NO_SKILL);
    }

    if (isAlternateModeEnabled() == 0) {
        skillSpeed[0] += getStageElementDelta(*(void **)((char *)contestRecord + 0x20), &srdElementSuffix, strings + AI_STR_CONTEST_TABLE, entry);
        skillSpeed[1] += getStageElementDelta(*(void **)((char *)contestRecord + 0x20), &sfdElementSuffix, strings + AI_STR_CONTEST_TABLE, entry);
    }
}
#pragma pop

#pragma cplusplus off
void getStageTableRow(int *outRow, float *outFraction, int raceStage);
float getInterpolatedElement(void *, int, int, float);
#pragma cplusplus on
extern "C" int readInterpolatedSkillSpeed(void *skillSpeed, void *reader, void *entry, void *tableName) {
    /* Read "skill_range"/"speed_factor" interpolated across difficulties when the table
     * has "easy_skill_range": getStageTableRow turns the race stage (entry[3]) into a
     * difficulty index and fraction, and getInterpolatedElement lerps each element
     * between adjacent difficulties. Returns nonzero if "easy_skill_range" is present.
     * (tableName is passed by the caller but unused; keys come from the STR_AI_TABLE_MISSING_ELEMENT block.) */
    struct LocalVtable {
        virtual void v0();
        virtual int check(char *);
    };
    char *strings = STR_AI_TABLE_MISSING_ELEMENT;
    int hasValue;
    int difficultyIndex;
    float fraction;
    hasValue = ((LocalVtable *)reader)->check(strings + AI_STR_EASY_SKILL_RANGE);
    if (hasValue != 0) {
        getStageTableRow(&difficultyIndex, &fraction, *(int *)((char *)entry + 0xC));
        *(float *)skillSpeed = ((float (*)(void *, int, int, float))getInterpolatedElement)(reader, (int)(strings + AI_STR_SKILL_RANGE), difficultyIndex, fraction);
        *(float *)((char *)skillSpeed + 4) = ((float (*)(void *, int, int, float))getInterpolatedElement)(reader, (int)(strings + AI_STR_SPEED_FACTOR), difficultyIndex, fraction);
    }
    return hasValue;
}
#pragma cplusplus off
extern void *getContestSlotEntry(int);
extern void *getEveRecord(int);
extern int hasDifficultyElement(unkVtable **, int);
extern void reportMissingDifficultyElements(unkVtable **, char *, char *);
extern float getInterpolatedElement(void *, int, int, float);
extern void getStageTableRow(int *, float *, int);
extern char sRttSpeedFactorParam[];
float getStageElementDelta(void *, void *, void *, void *);
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void setDriverSpeedFactor(int *__restrict params) {
    /* Look up the contest entry in params[0] and set its AI driver target's
       "rtt_speed_factor" parameter to aiDefaultSpeedBase. */
    struct Target {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8(char *, float);
    };
    int entryId = *params;
    void *entry = getContestSlotEntry(entryId);
    void *owner = getEveRecord(*(int *)((char *)entry + 4));
    Target *target = *(Target **)((char *)owner + 0x80);
    target->f8(sRttSpeedFactorParam, aiDefaultSpeedBase);
}
extern int *getSceneState(void);
extern int getAiCarCount(void);
extern void getGhostState(void);
extern void *getCarDef(int);
extern int getCarDefCount(void *);
extern int randomIntInRange(int, int, int);
extern void qsort(void *, int, int, int (*)(void *, void *));
extern int compareAiCarJitterScore(void *, void *);
extern "C" int *getSceneState(void);
extern "C" int getAiCarCount(void);
extern "C" void getGhostState(void);
extern "C" void *getCarDef(int);
extern "C" int getCarDefCount(void *);
extern "C" int randomIntInRange(int, int, int);
extern "C" void qsort(void *, int, int, int (*)(void *, void *));
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
extern "C" void fn_8013AC78(int arg0, int *arg1) {
    struct VObj {
        virtual void v08();
        virtual int hasProp(const char *);
        virtual void v10();
        virtual void v14();
        virtual void v18();
        virtual void v1c();
        virtual void v20();
        virtual float getProp(const char *);
    };
    char *base = STR_AI_TABLE_MISSING_ELEMENT;
    struct Entry { int idx; int key; int score; } es[8];
    int pr[100];
    float sp8[2];
    float f31;
    int *a;
    int count, n, i, pairs;
    int *q;
    int *pp;
    a = getSceneState();
    count = getAiCarCount();
    getGhostState();
    if (arg0 == 0) {
        getContestSkillSpeed(sp8, a);
    } else {
        Abend_Log(base + 0xD8, ((float *)arg0)[1], ((float *)arg0)[0]);
        sp8[0] = ((float *)arg0)[0];
        sp8[1] = ((float *)arg0)[1];
    }
    *(float *)(gAiSkillSpeedTable + 0x48) = ((float (*)(int *))setDriverSpeedFactor)(a);
    *(float *)gAiSkillSpeedTable = sp8[1];
    n = getCarDefCount(gAiSkillSpeedTable);
    pp = pr;
    for (i = 0; i < n; i++) {
        int *p = (int *)getCarDef(i);
        pp[0] = p[1];
        pp[1] = p[0x12];
        pp += 2;
    }
    pairs = i;
    q = (int *)es;
    for (int k = 0; k < count; k++) {
        int j;
        q[0] = k;
        q[1] = *arg1;
        q[2] = randomIntInRange(3, -2, 2);
        for (pp = pr, j = 0; j < pairs; pp += 2, j++) {
            if (q[1] == *pp) {
                q[2] += pr[j * 2 + 1];
                break;
            }
        }
        q += 3;
        arg1++;
    }
    qsort(es, count, 12, compareAiCarJitterScore);
    f31 = aiDefaultSpeedBase;
    if ((float)(count - 1) > f31) f31 = (float)(count - 1);
    for (int k = 0; k < count; k++) {
        float d = (float)k / f31;
        *(float *)(gAiSkillSpeedTable + es[k].idx * 8 + 8) = *(float *)gAiSkillSpeedTable - d * sp8[0];
    }
    q = (int *)es;
    for (int k = 0; k < count; k++) {
        q[2] += randomIntInRange(3, -2, 2);
        q += 3;
    }
    qsort(es, count, 12, compareAiCarJitterScore);
    for (int k = 0; k < count; k++) {
        float d = (float)k / f31;
        *(float *)(gAiSkillSpeedTable + es[k].idx * 8 + 0xC) = *(float *)gAiSkillSpeedTable - d * sp8[0];
    }
    {
        void *obj;
        q = (int *)es;
        for (int k = 0; k < count; k++) {
            VObj *vobj;
            char *r;
            int idx, has;
            int j;
            obj = 0;
            for (pp = pr, j = 0; j < pairs; pp += 2, j++) {
                if (*pp == q[1])
                    obj = getCarDef(j);
            }
            vobj = *(VObj **)((char *)obj + 0x58);
            idx = q[0];
            has = vobj->hasProp(base + 0xF4);
            if (has != 0) {
                vobj = *(VObj **)((char *)obj + 0x58);
                *(float *)(gAiSkillSpeedTable + idx * 8 + 8) = sp8[1] * vobj->getProp(base + 0xF4);
            }
            vobj = *(VObj **)((char *)obj + 0x58);
            if (vobj->hasProp(base + 0x10C) != 0) {
                vobj = *(VObj **)((char *)obj + 0x58);
                r = gAiSkillSpeedTable + idx * 8;
                *(float *)(r + 0xC) = sp8[1] * vobj->getProp(base + 0x10C);
                if (has == 0)
                    *(float *)(r + 8) = *(float *)(r + 0xC);
            }
            q += 3;
        }
    }
}

#pragma pop
#pragma cplusplus off
#pragma scheduling on
/* Debug printf stub (no-op). */
void DBPrintf_8013B490(const char *format, ...) {
#pragma unused(format)
}

extern void fn_8013AC78(int, int *);
extern void addFloatSliderRow(int, int, float, float, float);
extern char lbl_8032C358[];
extern float lbl_80561450;
extern float lbl_80561454;
extern float defaultSkillRange;
/* Collects per-entry values from the source data, applies them, then initializes
 * the drone-speed state/parameters. */
/* Collects each 0x78-byte entry's value from the contest definition, builds the AI skill/speed table from them, adds its slider row and raises the table-rebuilt flags. */ void buildAiSkillSpeedTable(void *contestDef) {
    int entryValues[10];
    char *entryCursor = (char *)contestDef;
    int *out = entryValues;
    int index = 0;
    int entryValue;
    while (index < *(int *)((char *)contestDef + 0x3C0)) {
        entryValue = *(int *)(entryCursor + 0x68);
        entryCursor += 0x78;
        index++;
        *out = entryValue;
        out++;
    }
    fn_8013AC78(0, entryValues);
    aiSpeedFactor = aiDefaultSpeedBase;
    addFloatSliderRow((int)(void *)lbl_8032C358, (int)(void *)&aiSpeedFactor,
                lbl_80561450, lbl_80561454, defaultSkillRange);
    gAiSkillSpeedTableBuilt = 1;
    aiSpeedUseFallback = 0;
}

/* Clear the AI skill/speed table-rebuilt flag (gAiSkillSpeedTableBuilt) during AI teardown (shutdownAiCarInfo). */ void clearAiSkillSpeedTableBuilt(void) {
    /* Clear the flag raised by buildAiSkillSpeedTable when it builds the AI skill/speed table;
       called during subsystem teardown (shutdownAiCarInfo). */
    gAiSkillSpeedTableBuilt = 0;
}

#pragma scheduling invalid_target
/* Return the address of the entryIndex-th 8-byte (skill-range, speed-factor) pair in gAiSkillSpeedTable, past its 8-byte header. */ void *getAiSkillSpeedEntry(int entryIndex) {
    /* Return the address of the index-th 8-byte entry in the AI skill/speed
       table gAiSkillSpeedTable (an 8-byte header followed by entries of two floats:
       a skill-range value and a speed-factor value). */
    return gAiSkillSpeedTable + 8 + entryIndex * 8;
}
#pragma scheduling on
extern void **getDeitySlotThunk(void);
extern void *findIdealExtTimingExt(int);
extern float lbl_80561430;
#pragma cplusplus on
extern "C" float getIdealExtTiming(void) {
    /* Return the base timing from the current object's IDEAL_EXT_TIMING resource extension, or 60.0 by default. */
    class Obj {
    public:
        virtual void v0() {}
        virtual void v1() {}
        virtual void v2() {}
        virtual void v3() {}
        virtual void v4() {}
        virtual int getValue() { return 0; }
    };
    Obj *accessor = (Obj *)getDeitySlotThunk();
    int entry = accessor->getValue();
    void *timingExt = findIdealExtTimingExt(*(int *)((char *)entry + 0x2C));
    if (timingExt != 0) {
        return *(float *)((char *)timingExt + 0xC);
    }
    return lbl_80561430; /* 60.0f default */
}

extern "C" float randFloatInRange(int, float, float);
extern float timingJitterMin;
extern float timingJitterMax;
#pragma push
#pragma processor 750
/* Compute a randomized scaled timing value for an entry: its base value divided
 * by the entry's scale, plus a small random fraction of that base. */
/* Element time for AI entry: base timing / speed factor, jittered by a random ±0.5% fraction of itself. */ float getJitteredElementTime(int entryIndex, int rngSlot) {
 void *speedEntry = ((void *(*)(int))getAiSkillSpeedEntry)(entryIndex);
 float baseTime = ((float (*)(int))getIdealExtTiming)(entryIndex) / *(float *)((char *)speedEntry + 4);
 return baseTime + baseTime * randFloatInRange(rngSlot, timingJitterMin, timingJitterMax);
}
#pragma pop

#pragma cplusplus off
#pragma push
#pragma processor 750
#pragma dont_inline on
float getAiQualifyTime(int entryIndex) {
    #define qualifyBiasKey lbl_8032C364 /* config key "qualify_bias" */
    /* Return an AI racer's qualifying time: its randomized scaled skill value
       plus the configurable "qualify_bias" offset (default 0.0). */
    float configBias = getAiConfigFloat((float *)qualifyBiasKey, DEFAULT_ELEMENT_VALUE);
    float score = getJitteredElementTime(entryIndex, 3);
    #undef qualifyBiasKey
    return score + configBias;
}
#pragma pop

/* Set both float fields (offsets +8 and +0xC) of table entry `index` to `value`. */
/* Set both float fields (skill-range and speed-factor) of AI table entry `index` to `value`. */ void setAiSkillSpeedEntry(int index, float value) {
    char *entry = gAiSkillSpeedTable + index * 8;
    *(float *)(entry + 0xC) = value;
    *(float *)(entry + 8) = value;
}

extern const StageTableRow stageRowFractions[];
extern char STR_UNRECOGNIZED_AI_STRENGTH[];
extern char lbl_8032C364[];
extern float aiDefaultSpeedBase;
extern float aiDefaultSpeedStep;
extern float aiSpeedFactor;
extern char aiSpeedUseFallback;
extern float getAiConfigFloat(float *, float);
extern float getJitteredElementTime(int, int);
extern void *getAiSkillSpeedEntry(int);
/** Turn a race stage (0-4) into a difficulty interpolation pair: stageRowFractions[stage]
 *  gives the row index and fraction that getInterpolatedElement lerps between the
 *  "easy_"/"medium_"/"hard_" table elements. Stages above 4 panic with
 *  "Unrecognized AI Strength %d" and fall back to row 0 / DEFAULT_ELEMENT_VALUE. */
void getStageTableRow(int *outRow, float *outFraction, int raceStage) {
    if (raceStage <= 4) {
        *outRow = stageRowFractions[raceStage].row;
        *outFraction = stageRowFractions[raceStage].frac;
    } else {
        Abend_Panic(STR_UNRECOGNIZED_AI_STRENGTH, raceStage);
        {
            float fallback = DEFAULT_ELEMENT_VALUE;
            *outRow = 0;
            *outFraction = fallback;
        }
    }
}

#pragma dont_inline on
/* AI speed factor for a driver index: fallback 1 - 0.01*index when the table is unavailable, otherwise the table entry scaled by aiSpeedFactor */ float getAiSpeedFactor(int driverIndex) {
    /* Return a per-index scale: if aiSpeedUseFallback is set, compute 1.0 - 0.01*index, otherwise read the table entry's value and scale it. */
    float speedFactor;
    if ((unsigned char)aiSpeedUseFallback != 0) {
        return aiDefaultSpeedBase - aiDefaultSpeedStep * (float)driverIndex;
    }
    speedFactor = *(float *)((char *)getAiSkillSpeedEntry(driverIndex) + 4);
    return speedFactor * aiSpeedFactor;
}
#pragma dont_inline reset

#pragma push
#pragma processor 750
float getStageElementDelta(void *table, void *elementSuffix, void *ownerName, void *raceEntry) {
    /* Return the difficulty-interpolated value of elementSuffix in table at the race stage from raceEntry, or 0.0 if that element is absent. */
    int stageRow;
    float fraction;
    float delta = DEFAULT_ELEMENT_VALUE;
    if (((int (*)(unkVtable **, int))hasDifficultyElement)((unkVtable **)table, (int)elementSuffix) != 0) {
        ((void (*)(int *, float *, int))getStageTableRow)(&stageRow, &fraction, *(int *)((char *)raceEntry + 0xC));
        ((void (*)(unkVtable **, char *, char *))reportMissingDifficultyElements)((unkVtable **)table, (char *)elementSuffix, (char *)ownerName);
        delta = ((float (*)(void *, int, int, float))getInterpolatedElement)(table, (int)elementSuffix, stageRow, fraction);
    }
    return delta;
}
#pragma pop
