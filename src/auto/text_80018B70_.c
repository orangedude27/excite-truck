#include <types.h>

s32 isResetPending(void);
s32 CheckCarUnlockStatus(void);
void *getUnlockableEntry(s32);
s32 getUnlockableCount(void);
s32 getUnlockableValue(s32);
s32 isUnlockableWithinLimits(s32);
s32 checkPlayerGroupListValid(s32);
void getLocalizedText(void *);
void releaseValueFile(s32);
s32 isUnlockableAllowed(const char *, s32);
s32 Abend_Panic(void *, void *);
void collectScheduleUnlockables(void);
void buildUnlockLimitsRegistry(void);
void *getValueFile(void *);
extern const char lbl_80558C50[] __attribute__((section(".sdata2")));
extern const char lbl_802FD2F4[];
extern const char lbl_802FD308[];
void readScoreAchievementCounter(void);
void getCurrentPlayerCareerScore(void);
void achievementCounterAlarmCallback(s32);
s32 stricmp(const char *, const char *);
extern char gResetRequested;
extern u8 gUnlockableTable[12];

#define sUnlockableMaxExcitePointsName lbl_802FD2F4
#define sUnlockableNotFoundFmt lbl_802FD308
#define sUnlockableTable gUnlockableTable
#define sUnlockManager gUnlockableProperties /* unlock/properties Manager loaded from common.res/unlock.val */
#define sResetRequested gResetRequested /* set when a quit/reset is requested */
#define sUnlockValPath lbl_802FD2DC  /* "common.res/unlock.val" */
#define sCarCategoryName lbl_80558C50 /* "car" unlockable category name */
#define sCarUnlockableName lbl_80558C54 /* "CAR" category name (stricmp-matches "car") */

typedef struct UnlockableEntry {
    const char *category;   /* "type" key value */
    const char *name;       /* "name" key value */
    s32 value;              /* "points" key value */
    u8 flag;
    u8 pad[3];
    s32 sortIndex;
} UnlockableEntry;

typedef struct UnlockableTable {
    UnlockableEntry *entries;
    volatile s32 count;
    s32 unk8;
} UnlockableTable;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* GetCurrentPlayerUnlockMode thunk: tail-call to the per-player mode getter whose result gates non-car unlockables in isUnlockableAllowed. */ void getUnlockModeForPlayer(void) {
#define GetCurrentPlayerMode getCurrentPlayerCareerScore
    /* GetCurrentPlayerUnlockMode: tail-call thunk forwarding to the per-player
       mode getter whose result gates non-car unlockables in isUnlockableAllowed. */
    GetCurrentPlayerMode();
#undef GetCurrentPlayerMode
}

/* qsort comparator for unlockable records: order by value ascending, using the
 * original collection index as a stable tiebreaker when values are equal. */
