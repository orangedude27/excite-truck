// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *activeGradeHandler;
extern int gradeBounds[5];
extern int getRankOverride(void);
extern int findIndexWithinLimit(int *, int);
extern int getArrayElement(void *, int);
extern int defaultGradeBounds[5];
extern const char gradeScheduleStrings[];
extern int operatorNew(int, const char *);
extern int readGradeInfo(void *);
extern int fn_80128668(void);
extern void releaseGradeHandler(void);
extern int __AXGetStackHead(int);
typedef struct Obj { void **vtable; } Obj;
#pragma cplusplus on
/* Build the active grade handler from the given schedule object: allocate a 0x18-byte
 * "gradeschedule" block, construct it from the object, store it as the active handler,
 * then fill the five-entry bound table from the object's per-stack-head values. */
extern "C" void buildGradeHandler(void *sourceObj) {
    #pragma scheduling invalid_target
    /* Virtual grade-schedule object: its 7th vtable slot (meth) returns the rank
     * bound for one player stack head. */
    class GradeScheduleObj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual int meth(int stackHead, int x);
    };
    int slot;
    int stackHead;
    void *handler;
    void *block = (void *)operatorNew(0x18, gradeScheduleStrings);
    if (block != 0) {
        handler = (void *)((int (*)(void *, void *))readGradeInfo)(block, sourceObj);
    }
    activeGradeHandler = handler;
    GradeScheduleObj *schedule = (GradeScheduleObj *)sourceObj;
    for (slot = 0; slot < 5; slot++) {
        stackHead = __AXGetStackHead(slot);
        gradeBounds[slot] = schedule->meth(stackHead, -1);
    }
}
#pragma cplusplus off
/* Restore the fallback five-entry rank-bound table gradeBounds to its default
 * thresholds from the constant table defaultGradeBounds (used when no handler is bound). */
void resetGradeDefaults(void) {
    int default0 = defaultGradeBounds[0];
    int default1 = defaultGradeBounds[1];
    int default2 = defaultGradeBounds[2];
    int default3 = defaultGradeBounds[3];
    int default4 = defaultGradeBounds[4];
    gradeBounds[0] = default0;
    gradeBounds[1] = default1;
    gradeBounds[2] = default2;
    gradeBounds[3] = default3;
    gradeBounds[4] = default4;
}

#pragma dont_inline on
/* Releases the grade handler: deletes the audio instance at activeGradeHandler if set, clears it, and resets the five gradeBounds slots to -1. */ void releaseGradeHandler(void) {
    /* Frees the audio instance at activeGradeHandler if set, then resets the five bound slots to -1. */
    void *handlerInstance = activeGradeHandler;
    if (handlerInstance != 0) {
        if (handlerInstance != 0) {
            ((int (*)(void *))fn_80128668)(handlerInstance);
        }
        activeGradeHandler = 0;
    }
    gradeBounds[0] = -1;
    gradeBounds[1] = -1;
    gradeBounds[2] = -1;
    gradeBounds[3] = -1;
    gradeBounds[4] = -1;
}

extern void **getRaceStateBlock(void);
extern void *getContestSlotEntry(void *);
extern void *getDifficultySettingString(const char *);
extern void *getValueFile(const char *);
extern void releaseValueFile(void *);
extern void Abend_Log(const char *, ...);
extern char gradesKey;
#pragma cplusplus on
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
/* Initialize the grade schedule: release the previous handler, then try the schedule named by
 * the "grade_table" difficulty setting in the current contest's parameter table, falling back to
 * the "grades" entry of grades.val; on failure log it and reset the default grade bounds. */
