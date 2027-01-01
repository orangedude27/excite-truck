// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

void addAchievementCounterValue();
s32 canRecordAchievements(void);
extern s8 sCapExcitePoints;
extern s32 sMaxExcitePoints;
extern char sScoringLimiterMsg[];

/* One of the 8 lifetime counters (sSrcCoefTable): the short key a caller
 * looks it up by ("score", "win", ...), its "Achievements:<KEY>" archive
 * key, the id resolved by getLocalizedText and the value list buildAchievementCounterValues builds. */
typedef struct SrcCoef {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    void* unkC;
} SrcCoef;

/* One row of a lifetime counter's threshold list, read off one "level" child
 * node of the ACHV archive by buildAchievementCounterValues: the value the counter has to reach
 * and the model name that goes with it. */
typedef struct AchThreshold {
    s32 threshold; /* "threshhold" attribute */
    s32 model;     /* "model_name" attribute */
} AchThreshold;    /* 8 bytes; the rows are kept in rising order */

/* What SrcCoef.unkC points at: the rows buildAchievementCounterValues allocated for one
 * counter, and how many of them there are. */
typedef struct AchThresholdList {
    AchThreshold* rows; /* at 0x00, count * 8 bytes */
    s32 count;          /* at 0x04 */
} AchThresholdList;

/* What the callers of fillAchievementCounterValues pass in: the id of a lifetime
 * counter on the way in, its value for the current profile and its overall
 * total (profile + live + pending) on the way out. */
typedef struct AchCounterValues {
    s32 counter;      /* at 0x00, in: lifetime counter id */
    s32 profileValue; /* at 0x04, out: value stored in the current profile block */
    s32 totalValue;   /* at 0x08, out: profile + live + pending value */
} AchCounterValues;

/* Achievements module (registered as the 'ACHV' archive block).
 * Statistics live in ACH_BLOCK_SIZE-byte blocks: ACH_COUNTER_COUNT lifetime
 * counters at the head, then ACH_ENTRY_COUNT named per-object entries.
 * gAchievementProfileCounters holds one block per profile (4 of them, indexed by
 * getCurrentIdentSlot), gAchievementGlobalCounters the block in play and sPendingAchievementsBlock this
 * session's pending additions, merged into it by commitPendingAchievementStats/mergeAchievementStats. */
#define ACH_BLOCK_SIZE 0x820  /* size of one statistics block */
#define ACH_COUNTER_COUNT 0x14 /* lifetime counters, indexed by counter id */
#define ACH_NAME_OFFSET 0x50  /* first entry's name, from the block start */
#define ACH_ENTRY_SIZE 0x28   /* one named entry */
#define ACH_ENTRY_COUNT 0x32  /* named entries per block */
#define ACH_NAME_SIZE 0x20    /* name held in an entry */
#define ACH_VALUE_OFFSET 0x70 /* an entry's values, from its row start */

typedef struct AchEntry {
    char name[ACH_NAME_SIZE]; /* object name; empty when the entry is free */
    s32 value[2];             /* the two statistics getAchievementStatTotal sums up */
} AchEntry;                   /* == ACH_ENTRY_SIZE */

extern SrcCoef sSrcCoefTable[8];
extern s32 sAchvValueFile;
extern s32 getCurrentIdentSlot(void);
void fn_80128668(void*);
void freeNewArrayBlock(s32);
void releaseValueFile(s32);
s32 getAchievementCounterValue();
s32 releaseAchievementAttachments();
s32 getSrcCoefResolvedId();
s32 getCounterLevelModelName();
s32 stricmp(const char*, const char*);
extern void* memset(void*, int, unsigned long);
char gAchievementProfileCounters[0x2080];
char gAchievementGlobalCounters[0x820];
char sPendingAchievementsBlock[0x820];

void clearAchievementsBlocks();
void addPendingNamedValue();
void commitPendingAchievementStats();
void finalizeAchievements();
s32 computeAchievementLevel();
s32 getCounterLevelValue();
s32 getCounterLevelCount();