/* qsort comparator for unlockable records: order by value ascending, using the original collection index as a stable tiebreaker when values are equal. */ s32 compareUnlockableEntries(void *lhs, void *rhs) {
    s32 diff;

    diff = ((UnlockableEntry *)lhs)->value - ((UnlockableEntry *)rhs)->value;
    if (diff == 0) {
        return ((UnlockableEntry *)lhs)->sortIndex - ((UnlockableEntry *)rhs)->sortIndex;
    }
    return diff;
}

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Collect entries for manager items whose name matches the target and sort them. */
/* Build the schedule screen's unlockable list: walk the unlock Manager's items, and for each one named "schedule" append an UnlockableEntry (category from "type", name from "name", points from "points", flag cleared, collection index) to the shared table, then sort the table by value. */ extern "C" void collectScheduleUnlockables(void) {
    struct Manager { virtual void unused(); virtual void *get(int); };
    struct Item {
        virtual const char *name();
        virtual void unused1();
        virtual void unused2();
        virtual const char *value(const char *);
        virtual void unused4();
        virtual const char *other(const char *);
    };
    extern void *gUnlockableProperties;
    extern unsigned char gUnlockableTable[12];
    extern void *sUnlockableItemNames __attribute__((section(".rodata")));
    extern int strcmp(const char *, const char *);
    extern int qsortWrapper(void *, int, int, void *);
    extern const char sUnlockableKeyType[] __attribute__((section(".sdata")));
    extern const char sUnlockableKeyName[] __attribute__((section(".sdata")));
    extern const char sUnlockableKeyPoints[] __attribute__((section(".sdata")));
    int *entry;
    register int sortIndex = 0;
    register int itemIndex = 0;
    register int flagValue = 0;
    Item *item;

    for (;;) {
        item = (Item *)((Manager *)gUnlockableProperties)->get(itemIndex);
        if (item == 0)
            break;
        if (strcmp(item->name(), (const char *)&sUnlockableItemNames) == 0) {
            entry = (int *)((char *)*(void **)gUnlockableTable +
                            *(int *)(gUnlockableTable + 4) * 0x14);
            *(int *)(gUnlockableTable + 4) = *(int *)(gUnlockableTable + 4) + 1;
            entry[0] = (int)item->value(sUnlockableKeyType);
            entry[1] = (int)item->value(sUnlockableKeyName);
            entry[2] = (int)item->other(sUnlockableKeyPoints);
            *((char *)entry + 0xC) = (char)flagValue;
            entry[4] = sortIndex++;
        }
        ++itemIndex;
    }
    qsortWrapper(*(void **)gUnlockableTable, *(int *)(gUnlockableTable + 4), 0x14, compareUnlockableEntries);
}
#pragma cplusplus reset
#pragma push
#pragma scheduling on
#pragma cplusplus on
/* Build the unlock-limits registry at init: walk the unlock Manager's items, and for
   each one whose name matches the category string, register its display name in
   sUnlockableLimits (appending a row when new) and store its two bound properties
   plus the category name; called by initUnlocks after collectScheduleUnlockables. */
extern "C" void buildUnlockLimitsRegistry(void) {
    struct Manager { virtual void unused(); virtual void *get(int); };
    struct Item {
        virtual const char *name();
        virtual void unused1();
        virtual void unused2();
        virtual const char *value(const char *);
        virtual void unused4();
        virtual const char *property(const char *);
    };
    extern void *gUnlockableProperties;
    extern void *sUnlockableItemNames __attribute__((section(".rodata")));
    extern void *sUnlockableLimits __attribute__((section(".data")));
    extern const char lbl_80558C48[] __attribute__((section(".sdata")));
    extern s32 stricmp(const char *, const char *);
    char *strings = (char *)&sUnlockableItemNames;
    char *name;
    char *entry;
    register int row;
    register int offset;
    register Item *object;
    register int outer = 0;

    while ((object = (Item *)((Manager *)gUnlockableProperties)->get(outer)) != 0) {
        if (stricmp(object->name(), strings + 0x10) == 0) {
            name = (char *)object->value(strings + 0x20);
            for (row = 0, offset = 0; row < *(volatile int *)((char *)&sUnlockableLimits + 4); offset += 0x10, row++) {
                if (stricmp(*(const char **)((char *)*(void **)&sUnlockableLimits + offset), name) == 0)
                    goto found;
            }
            row = -1;
found:
            if (row < 0) {
                struct LimitEntry { const char *name; void *f4; void *f8; void *fC; };
                struct LimitTable { LimitEntry *items; int count; };
                int count = ((LimitTable *)&sUnlockableLimits)->count;
                row = ((volatile LimitTable *)&sUnlockableLimits)->count;
                ((LimitTable *)&sUnlockableLimits)->count = count + 1;
                ((LimitTable *)&sUnlockableLimits)->items[count].name = name;
            }
            entry = (char *)*(void **)&sUnlockableLimits + row * 0x10;
            *(void **)(entry + 4) =
                (void *)object->property(strings + 0x30);
            *(void **)(entry + 8) =
                (void *)object->property(lbl_80558C48);
            *(void **)(entry + 0xC) =
                (void *)object->value(strings + 0x10);
        }
        outer++;
    }
}
#pragma cplusplus reset
#pragma pop

#pragma push
#pragma dont_inline on
/* Tail-call thunk reading the current player's lifetime score; isUnlockableAllowed gates car unlockables on it. */ s32 readCurrentPlayerScore(void) {
#define GetCurrentPlayerScore readScoreAchievementCounter
    /* GetCurrentPlayerCarUnlockMode: tail-call thunk forwarding to the current
       player's lifetime "score" achievement read, whose result gates car unlockables. */
    GetCurrentPlayerScore();
#undef GetCurrentPlayerScore
}