extern "C" void initGradeSchedule(void) {
    /* The current contest's parameter table (ContestEntry+0x20): looks named elements up by name. */
    class ContestParams {
    public:
        virtual void a0();
        virtual void a1();
        virtual void a2();
        virtual void a3();
        virtual void a4();
        virtual void a5();
        virtual void a6();
        virtual void a7();
        virtual void a8();
        virtual void a9();
        virtual void a10();
        virtual void a11();
        virtual void a12();
        virtual void a13();
        virtual void a14();
        virtual void a15();
        virtual void a16();
        virtual void a17();
        virtual void a18();
        virtual void a19();
        virtual void a20();
        virtual int findElement(void *);
    };
    /* A parsed value-file table ("*.val"): tests for and fetches entries by key. */
    class ValueFile {
    public:
        virtual int get(const char *);
        virtual void r1();
        virtual int validate(const char *);
    };
    const char *strings;
    int succeeded;
    const char *valueFileName;
    const char *key;
    ContestParams *paramTable;
    void *scheduleName;
    ValueFile *valueFile;
    int schedule;

    strings = gradeScheduleStrings;
    releaseGradeHandler();
    valueFileName = strings + 0x10;   /* "grades.val" */
    succeeded = 0;
    key = (const char *)&gradesKey;   /* "grades" */
    paramTable = (ContestParams *)*((void **)((char *)getContestSlotEntry(*getRaceStateBlock()) + 0x20));
    scheduleName = getDifficultySettingString(strings + 0x1C);   /* the "grade_table" setting's value */
    schedule = paramTable->findElement(scheduleName);
    if (((unsigned int)(-schedule | schedule) >> 31) != 0) {
        /* The first lookup only picks the path; the second returns the schedule object. */
        schedule = paramTable->findElement(scheduleName);
        buildGradeHandler((Obj *)schedule);
        succeeded = 1;
    } else {
        valueFile = (ValueFile *)getValueFile(valueFileName);
        if (valueFile != 0) {
            if (valueFile->validate(key) != 0) {
                schedule = valueFile->get(key);
                buildGradeHandler((Obj *)schedule);
                succeeded = 1;
            } else {
                /* "GradeSchedule: couldn't find the grade table ("%s") in %s" */
                Abend_Log(strings + 0x28, key, valueFileName);
            }
            releaseValueFile(valueFile);
        } else {
            /* "GradeSchedule: couldn't load %s" */
            Abend_Log(strings + 0x68, valueFileName);
        }
    }
    if (succeeded == 0) {
        /* "GradeSchedule: initializing with default schedule" */
        Abend_Log(strings + 0x88);
        resetGradeDefaults();
    }
}
#pragma use_lmw_stmw on
#pragma scheduling on
#pragma cplusplus off

#pragma dont_inline on
/* Return the value at `index` in the active handler's 5-entry table, or in the static fallback table when no handler is bound. */
int getStatTableValue(int index) {
    if (activeGradeHandler != 0)
        return getArrayElement(activeGradeHandler, index);
    return gradeBounds[index];
}
#pragma dont_inline off

/* Returns a rank index for value using the active handler if present, otherwise scans the 5-entry bounds table. */
/* Grade rank for a value: the active handler's 5-entry table when bound, otherwise the first nonnegative gradeBounds entry <= value (default rank 4). */ int getGradeRank(int value) {
    int index;
    int *bounds;
    if (activeGradeHandler != 0)
        return findIndexWithinLimit((int *)activeGradeHandler, value);
    bounds = gradeBounds;
    for (index = 0; index < 5; index++) {
        int bound = *bounds++;
        if (bound >= 0 && value >= bound)
            return index;
    }
    return 4;
}

/* Return the rank held by the active stat handler (offset 0x14), or 2 when none is bound. */
/* Return the rank field (+0x14) of the active grade/stat handler, or 2 when no handler is bound. */ int getStatHandlerRank(void) {
    if (activeGradeHandler != 0) {
        return *(int *)((char *)activeGradeHandler + 0x14);
    }
    return 2;
}

/* Alarm-style helper: return the stat-table value of the active rank
   (rank override if set, else the stat handler's rank). The alarm argument is unused. */
int getRankStatValue(void *alarm) {
    return getStatTableValue(getActiveRank(alarm));
}

#pragma dont_inline on
/* Return the rank override from getRankOverride if valid, else the active stat handler's rank; the alarm argument is unused. */
int getActiveRank(void *alarm) {
    int rank = getRankOverride();
    if (rank != -1) {
        return rank;
    }
    return getStatHandlerRank();
}
#pragma dont_inline reset
/* Tail-call wrapper that forwards to releaseGradeHandler. */
/* Tail-call alias: forwards straight to releaseGradeHandler (called from shutdownAiCarInfo); compiles to a bare b. */ void releaseGradeHandlerAlias(void) {
    releaseGradeHandler();
}