extern void MemcardRegisterChunk(int, int, void *, int, void (*)(long));
extern void registerIdentCallback(void (*)(long, long));
void initAchievements(void);
void buildAchievementCounterValues(void);
extern char lbl_802FDE68[];
extern char lbl_802FE0D4[], lbl_802FE0E0[], lbl_802FE0EC[], lbl_802FE0FC[];
extern char lbl_80558D5C[8], lbl_80558D64[8], lbl_80558D6C[8];
#pragma use_lmw_stmw off
extern s32 getLocalizedText(s32);
extern s32 getQuietValueFile(void*);
extern void* operatorNew(int, void*);
extern void* operatorNewArray(int, void*);
extern void Abend_Panic(const char*, ...);
extern void Abend_Log(const char *, ...);
s32 getCounterIndexByKey(const char* arg);
#define VFN(o, off, T) ((T)(*(void***)(o))[(off) / 4])
typedef struct VObj VObj;
typedef struct VTbl {
    void* s0; void* s1;
    char* (*getName)(VObj*);
    VObj* (*getAt)(VObj*, s32);
    void* s4;
    s32 (*getAttr)(VObj*, char*);
    void* s6;
    s32 (*getAttr2)(VObj*, char*);
    void* pad[0x18 - 8];
    VObj* (*getChild)(VObj*, s32);
} VTbl;
struct VObj { VTbl* vt; };
/* Initialize the achievements module: register the ACHV archive block and build
 * the lifetime-counter coefficient table from it. */
/* Initialize the achievements module: register the ACHV archive block, then build the lifetime-counter value table from the value file. */ void initAchievementsSubsystem(void) {
    initAchievements();
    buildAchievementCounterValues();
}

/* Tail-call thunk: forwards (counterId, amount) in r3/r4 to addAchievementCounterValue and branches. */
void addPendingCounterValue(void) {
    addAchievementCounterValue();
}

/* Alarm callback: return the current player's stored achievement counter value for the given counter id. */ void achievementCounterAlarmCallback(void* counterId) {
#define CurrentPlayer      getCurrentIdentSlot
#define GetAchCounterValue getAchievementCounterValue
    /* Alarm callback: read the current player's stored achievements counter value for the counter id carried by alarm. */
    GetAchCounterValue(counterId, CurrentPlayer());
#undef GetAchCounterValue
#undef CurrentPlayer
}

/* Thunk forwarding counterId and profileIndex to getAchievementCounterValue; returns the profile's stored achievements counter value. */ s32 getProfileAchievementCounterValue(s32 counterId, s32 profileIndex) {
#define GetAchCounterValue getAchievementCounterValue
    /* Profile-init thunk: return the stored achievements counter value for counterId in the given profile. */
    return GetAchCounterValue(counterId, profileIndex);
#undef GetAchCounterValue
}

/* Thunk: return the resolved id (unk8) of the achievements source-coefficient entry at `coefIndex`. */
s32 getAchievementSrcCoefId(s32 coefIndex) {
    return getSrcCoefResolvedId(coefIndex);
}

/* Return the achievement level reached by a value for the given achievement counter. */ s32 getAchievementLevel(s32 counter, s32 value) {
#define GetAchLevel computeAchievementLevel
    /* Thunk: return the achievement level reached by value for the given counter. */
    return GetAchLevel(counter, value);
#undef GetAchLevel
}

/* Return the value needed to reach a given level of the achievement counter. */ s32 getAchievementLevelValue(s32 counter, s32 level) {
#define GetAchLevelValue getCounterLevelValue
    /* Thunk: return the threshold value needed to reach the given level for the given counter. */
    return GetAchLevelValue(counter, level);
#undef GetAchLevelValue
}

/* Alias thunk: branches to getCounterLevelCount, forwarding the counter id in r3 to return how many threshold levels it has. */ void getAchievementThresholdCount(void) {
#define GetAchievementThresholdCount getCounterLevelCount
    /* Tail-call thunk: forwards the achievement/counter id to return how many thresholds that achievement has. */
    GetAchievementThresholdCount();
#undef GetAchievementThresholdCount
}

/* RealName: Achievements_GetLevelModelName
 * Thunk for the achievements UI: the model (rank) name string of threshold
 * `level` (1-based) of lifetime counter `coefSet`, or 0 when it has none. */