s32 getUnlockModeForOtherCategories(void) {
    /* Unlock-mode accessor for non-car categories: tail-call the shared per-player
       mode getter that isUnlockableAllowed compares an unlockable's rank against. */
    getUnlockModeForPlayer();
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
s32 isUnlockableAllowed(const char *categoryName, s32 itemName) {
    /* Gate an unlockable entry: a pending quit/reset disables the check, otherwise
     * an entry matching the category/item name is rejected while its value (rank)
     * is above the current player's unlock mode and it is not flagged. */
    register s32 mode;
    register s32 offset;
    register s32 index;

    if ((u8)sResetRequested != 0) {
        return 1;
    }
    if (stricmp(categoryName, sCarCategoryName) == 0) {
        mode = readCurrentPlayerScore();
    } else {
        mode = getUnlockModeForOtherCategories();
    }
    index = 0;
    offset = 0;
    goto check;
loop:
    if (stricmp((const char *)itemName,
                *(const char **)((char *)*(void **)gUnlockableTable + offset + 4)) == 0 &&
        stricmp(categoryName,
                *(const char **)((char *)*(void **)gUnlockableTable + offset)) == 0) {
        char *entry = (char *)*(void **)gUnlockableTable + index * 0x14;
        s32 rank = *(s32 *)(entry + 8);
        s32 result = 1;
        if (rank > mode && *(u8 *)(entry + 0xC) == 0) {
            result = 0;
        }
        return result;
    }
    offset += 0x14;
    index++;
check:
    if (index < ((s32 *)gUnlockableTable)[1]) {
        goto loop;
    }
    return 1;
}
#pragma pop
/* Whether the "car" unlockable entry called itemName is currently allowed. */
s32 isCarUnlockableAllowed(s32 itemName) {
    return isUnlockableAllowed(sCarCategoryName, itemName);
}

#pragma dont_inline on
/* Stubbed reset check: always answers "no pending reset", so isQuitOrResetRequested and isUnlockSubsystemBusy never see one here. */
s32 isResetPending(void) {
    return 0;
}

/* Tail-call thunk forwarding to CheckCarUnlockStatus (CAR-unlockable status check; 1 = nothing blocking). */ s32 isCarUnlockPending(void) {
    /* Tail-call thunk forwarding to the CAR-unlockable status check (0 = satisfied, 1 = otherwise). */
    return CheckCarUnlockStatus();
}
#pragma dont_inline off

extern char gResetRequested;
extern s32 gSharedStorageWord;
extern void *gUnlockableProperties;
extern char gCarUnlockCareerCompletedKey[];
extern char lbl_802FD3CC[];
extern char sKeyOtherUnlockables[];
extern char sKeyAllExtremesChassis[];
extern char lbl_802FD434[];
extern void *lbl_802FD2DC;
extern const char lbl_80558C54[] __attribute__((section(".sdata")));
extern void *sUnlockableLimits;
extern u8 gUnlockableTable[12];
/* Clear the pending quit/reset request flag (the mirror of requestReset). */
/* Clear the pending quit/reset request flag (mirror of requestReset). */ void clearResetRequest(void) {
    sResetRequested = 0;
}

/* Return the pending quit/reset request flag (gResetRequested). */
char getResetRequestedFlag(void) {
    return gResetRequested;
}

/* Request a quit/reset by setting the pending-reset flag. */ void requestReset(void) {
    /* Request a quit/reset by setting the pending-reset flag. */
    sResetRequested = 1;
}

/* Fire the "career completed" car-unlock event path. */
/* Show the localized "career completed" car-unlock message. */ void showCareerCompletedCarUnlock(void) {
#define EVENT_CAR_UNLOCK_CAREER_COMPLETED gCarUnlockCareerCompletedKey
    getLocalizedText(EVENT_CAR_UNLOCK_CAREER_COMPLETED);
#undef EVENT_CAR_UNLOCK_CAREER_COMPLETED
}

#pragma dont_inline on
s32 isQuitOrResetRequested(void) {
    /* True if a quit/reset has been requested (sResetRequested), a reset is pending,
     * or the display/menu group-list check for slot 2 reports a pending state. */
    s32 shouldExit;
    if ((s32)(u8)sResetRequested != 0) {
        shouldExit = 1;
    } else {
        shouldExit = 0;
        if (((volatile s32)isResetPending() != 0) || (checkPlayerGroupListValid(2) != 0)) {
            shouldExit = 1;
        }
    }
    return shouldExit;
}
#pragma dont_inline off

#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" s32 getCareerCompletedChassisCount(void) {
    /* Number of completed career chassis: the "career_completed_chassis" value of
       the "other_unlockables" group of the global unlockable properties, or 0 when
       that object is unavailable. */
    struct UnlockableProperties {
        virtual UnlockableProperties *getGroup(void *key);
        virtual void unused0();
        virtual s32 hasKey(void *key);
        virtual void unused1();
        virtual s32 getInt(void *key, s32 defaultValue);
    };
    if (gUnlockableProperties != 0) {
        if (((UnlockableProperties *)gUnlockableProperties)->hasKey(sKeyOtherUnlockables) != 0) {
            return ((UnlockableProperties *)gUnlockableProperties)->getGroup(sKeyOtherUnlockables)->getInt(lbl_802FD434, 0);
        }
    }
    return 0;
}
#pragma scheduling on
#pragma cplusplus off
/* Displays the "all satisfied" or "not all satisfied" unlockable-status message based on CheckCarUnlockStatus. */
/* Shows the localized "all satisfied"/"not all satisfied" car-unlock status message. */ void displayCarUnlockStatusMessage(void) {
    if (CheckCarUnlockStatus() != 0) {
        getLocalizedText(lbl_802FD3CC);
        return;
    }
    getLocalizedText(gCarUnlockCareerCompletedKey);
}