/* Return the display name of a given level of the achievement counter. */ const char *getAchievementLevelName(s32 coefSet, s32 level) {
#define GetAchCoefName getCounterLevelModelName
    /* Achievement thunk: return the source-coefficient name for coefSet/level,
       reinterpreting the id from GetAchCoefName as a string pointer. */
    return (const char *)GetAchCoefName(coefSet, level);
#undef GetAchCoefName
}

void fillAchievementCounterValues(void *);

/* Thunk: compute an achievement counter's profile/total values into the record pointed to by `out`. */
void fillAchievementCounterValuesThunk(void *out) {
    fillAchievementCounterValues(out);
}

/* Thunk: merge this session's pending achievement statistics into the active block. */
void commitPendingAchievementsThunk(void) {
    commitPendingAchievementStats();
}

void clearPendingAchievementsBlock(void);

void clearSessionPendingAchievementsThunk(void) {
    /* Thunk: clear this session's pending achievement statistics block. */
    clearPendingAchievementsBlock();
}

/* Tail-call thunk: finalize this player's achievements after the results screen. */
void finalizeAchievementsThunk(void) {
    finalizeAchievements();
}

/* Thunk: return the named achievement's summed statistic value for the given value slot. */
int getAchievementStatTotalThunk(s32 counter, const char *name) {
    return getAchievementStatTotal(counter, name);
}

/* Thunk for gameplay code: add `amount` to lifetime statistic `stat` of the
 * object `objectName` in this session's pending achievements block. */
/* Thunk: add `amount` to lifetime statistic `statId` of the object `objectName` in this session's pending achievements block. */ void addPendingNamedValueThunk(s32 statId, const char *objectName, s32 amount) {
    /* forwards to addPendingNamedValue, which does the actual recording */
    addPendingNamedValue(statId, objectName, amount);
}

/* Tail-call thunk: zero the active and pending achievement statistics blocks. */
void clearAchievementBlocksThunk(void) {
    clearAchievementsBlocks();
}

/* Alarm callback that shuts the achievement system down: release attachments, then clear both statistics blocks. */ void shutdownAchievementSystem(void* alarm) {
#define clearAchievementBlocks clearAchievementsBlocks
    /* Alarm callback: release the achievement attachment slots, then zero the active and pending achievement blocks. */
    clearAchievementBlocks(releaseAchievementAttachments(alarm));
#undef clearAchievementBlocks
}

#pragma push
#pragma cplusplus on
struct ValueNode_8001EFF0 {
    virtual char *getName();
    virtual ValueNode_8001EFF0 *getAt(s32);
    virtual void *f10();
    virtual s32 getAttr(char *);
    virtual void *f18();
    virtual s32 getAttr2(char *);
    virtual void *f20();
    virtual void *f24();
    virtual void *f28();
    virtual void *f2C();
    virtual void *f30();
    virtual void *f34();
    virtual void *f38();
    virtual void *f3C();
    virtual void *f40();
    virtual void *f44();
    virtual void *f48();
    virtual void *f4C();
    virtual void *f50();
    virtual void *f54();
    virtual void *f58();
    virtual void *f5C();
    virtual ValueNode_8001EFF0 *getChild(s32);
};
#pragma cplusplus off
#pragma pop

#pragma scheduling 603
#pragma cplusplus on
extern "C" void buildAchievementCounterValues(void) {
    s32 j;
    struct L {
        s32 *res;
        s32 idx;
        char *base;
        ValueNode_8001EFF0 *obj;
        s32 i;
        SrcCoef *p;
        u32 n;
        ValueNode_8001EFF0 *child;
    } l;

    l.base = lbl_802FDE68;
    l.p = (SrcCoef*)(l.base + 0xC8);
    l.n = 0;
    do {
        l.p->unk8 = getLocalizedText(l.p->unk4);
        l.n++;
        l.p++;
    } while (l.n < 8);
    sAchvValueFile = getQuietValueFile(l.base + 0x148);
    if (sAchvValueFile != 0) {
        l.p = (SrcCoef*)(l.base + 0xC8);
        for (l.i = 0; (l.obj = ((ValueNode_8001EFF0*)sAchvValueFile)->getAt(l.i)) != 0; l.i++) {
            if (stricmp(l.obj->getName(), l.base + 0x15C) == 0) {
                l.idx = getCounterIndexByKey((char*)l.obj->getAttr(lbl_80558D5C));
                if (l.idx >= 0 && l.idx < 8) {
                    if ((u32)l.idx < 8) {
                        l.res = (s32*)operatorNew(8, l.base + 0x174);
                        if (l.res != 0) {
                            l.res[0] = 0;
                            l.res[1] = 0;
                            for (j = 0; (l.child = l.obj->getChild(j)) != 0; j++) {
                                if (stricmp(l.child->getName(), lbl_80558D6C) == 0) {
                                    l.res[1]++;
                                }
                            }
                            if (l.res[1] == 0) {
                                Abend_Panic(lbl_802FE0FC, l.obj->getName());
                            }
                            l.res[0] = (s32)operatorNewArray(l.res[1] * 8, lbl_802FE0EC);
                            l.res[1] = 0;
                            for (j = 0; (l.child = l.obj->getChild(j)) != 0; j++) {
                                if (stricmp(l.child->getName(), lbl_80558D64) == 0) {
                                    *(s32*)(l.res[0] + l.res[1] * 8) = l.child->getAttr2(lbl_802FE0E0);
                                    ((s32*)(l.res[0] + l.res[1] * 8))[1] = l.child->getAttr(lbl_802FE0D4);
                                    l.res[1]++;
                                }
                            }
                        }
                        l.p[l.idx].unkC = l.res;
                    }
                } else {
                    Abend_Log(l.base + 0x188, l.obj->getName(), l.obj->getAttr(lbl_80558D5C));
                }
            }
        }
    }
}
#pragma cplusplus off
#pragma scheduling on
/* Shutdown step (run from shutdownAchievementSystem's alarm callback): free the
 * threshold list attached to each of the 8 lifetime-counter slots of
 * sSrcCoefTable, then release the achievements value file sAchvValueFile and
 * clear its handle. `alarm` is the notifying alarm handle; it is not used. */
s32 releaseAchievementAttachments(void* alarm) {
    if (sAchvValueFile != 0) {
        SrcCoef* slot = sSrcCoefTable;
        AchThresholdList* list;
        u32 index = 0;
        void* zero = NULL;
        do {
            list = slot->unkC;
            if (list != NULL) {
                if (list != NULL) {
                    if (list->rows != 0) {
                        freeNewArrayBlock((s32)list->rows);
                    }
                    list->rows = 0;
                    list->count = 0;
                    fn_80128668(list); /* free the list object itself */
                }
                slot->unkC = zero;
            }
            index++;
            slot++;
        } while (index < 8);
        releaseValueFile(sAchvValueFile);
        sAchvValueFile = 0;
    }
}
#pragma scheduling reset
/* Return the source-coefficient table slot at `index` (SrcCoef entries, 16 bytes each). */
f32* __AXFXGetSrcCoef(u32 index) {
    return (f32*)&sSrcCoefTable[index];
}

#pragma dont_inline on
/* Return the resolved id (unk8) of the achievements source-coefficient entry at `index`. */ s32 getSrcCoefResolvedId(s32 index) {
    /* Return the resolved id (unk8) of the achievements source-coefficient entry at index `arg`. */
    return ((SrcCoef*)__AXFXGetSrcCoef(index))->unk8;
}

/* Achievements_GetLevelModelName helper: return the model-name string of threshold
 * `level` (1-based) of lifetime counter `coefSet`, or 0 when the counter has no
 * threshold list or the level is out of range. */
s32 getCounterLevelModelName(s32 coefSet, s32 level) {
    AchThresholdList *list = ((SrcCoef *)__AXFXGetSrcCoef(coefSet))->unkC;
    if (list == 0) goto null_result;
    if (level <= 0) goto bad_index;
    if (level > list->count) goto bad_index;
    return ((s32 *)((char *)list->rows + (level - 1) * 8))[1];
bad_index:
    return 0;
null_result:
    return 0;
}