#pragma cplusplus on
struct Dummy_80019534 {
    virtual Dummy_80019534 *f0(void *);
    virtual void f1();
    virtual s32 f2(void *);
    virtual void f3();
    virtual s32 f4(void *, s32);
};
#pragma cplusplus on
#pragma scheduling on
/* Read the "all_extremes_chassis" counter from the "other_unlockables" group of the
   global unlocks/properties manager; 0 when the manager or that group/key is missing. */
extern "C" s32 getAllExtremesChassisUnlocked(void) {
    class PropertyManager {
    public:
        virtual PropertyManager *getGroup(void *key);
        virtual void unused1();
        virtual s32 hasKey(void *key);
        virtual void unused3();
        virtual s32 getInt(void *key, s32 defaultValue);
    };
    if (sUnlockManager != 0) {
        if (((PropertyManager *)sUnlockManager)->hasKey(sKeyOtherUnlockables) != 0) {
            return ((PropertyManager *)sUnlockManager)->getGroup(sKeyOtherUnlockables)->getInt(sKeyAllExtremesChassis, 0);
        }
    }
    return 0;
}
#pragma cplusplus off
__declspec(section ".data") extern void *sUnlockableLimits;
static inline s32 fn_80019098_find_inl(const char *name) {
    s32 offset;
    s32 i;
    for (i = 0, offset = 0; i < *(volatile s32 *)((char *)&sUnlockableLimits + 4); offset += 0x10, i++) {
        if (stricmp(*(const char **)((char *)sUnlockableLimits + offset), name) == 0)
            return i;
    }
    return -1;
}
#pragma push
#pragma use_lmw_stmw off
#pragma small_data off
#pragma scheduling invalid_target
/* Search the unlockable table sUnlockableLimits for the named record and return its value field (+0xC), or 0 when the name is not found. */ s32 getUnlockableValue(s32 name) {
    /* Look up a named record in sUnlockableLimits and return its value at offset 0xC, or 0 if not found. */
    s32 row;
    char *record;
    row = fn_80019098_find_inl((const char *)name);
    record = (char *)sUnlockableLimits + row * 0x10 + 4;
    if (row < 0) record = 0;
    if (record != 0) return *(s32 *)(record + 8);
    return 0;
}
#pragma pop