#pragma scheduling 603
/* Return the index in sSrcCoefTable of the lifetime counter whose short key
 * (e.g. "score", "win") matches `key`, or -1 when no counter matches. */
s32 getCounterIndexByKey(const char* key) {
    SrcCoef* coef = sSrcCoefTable;
    u32 index = 0;
    for (;;) {
        if (stricmp((const char*)coef->unk0, key) == 0) {
            return index;
        }
        coef++;
        index++;
        if (index >= 8) {
            return -1;
        }
    }
}
/* ACHV archive-block callback: when notified with event 0 or 2, clear the whole
   achievements statistics array (all four per-profile blocks). */
/* ACHV archive-block callback: on event 0 or 2 clears the cached achievement statistics of every profile. */ void achievementsBlockCallback(s32 event) {
    if (event == 2)
        goto reset;
    if (event < 2) {
        if (event == 0)
            goto reset;
        return;
    }
    return;
reset:
    memset(&gAchievementProfileCounters, 0, 0x2080);
}
#pragma scheduling on
extern char sAchievementsClearedLog[];
extern void Abend_Log(const char *, ...);
#pragma scheduling invalid_target
/* Identity callback: clear one profile's achievements statistics block when notified of event 0. */
/* Clear one profile's achievements statistics block when notified of event 0. */ void clearAchievementProfileStats(s32 profile, s32 event) {
    switch (event) {
    case 0:
        Abend_Log(sAchievementsClearedLog, profile);
        memset(gAchievementProfileCounters + profile * ACH_BLOCK_SIZE, 0, ACH_BLOCK_SIZE);
        break;
    default:
        break;
    }
}

/* RealName: Achievements_Init
 * Registers the achievements ('ACHV') archive block and profile callback,
 * then initializes the achievements session/state. */
/* Register the achievements ('ACHV') memcard block and profile callback, register the identity callback, and clear the achievements session blocks. */ void initAchievements(void) {
#define ACHV_BLOCK_ID 0x41434856
    MemcardRegisterChunk(ACHV_BLOCK_ID, 3, gAchievementProfileCounters, 0x2080, achievementsBlockCallback);
    registerIdentCallback(clearAchievementProfileStats);
    clearAchievementsBlocks();
#undef ACHV_BLOCK_ID
}

#pragma scheduling on
extern char gAchievementGlobalCounters[0x820];
#pragma scheduling on
#pragma scheduling invalid_target
/* Clear the active and pending achievements statistics blocks. */
void clearAchievementsBlocks(void) {
    memset(gAchievementGlobalCounters, 0, ACH_BLOCK_SIZE);
    memset(sPendingAchievementsBlock, 0, ACH_BLOCK_SIZE);
}
#pragma scheduling on
extern void *memcpy(void *, const void *, unsigned long);
#pragma opt_propagation off
/* Add the source achievement block `srcBlock` into the destination block
 * `dstBlock`: sum the first 8 words, then for each of the 0x32 40-byte entries
 * at +0x50 merge name-matching entries (adding the words at +0x20/+0x24) or copy
 * the entry into the first free slot. The third parameter is unused. */
void mergeAchievementStats(const void *dstBlock, const void *srcBlock, int unused)
{
  int *a = (int *) dstBlock;
  int *b = (int *) srcBlock;
  char *input = ((char *) srcBlock) + 0x50;
  char *output = (char *) dstBlock;
  char *entry;
  int found;
  int empty;
  unsigned int i;
  unsigned int j;
  int temp;
  a[0] = (temp = a[0] + b[0]);
  a[1] = a[1] + b[1];
  a[2] = a[2] + b[2];
  a[3] = a[3] + b[3];
  a[4] = a[4] + b[4];
  a[5] = a[5] + b[5];
  a[6] = a[6] + b[6];
  a[7] = a[7] + b[7];
  i = 0;
  for (; i < 0x32; i++, input += 0x28)
  {
    entry = output + 0x50;
    found = 0;
    empty = -1;
    for (j = 0; (found == 0) && (j < 0x32); entry += 0x28, j++)
    {
      if ((empty < 0) && (((signed char) (*entry)) == 0))
      {
        empty = (int) j;
      }
      else
        if (stricmp(entry, input) == 0)
      {
        int value20 = ((*((int *) (entry + 0x20))) + (*((int *) (input + 0x20)))) & 0xFFFF;
        int value24 = *((int *) (input + 0x24));
        found = 1;
        *((int *) (entry + 0x20)) = value20;
        *((int *) (entry + 0x24)) += value24;
      }
    }

    if (found == 0)
    {
      memcpy((output + 0x50) + (empty * 0x28), input, 0x28);
    }
  }

}
/* Merge the pending session's achievement stats into the active block, then clear the pending block. */
void commitPendingAchievementStats(void) {
    ((void (*)())mergeAchievementStats)(gAchievementGlobalCounters, sPendingAchievementsBlock);
    memset(sPendingAchievementsBlock, 0, 0x820);
}
#pragma scheduling on