s32 getAchievementStatTotalThunk(s32, s32);
static inline s32 fn_80019144_find_inl(const char *name) {
    s32 offset;
    s32 i;
    for (i = 0, offset = 0; i < *(volatile s32 *)((char *)&sUnlockableLimits + 4); offset += 0x10, i++) {
        if (stricmp(*(const char **)((char *)sUnlockableLimits + offset), name) == 0)
            return i;
    }
    return -1;
}
static inline char *fn_80019144_entry_inl(const char *name) {
    s32 index;
    char *entry;
    index = fn_80019144_find_inl(name);
    entry = (char *)sUnlockableLimits + index * 0x10 + 4;
    if (index < 0) entry = 0;
    return entry;
}
#pragma cplusplus on
/* True when the unlockable `itemKey` (an sUnlockableLimits entry) has its stat total at or past either of the entry's two limits, or a reset was requested; 0 when the key is unknown. */ extern "C" s32 isUnlockableWithinLimits(s32 itemKey) {
    char *entry = fn_80019144_entry_inl((const char *)itemKey);
    if (entry) {
        s32 v0;
        s32 v1;
        bool lower;
        bool upper;
        if ((u8)gResetRequested != 0) return 1;
        v0 = getAchievementStatTotalThunk(0, itemKey);
        lower = *(s32 *)entry <= v0;
        v1 = getAchievementStatTotalThunk(1, itemKey);
        upper = *(s32 *)(entry + 4) <= v1;
        return (lower || upper);
    }
    return 0;
}
#pragma cplusplus off
__declspec(section ".data") extern void *sUnlockableLimits;
__declspec(section ".data") extern void *sUnlockableItemNames;
static inline s32 fn_80019258_find_inl(const char *name) {
    s32 offset;
    s32 i;
    for (i = 0, offset = 0; i < *(volatile s32 *)((char *)&sUnlockableLimits + 4); offset += 0x10, i++) {
        if (stricmp(*(const char **)((char *)sUnlockableLimits + offset), name) == 0)
            return i;
    }
    return -1;
}
#pragma push
#pragma use_lmw_stmw off
#pragma small_data off
#pragma scheduling invalid_target
/* Find an unlockable's named record in sUnlockableLimits and return its lower/upper bound fields; 0 if no record matches. */ int getUnlockableLimits(const char *recordName, int *lowerOut, int *upperOut, int unused) {
    /* Find the named record in the global registry and return its two int
     * payload fields; return 0 if no record matches. */
    s32 row;
    char *pRecord;
    row = fn_80019258_find_inl(recordName);
    pRecord = (char *)sUnlockableLimits + row * 0x10 + 4;
    if (row < 0)
        pRecord = 0;
    if (pRecord != 0) {
        *lowerOut = *(s32 *)pRecord;
        *upperOut = *(s32 *)(pRecord + 4);
        return 1;
    }
    return 0;
}
#pragma pop
extern s32 getAchievementStatTotalThunk(s32, s32);
extern void *sUnlockableItemNames;
__declspec(section ".data") extern void *sUnlockableLimits;
static inline s32 fn_8001931C_find_inl(char *base, const char *name) {
    s32 offset;
    s32 i;
    for (i = 0, offset = 0; i < *(volatile s32 *)(base + 4); offset += 0x10, i++) {
        if (stricmp(*(const char **)(*(char **)base + offset), name) == 0)
            return i;
    }
    return -1;
}
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma opt_lifetimes off
/* Show the status message for a named unlockable record: "past the end" when its
   stat total is over the upper bound, "in range" when at/past the lower bound,
   otherwise the default message; unknown names fall through to the default. */
extern "C" void showUnlockableStatusMessage(s32 name) {
    char *p;
    char *strings;

    strings = (char *)&sUnlockableItemNames;
    p = fn_80019144_entry_inl((const char *)name);
    if (p != 0) {
        bool inRange = *(s32 *)p <= getAchievementStatTotalThunk(0, name);
        bool pastEnd = getAchievementStatTotalThunk(1, name) >= *(s32 *)(p + 4);
        if (pastEnd) {
            getLocalizedText(strings + 0x94);
            return;
        }
        if (inRange) {
            getLocalizedText(strings + 0xBC);
            return;
        }
    }
    getLocalizedText(strings + 0xE4);
}
#pragma pop
/* Returns 1 when no "CAR" unlockable entry is currently blocking; returns 0 if
 * a "CAR" entry exists whose requirement is met and not restricted. */