#pragma scheduling invalid_target
/* Zeroes this session's pending achievements/statistics block (ACH_BLOCK_SIZE bytes). */ void clearPendingAchievementsBlock(void) {
    /* Clear this session's pending achievements/statistics block. */
    memset(sPendingAchievementsBlock, 0, ACH_BLOCK_SIZE);
}

extern void activateSelectedIdentSlot(void);
/* Fold the live and pending statistics blocks into the current profile's
 * career block, clear the working blocks and mark that slot active. */
void finalizeAchievements(void) {
    char *profileBlock = gAchievementProfileCounters + getCurrentIdentSlot() * ACH_BLOCK_SIZE;
    ((void (*)())mergeAchievementStats)(profileBlock, gAchievementGlobalCounters);
    ((void (*)())mergeAchievementStats)(profileBlock, sPendingAchievementsBlock);
    clearAchievementsBlocks();
    activateSelectedIdentSlot();
}

/* RealName: Achievements_AddPendingCounterValue. Add `amount` to lifetime counter
 * `counterId` in this session's pending block while achievements can be recorded;
 * excite points (counter 0) are capped at the unlocked max. */
void addAchievementCounterValue(s32 counterId, s32 amount) {
    s32 limit;
    s32 clampedAmount;

    if (canRecordAchievements()) {
        if (counterId == 0 && *(u8 *)&sCapExcitePoints != 0) {
            limit = sMaxExcitePoints - getAchievementCounterValue(counterId, getCurrentIdentSlot());
            clampedAmount = amount;
            if (limit < amount)
                clampedAmount = limit;
            Abend_Log(sScoringLimiterMsg, amount, clampedAmount);
            amount = clampedAmount;
        }
        *(s32 *)(sPendingAchievementsBlock + counterId * 4) += amount;
    }
}

#pragma scheduling on
extern char lbl_802FE0A0[];
extern char gAchievementProfileCounters[];
extern char gAchievementGlobalCounters[];
/* Returns the global counter plus the profile's counter for counterId in profile 0-3, or logs an error and returns 0 for a bad profile. */ s32 getAchievementCounterValue(s32 counterId, s32 profileIndex) {
    /* Return the stored achievements value for a counter in the given profile block. */
    if (profileIndex >= 0 && (u32)profileIndex < 4) {
        return *(s32 *)(gAchievementGlobalCounters + counterId * 4)
             + *(s32 *)(gAchievementProfileCounters + profileIndex * 0x820 + counterId * 4);
    }
    Abend_Log(lbl_802FE0A0);
    return 0;
}

#pragma scheduling invalid_target
/* Fill in out->profileValue and out->totalValue for the lifetime counter in
 * out->counter: its value in the current profile's block and its overall total
 * (current profile + in-play global block + this session's pending block). */
void fillAchievementCounterValues(void *counterOut) {
    AchCounterValues *out = (AchCounterValues *)counterOut;
    s32 profile = getCurrentIdentSlot();
    if (profile >= 0 && (u32)profile < 4) {
        out->profileValue = *(s32 *)(gAchievementProfileCounters + profile * ACH_BLOCK_SIZE + out->counter * 4);
    } else {
        out->profileValue = 0;
    }
    out->totalValue = out->profileValue
         + *(s32 *)(gAchievementGlobalCounters + out->counter * 4)
         + *(s32 *)(sPendingAchievementsBlock + out->counter * 4);
}
/* How many of a lifetime counter's levels `value` reaches: walks the counter's
 * threshold rows in rising order and stops at the first one above it, so the
 * result is the number of levels earned (all of them when none is above).
 * Counter indices run 0..7; 0 for a bad index or a counter with no rows. */
/* Count how many threshold levels of lifetime counter counterIndex a value reaches: walk the counter's rows in rising order and stop at the first threshold above it (all rows when none is above), 0 for a bad index or a counter with no rows. */ s32 computeAchievementLevel(s32 counterIndex, s32 counterValue) {
    volatile AchThresholdList* thresholds;
    AchThreshold* thresholdRow;
    s32 rowCount;
    s32 remaining;
    s32 levels;
    if (counterIndex < 0) goto no_coef;
    if ((u32)counterIndex >= 8) goto no_coef;
    thresholds = (volatile AchThresholdList*)sSrcCoefTable[counterIndex].unkC;
    if (thresholds == 0) goto no_coef;
    thresholdRow = thresholds->rows;
    if (thresholdRow != 0) goto have_data;
    return 0;
have_data:
    rowCount = thresholds->count;
    levels = 0;
    for (remaining = rowCount; remaining > 0; remaining--) {
        if (thresholdRow->threshold > counterValue) return levels;
        thresholdRow++;
        levels++;
    }
    return thresholds->count;
no_coef:
    return 0;
}
#pragma scheduling on
/* Get the threshold value for a lifetime counter level (1-based); returns -1 if invalid, 0 if counter unavailable. */
/* Return the value a lifetime counter has to reach to be at a given level (1-based); -1 for a level outside its threshold list, 0 for a bad counter index or one without a list. */ s32 getCounterLevelValue(s32 coefSet, s32 level) {
    s32 *thresholdList;
    s32 thresholds;
    if (coefSet < 0) goto no_coef;
    if ((u32)coefSet >= 8) goto no_coef;
    thresholdList = sSrcCoefTable[coefSet].unkC;
    if (thresholdList == 0) goto no_coef;
    thresholds = thresholdList[0];
    if (thresholds == 0) goto invalid;
    if (thresholdList[1] < level) goto invalid;
    if (level > 0) goto get_value;
invalid:
    return -1;
get_value:
    return *(s32 *)(thresholds + ((level - 1) * 8));
no_coef:
    return 0;
}
#pragma scheduling on
/* RealName: Achievements_GetCounterLevelCount
 * How many threshold levels a lifetime counter has: the number of rows
 * buildAchievementCounterValues built for it from the ACHV archive.  0 for a counter index
 * outside the table or one with no threshold list at all. */
/* Return how many threshold levels a lifetime counter has (0 if the index is out of range or has no threshold list). */ s32 getCounterLevelCount(s32 counter) {
    SrcCoef *base;
    AchThresholdList *list;

    if (counter < 0)
        goto zero;
    if ((u32)counter >= 8)
        goto zero;
    base = sSrcCoefTable;
    list = (AchThresholdList *)base[counter].unkC;
    if (list == 0)
        goto zero;
    return list->count;
zero:
    return 0;
}

extern void *resolveRecordName(const char *);
#pragma push
#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Sum a stat's counter values (offset statIndex*4) across the profile, global and pending achievement regions for the resolved record name. */ int getAchievementStatTotal(int statIndex, const char *recordName) {
    int offset;
    char *name;
    int total;
    char *region;
    char *nameTable;
    char *valueTable;
    int i;
    int i_b;

    name = (char *)resolveRecordName(recordName);
    total = 0;
    region = gAchievementProfileCounters + getCurrentIdentSlot() * 0x820;
    offset = statIndex * 4;
    nameTable = region + 0x50;
    valueTable = region + offset;
    for (i_b = 0; (unsigned int)i_b < 0x32; i_b++) {
        if (stricmp(nameTable, name) == 0)
            total += *(int *)(valueTable + 0x70);
        nameTable += 0x28;
        valueTable += 0x28;
    }

    region = gAchievementGlobalCounters;
    nameTable = region + 0x50;
    valueTable = region + offset;
    for (i = 0; (unsigned int)i < 0x32; i++) {
        if (stricmp(nameTable, name) == 0)
            total += *(int *)(valueTable + 0x70);
        nameTable += 0x28;
        valueTable += 0x28;
    }

    region = sPendingAchievementsBlock;
    nameTable = region + 0x50;
    valueTable = region + offset;
    {
    int j;
    for (j = 0; (unsigned int)j < 0x32; j++) {
        if (stricmp(nameTable, name) == 0)
            total += *(int *)(valueTable + 0x70);
        nameTable += 0x28;
        valueTable += 0x28;
    }
    }
    return total;
}