#pragma push
#pragma dont_inline on
/* Returns 1 when no "CAR" unlockable entry is currently blocking; returns 0 if
 * a "CAR" entry exists whose requirement is met and not restricted. */
s32 CheckCarUnlockStatus(void) {
    s32 index = 0;
    while (index < getUnlockableCount()) {
        UnlockableEntry *entry = (UnlockableEntry *)getUnlockableEntry(index);
        if (stricmp(entry->category, sCarUnlockableName) == 0) {
            if (getUnlockableValue((s32)entry->name) != 0 && isUnlockableWithinLimits((s32)entry->name) == 0) {
                return 0;
            }
        }
        index++;
    }
    return 1;
}
#pragma pop

/* Nonzero when a quit/reset is requested (sResetRequested) or a pending reset/car-unlock/quit check requires attention. */ s32 isUnlockSubsystemBusy(void) {
    /* Returns nonzero when a quit/reset is requested (sResetRequested) or a pending
     * reset/car-unlock/quit check (isResetPending, isCarUnlockPending, isQuitOrResetRequested) requires attention. */
    s32 busy;
    if ((s32)(u8)sResetRequested != 0) {
        busy = 1;
    } else {
        busy = 0;
        if ((isResetPending() != 0) || (isCarUnlockPending() != 0) || (isQuitOrResetRequested() != 0)) {
            busy = 1;
        }
    }
    return busy;
}

#pragma push
#pragma use_lmw_stmw off
#pragma small_data off
#pragma scheduling invalid_target
/* Look up the MAX_EXCITE_POINTS unlockable value in the unlockable table;
 * panic with the not-found message if no entry matches. */
int getMaxExcitePoints(s32 unused) {
    register s32 offset;
    register const char *target;
    register s32 i;
    register const char *entry;

    target = sUnlockableMaxExcitePointsName;
    for (i = 0, offset = 0; i < *(volatile s32 *)(gUnlockableTable + 4); offset += 0x14, i++) {
        entry = *(const char **)((u8 *)*(void **)gUnlockableTable + offset);
        if (stricmp(entry, target) == 0) {
            return *(s32 *)((u8 *)*(void **)gUnlockableTable + i * 0x14 + 8);
        }
    }
    ((s32 (*)(const char *, ...))Abend_Panic)(sUnlockableNotFoundFmt, target);
    return 0;
}
#pragma pop
/* Release the unlockable-properties manager loaded from common.res/unlock.val and
   clear the global pointer. */
void shutdownUnlockManager(void) {
    void *manager = gUnlockableProperties;
    releaseValueFile((s32)manager);
    gUnlockableProperties = 0;
}

void *getUnlockableEntry(s32 index) {
    /* Bounds-checked lookup of an unlockable-table entry by index (0x14-byte records); returns 0 when out of range. */
    void *entry;
    if (index < 0) goto done;
    if (index >= *(s32 *)(sUnlockableTable + 4)) goto done;
    entry = (void *)((u8 *)*(void **)sUnlockableTable + index * 0x14);
    return entry;
done:
    return 0;
}

/* Return the number of entries in the unlockable table. */
/* Number of entries in the unlockable table gUnlockableTable. */ s32 getUnlockableCount(void) {
    return ((UnlockableTable *)gUnlockableTable)->count;
}

__declspec(section ".data") extern void *lbl_802FD2DC;
/* RealName: InitUnlocks. Load the unlock/properties manager from common.res/unlock.val, build its item tables, and clear the reset-requested flag. */
/* Load the unlock/properties manager from common.res/unlock.val, build the schedule unlockables and unlock limits, and clear the reset-requested flag. */ void initUnlocks(void) {
    sUnlockManager = getValueFile(&sUnlockValPath);
    collectScheduleUnlockables();
    buildUnlockLimitsRegistry();
    sResetRequested = 0;
}
/* Alarm callback wrapper: read the current player's stored lifetime "score" (counter 0) achievement value. */
void readScoreAchievementCounter(void) {
    achievementCounterAlarmCallback(0); /* 0 = the lifetime-score counter */
}