/* Adds `amount` to lifetime statistic `statId` of the object whose canonical name `objectName` resolves to, in the pending achievements block: the object gets the first free entry (name copied in) the first time it is scored, otherwise its existing value is incremented. Does nothing unless scoring is currently allowed. */ void addPendingNamedValue(s32 statId, const char *objectName, s32 amount) {
    char *rowPtr;
    AchEntry *curEntry;
    char *canonicalName;
    s32 copyLimit;
    char *copyDst;
    s32 foundIndex;
    s32 freeIndex;
    u32 index;
    s32 blockAddr;
    s32 entryOffset;
    if (canRecordAchievements() == 0)
        return;
    canonicalName = (char *)resolveRecordName(objectName);
    rowPtr = sPendingAchievementsBlock;
    curEntry = (AchEntry *)(rowPtr + ACH_NAME_OFFSET);
    foundIndex = -1;
    freeIndex = -1;
    index = 0;
    do {
        if (freeIndex < 0 && (signed char)rowPtr[ACH_NAME_OFFSET] == 0)
            freeIndex = index;
        else if (stricmp(curEntry->name, canonicalName) == 0)
            foundIndex = index;
        index++;
        rowPtr += ACH_ENTRY_SIZE;
        curEntry++;
    } while (index < ACH_ENTRY_COUNT);
    if (foundIndex < 0) {
        entryOffset = freeIndex * ACH_ENTRY_SIZE;
        blockAddr = (s32)sPendingAchievementsBlock;
        blockAddr += entryOffset;
        copyDst = (char *)(blockAddr + ACH_NAME_OFFSET);
        copyLimit = ACH_NAME_SIZE;
        goto copy;
        do {
            copyLimit--;
            if (copyLimit <= 0) {
                copyDst[-1] = 0;
                break;
            }
        copy:
            *copyDst++ = *canonicalName++;
        } while ((signed char)copyDst[-1] != 0);
        blockAddr = (s32)sPendingAchievementsBlock;
        blockAddr += entryOffset;
        blockAddr += statId * 4;
        *(s32 *)(blockAddr + ACH_VALUE_OFFSET) = amount;
    } else {
        blockAddr = (s32)sPendingAchievementsBlock;
        blockAddr += foundIndex * ACH_ENTRY_SIZE;
        blockAddr += statId * 4;
        *(s32 *)(blockAddr + ACH_VALUE_OFFSET) += amount;
    }
}

#pragma pop

extern s32 getOverlayFadeValue(void);
// TRUE when the race manager's state field at +0xDB0 is clear (no physics step
// or transition in progress) — the gate that allows achievements to be recorded.
/* True while the overlay fade is fully cleared (0), i.e. gameplay is live and achievement counters may be updated. */ s32 canRecordAchievements(void) {
    return getOverlayFadeValue() == 0;
}

extern s8 sCapExcitePoints;
extern s32 sMaxExcitePoints;
extern s32 getMaxExcitePoints(void);
/* Enable/disable capping of the excite-point counter and cache the MAX_EXCITE_POINTS unlockable value that addAchievementCounterValue clamps against. */ void setExcitePointsCapped(s8 capEnabled) {
    /* Sets the excite-point cap flag and caches the MAX_EXCITE_POINTS unlockable value used by addAchievementCounterValue. */
    sCapExcitePoints = capEnabled;
    sMaxExcitePoints = getMaxExcitePoints();
}

#pragma dont_inline off
#pragma scheduling invalid_target
