#include "revolution/BTE/stack/include/btm_api.h"
extern void fn_802E317C(const char *, ...);
extern void *memset(void *, int, unsigned long);
extern void resetStatRecord(void *);
extern void resetAnimPlayer(void);
extern unsigned int statManagerIsUnavailable(void);
#include "revolution/BTE/stack/btm/btm_int.h"
#include "revolution/BTE/stack/include/hcimsgs.h"
#include "revolution/BTE/gki/platform/gki_int.h"
#pragma cplusplus on
struct DummyBase_801CCDAC { int pad; };
struct Dummy_801CCDAC : DummyBase_801CCDAC { virtual int v0(); virtual int v1(int); virtual int v2(f32); };
static inline int fn_801CD130_dispatch(void *obj, f32 value) { return ((Dummy_801CCDAC *)obj)->v2(value); }
struct Dummy_801CD970 {
    virtual void v0();
    virtual void *v1(s32);
    virtual void v2();
    virtual void *v3(const char *);
};
static inline void *fn_801CD970_v1(void *obj, s32 arg) { return ((Dummy_801CD970 *)obj)->v1(arg); }
static inline void *fn_801CD970_v3(void *obj, const char *arg) { return ((Dummy_801CD970 *)obj)->v3(arg); }
#pragma cplusplus reset
extern f32 sStatOneFloat;
extern f32 sStatZeroFloat;
extern f32 lbl_80562A08;

#define STAT_HANDLER_LAYOUT_MOVED_UP
/* The award stat handler kept in sStatHandler (its heap name strings at
 * sStatHandlerStrings read "StatHandler::Create: ..." and "award_int"/"award_real").
 * createStatHandler allocates the 0x618 bytes, resetStatHandler initialises them and
 * resetAwardHandler resets them between races.  Only the fields the functions in this
 * file reach are named; the node pool at 0x44 holds the 0x14-byte stat nodes the
 * free list at 0x29C hands out. */
typedef struct {
    /* 0x00 */ u32 unknown0[4];
    /* 0x10 */ u8 paused;         // setStatHandlerPaused sets it, clearStatHandlerPaused clears it
    /* 0x11 */ s8 player[4];      // one byte per player slot
    /* 0x15 */ u8 pad15[3];
    /* 0x18 */ void *entries;     // entryCount stat entries, one pointer each
    /* 0x1C */ s32 entryCount;
    /* 0x20 */ u8 pad20[0x24];
    /* 0x44 */ u8 nodes[0x258];   // stat node pool, cleared by a reset
    /* 0x29C */ void *freeList;   // first free node, null when none
    /* 0x2A0 */ void **freeListTail; // last node's next link, &freeList when empty
    /* 0x2A4 */ s32 unknown2A4;
    /* 0x2A8 */ s32 pendingPlace; // place of the award queued, see queueAwardPlace
    /* 0x2AC */ s32 newCount;
    /* 0x2B0 */ s32 newEntry;     // -1 while none
    /* 0x2B4 */ s32 unknown2B4;   // -1 while none
    /* 0x2B8 */ f32 value;        // lbl_80562A08 (-999) while unset
    /* 0x2BC */ u8 hasValue;
    /* 0x2BD */ u8 pad2BD[3];
    /* 0x2C0 */ s32 state;        // statManagerIsComplete tests it for 3
    /* 0x2C4 */ f32 unknown2C4;
    /* 0x2C8 */ void *pool;       // 0x74-byte records, resetAnimPlayer clears +0x68
    /* 0x2CC */ void *actor[3];   // a reset sets their +0x4A and clears +0x4C
    /* 0x2D8 */ s32 unknown2D8;
    /* 0x2DC */ u8 pad2DC[0x29C];
    /* 0x578 */ f32 floats[10][4]; // reset to {1,0,0,0}
} StatHandler;

// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int isE3DemoOptionSet(void);
extern int getCurrentIdentSlot(void);
extern s32 *getRaceStateBlock(void);
extern int getRecordEntryCount(void);
extern int evaluateIntStat(int);
extern int setResourceOverrideFieldTrampoline(int, int);
extern int fn_80128668(void *);
#pragma push
#pragma small_data off
extern char lbl_80338024[];
extern char lbl_80338038[];
#pragma pop
extern int evaluateFloatStat(int);
extern void setResourceFloatOverride(int, f32);
extern int isChallengeTaskActive(void);
extern void pushAwardsRaceTime(int, int, f32);
extern s32 *sStatHandler;
extern unsigned char *getCarRecord();
extern int getRealCarRecordCount(void);
extern void setStatHandlerPaused(void);
extern void setRacerFlag(int);
extern void clearRacerFlag(int);
extern void destroyStatHandler(void);
extern int isCarSlotInUse(int);
extern void pushAwardsStatInt(int, int, int);
extern void pushAwardsStatValue(int, int, f32);
extern void queueAwardPlace(int, int);
extern signed char sStatManagerActive;
extern void releaseStatRecordBuffer(void *);
extern void releaseOwnedBufferSlot(void *);
typedef struct {
    s32 field0;
    s32 field4;
    s32 field8;
} Struct_801CE670;
void initStatBlockFields(s32);
void noopStatValueCallback(void);
void noopStub801CE6A0(void);
void noopStatManagerStub2(void);
void noopStatManagerStub(void);
void makeDescriptorKind5(Struct_801CE670*, s32, s32);
void makeDescriptorKind1(Struct_801CE670*, s32, s32);
void makeDescriptorKind3(Struct_801CE670*, s32, s32);
extern void refreshAllParticipantFlags(void);
extern void createStatHandler(void);
extern void resetAwardHandler(void);
/* Unless a boot option or challenge task blocks it, set the stat manager active flag, create the stat handler and refresh participant flags. */ void activateStatManager(void) {
    /* When not blocked and in the default state, mark active and run setup handlers. */
    if (isE3DemoOptionSet() == 0) {
        switch (isChallengeTaskActive()) {
        case 0:
            sStatManagerActive = 1;
            createStatHandler();
            refreshAllParticipantFlags();
            break;
        default:
            break;
        }
    }
}

/* Unless a boot option or challenge task blocks it, reset the award handler and refresh every participant's racer flag. */ void resetAwardsAndRefreshFlags(void) {
    /* Unless a global pause/block guard is set, reset the stats handler state
       and refresh the flags of every active participant. */
    if (isE3DemoOptionSet() || isChallengeTaskActive()) return;
    resetAwardHandler();
    refreshAllParticipantFlags();
}

/* Set the per-participant racer flag for one participant, unless a boot option (bit 10) or an active challenge task blocks it; see refreshAllParticipantFlags. */ void refreshParticipantFlag(int participantIndex) {
    /* Update one participant if awards/overlays are active and in the default mode. */
    if (isE3DemoOptionSet() != 0) goto done;
    switch (isChallengeTaskActive()) {
    case 0:
        goto action;
    default:
        goto done;
    }
action:
    setRacerFlag(participantIndex);
done:
    return;
}

/* If not blocked and in the active mode, triggers the per-player handler clearRacerFlag for this index. */
/* Clear the racer flag for playerIndex's car unless the boot option bit is set or a challenge task is active. */ void clearRacerFlagIfAllowed(int playerIndex) {
    if (isE3DemoOptionSet() != 0) goto done;
    switch (isChallengeTaskActive()) {
    case 0:
        goto action;
    default:
        goto done;
    }
action:
    clearRacerFlag(playerIndex);
done:
    return;
}

void refreshAllParticipantFlags(void) {
    /* Unless a boot option or challenge task blocks it, refresh the racer flag (setRacerFlag) for every real car record. */
    int carCount, carIndex;
    if (isE3DemoOptionSet() || isChallengeTaskActive()) return;
    carCount = getRealCarRecordCount();
    for (carIndex = 0; carIndex < carCount; carIndex++) setRacerFlag(carIndex);
}

/* Pause the stat manager unless a boot option or an active challenge sub-task blocks it. */ void pauseStatManagerIfAllowed(void) {
#define BootOptionBit_400 isE3DemoOptionSet
#define ChallengeSubTask_Active isChallengeTaskActive
#define StatManager_Pause setStatHandlerPaused
    /* Pause the stat manager unless a boot option or an active challenge sub-task blocks it. */
    if (BootOptionBit_400() || ChallengeSubTask_Active()) return;
    StatManager_Pause();
#undef BootOptionBit_400
#undef ChallengeSubTask_Active
#undef StatManager_Pause
}

extern void clearStatHandlerPaused(void);
/* If not blocked and in the default mode, clear the byte flag at offset 0x10
 * of the game-state object (clearStatHandlerPaused). */
/* Resume the stat manager after replay playback: unless the 0x400 boot option or an active challenge sub-task blocks it, clear the stat handler's paused flag (counterpart of pauseStatManager). */ void resumeStatManager(void) {
    if (isE3DemoOptionSet() || isChallengeTaskActive()) return;
    clearStatHandlerPaused();
}

extern void finalizePendingAwards(void);
/* Finalize pending awards when no boot option or challenge sub-task is blocking. */ void finalizePendingAwardsIfIdle(void) {
    /* Finalize pending awards when no boot option or challenge sub-task is blocking. */
    if (isE3DemoOptionSet() || isChallengeTaskActive()) return;
    finalizePendingAwards();
}

/* If not blocked and in the default mode, clears the active flag and runs cleanup. */
/* Unless a boot option or challenge task blocks it, clear the stat manager active flag and destroy the stat handler. */ void deactivateStatManager(void) {
    if (isE3DemoOptionSet() || isChallengeTaskActive()) return;
    sStatManagerActive = 0;
    destroyStatHandler();
}

/* Queue an award event for a player if awards are active and the player entry is valid. */
/* Queue an award event for a player if awards are active and the player entry is valid. */ void queuePlayerAward(int playerIndex, int awardValue) {
    if (isE3DemoOptionSet() || isChallengeTaskActive()) return;
    if (isCarSlotInUse(playerIndex)) {
        pushAwardsStatInt(0x22205, playerIndex, awardValue);
        queueAwardPlace(playerIndex, awardValue);
    }
}

extern void resetAwardHandler(void);
extern void createStatHandler(void);
extern void pushAward(int, int, int);
#pragma scheduling invalid_target
// pushAwardIfEnabled matches with invalid_target scheduling to preserve argument-copy order.
/* Push an award (playerIndex, count, rank) for a player, unless a boot option or an active challenge sub-task blocks awards. */ void pushAwardIfEnabled(int playerIndex, int count, int rank) {
    /* If not blocked and in state 0, forward (arg0, arg1, arg2) to pushAward. */
    if (isE3DemoOptionSet() != 0) goto done;
    switch (isChallengeTaskActive()) {
    case 0:
        goto action;
    default:
        goto done;
    }
action:
    pushAward(playerIndex, count, rank);
done:
    return;
}
#pragma scheduling on
/* Forward a player's race time to pushAwardsRaceTime when the boot option allows and the challenge task is inactive. */ void pushAwardsRaceTimeIfEnabled(int playerIndex, int pushEnabled, f32 raceTime) {
    /* Conditionally forwards to pushAwardsRaceTime when not blocked by isE3DemoOptionSet and
     * isChallengeTaskActive indicates case 0. */
    if (isE3DemoOptionSet() != 0) goto done;
    switch (isChallengeTaskActive()) {
    case 0:
        goto action;
    default:
        goto done;
    }
action:
    pushAwardsRaceTime(playerIndex, pushEnabled, raceTime);
done:
    return;
}
#pragma scheduling on
/* Event/award gate the progress dispatchers call as (progressId, eventId, category):
 * it evaluates the gate (boot option bit 0x400, then an active challenge sub-task) and
 * dispatches nothing in this build. */
void checkAwardGate(int progressId, int eventId, int category) {
    if (isE3DemoOptionSet() == 0) {
        if (isChallengeTaskActive() != 0) return;
    }
}

/* Dispatches an event through pushAwardsStatInt when not in a blocked state. */
/* When not blocked by a boot option or challenge task, forwards the award stat value (statType, carIndex, count) to pushAwardsStatInt. */ void pushAwardStatEvent(int statType, int carIndex, int count) {
    if (isE3DemoOptionSet() != 0) goto done;
    switch (isChallengeTaskActive()) {
    case 0:
        goto action;
    default:
        goto done;
    }
action:
    pushAwardsStatInt(statType, carIndex, count);
done:
    return;
}

/* If not blocked by isE3DemoOptionSet, forwards the call to pushAwardsStatValue when isChallengeTaskActive() returns 0. */
/* Gate-kept push of a float stat value: forward (statType, carIndex, value) to pushAwardsStatValue unless a boot option or an active challenge sub-task blocks awards. */ void pushAwardsStat(int statType, int carIndex, f32 value) {
    if (isE3DemoOptionSet() != 0) goto done;
    switch (isChallengeTaskActive()) {
    case 0:
        goto action;
    default:
        goto done;
    }
action:
    pushAwardsStatValue(statType, carIndex, value);
done:
    return;
}

extern void fn_801CD970(int);
/* If not blocked by isE3DemoOptionSet and mode isChallengeTaskActive is 0, perform action fn_801CD970. */
/* Run the award-entry overlay update (fn_801CD970) for one player, unless boot option bit 10 is set or a challenge task is active. */ void updateAwardEntryDisplay(int arg0) {
    if (isE3DemoOptionSet() != 0) goto done;
    switch (isChallengeTaskActive()) {
    case 0:
        goto action;
    default:
        goto done;
    }
action:
    fn_801CD970(arg0);
done:
    return;
}

extern void initStatManagerBlock(void);
/* Set up the stats/awards manager's stat block at startup, unless a boot option
   (bit 0x400) or an active challenge sub-task is holding the game in another mode. */
void initStatManagerAtStartup(void) {
    if (isE3DemoOptionSet() || isChallengeTaskActive()) return;
    initStatManagerBlock();
}

extern void updateAwardsResultPanel(void);
/* Per-frame tick of the awards/stat manager while the awards screen sits in its
   waiting step (drawAwardsScreen runs this for state 2): updateAwardsResultPanel refreshes the
   results panel hanging off the manager (stat rows, names, times, progress) and
   fires the screen's finish message once that panel reaches its done state.
   Nothing runs while a boot option (bit 0x400) or a live challenge sub-task
   keeps the stat manager off altogether. */
void tickAwardsScreenWaiting(void) {
    if (isE3DemoOptionSet() || isChallengeTaskActive()) return;
    updateAwardsResultPanel();
}

extern int statManagerIsComplete(void);
s32 areAwardStatsReady(void) {
    /* Gate the awards screen asks before letting the confirm button (event 0x58)
     * move it out of its waiting step (handleAwardsScreenMessage, state 1 -> 2 -> 3):
     * 1 when there is nothing left to wait for.  The award stat manager is not
     * running while boot option bit 0x400 is set or a challenge sub-task is up,
     * and otherwise the wait is over once the stat manager is complete. */
    if (isE3DemoOptionSet() != 0 || isChallengeTaskActive() != 0) {
        return 1;
    }
    return statManagerIsComplete();
}

extern void releaseStatManagerStats(void);
/* Run the award stat manager's teardown, unless the boot option bit or an active
 * challenge sub-task means the stats should be left in place. */
void releaseStatsIfIdle(void) {
    if (isE3DemoOptionSet() || isChallengeTaskActive()) return;
    releaseStatManagerStats();
}

/* Void tail-call wrapper around canAccessStats; result discarded (called from initResultsOverlay). */ void canAccessStatsThunk(void) {
    /* Check whether a stat context/index is currently available (wrapper around stat access check). */
    canAccessStats();
}

#pragma dont_inline on
/* Award_statMatches: 1 when the stat object a slot of the StatHandler's stat
   array points to carries the stat type being looked for (its type word at
   +0x04, e.g. 0x22205 or 0x20507). The Awards code scans the array
   (sStatHandler + 0x18, count at +0x1C) with this and reports
   "Awards: can't find stat info for type %d!" when no slot matches. */
/* Award_statMatches: 1 when the stat object a slot of the StatHandler's stat
   array points to carries the stat type being looked for (its type word at
   +0x04, e.g. 0x22205 or 0x20507). The Awards code scans the array
   (sStatHandler + 0x18, count at +0x1C) with this and reports
   "Awards: can't find stat info for type %d!" when no slot matches. */
int awardStatMatches(int *statSlot, int statType) {
#define Award_statGetType getStatTypeWord
    int result = 0;
    if (statSlot != 0 && statType == Award_statGetType(*statSlot)) {
        result = 1;
    }
#undef Award_statGetType
    return result;
}
#pragma dont_inline reset

#pragma push
#pragma use_lmw_stmw off
extern char sStatHandlerStrings[];
extern char lbl_80338010[];
extern void *operatorNew(s32, void *);
extern s32 getContestSlotCount(void);
extern void *initRecordValueInPlaceCopy(void *, s32, s32, s32, s32);
extern void *initRecordValueInPlace(void *, s32, s32, s32, s32);
extern void initRecordValue(void *, s32, s32, s32, s32);
extern s32 statValueIsSet(void *);
extern s32 recordSortsBefore(void *, void *);
extern void Abend_Panic(char *, s32);
#pragma pool_strings off
void *createStatEntry(s32 arg0, void *arg1, s32 arg2) {
    struct Ctx {
        void *arg1;
        s32 arg0;
        void *result;
        s32 j;
        s32 i;
        s32 best;
        s32 best2;
    } c;
    s32 mode;
    void *item_1;
    void *item_2;
    void *item_3;
    void *item_4;

    mode = arg0 & 0x300;
    c.arg1 = arg1;
    c.arg0 = arg0;

    switch (mode) {
    default:
        ((void (*)(char *, ...))Abend_Panic)("StatHandler::Create: stat type %x has invalid data type flag %x", c.arg0, mode);
    case 0x200: {
        s32 sp2[9], sp[9];
        c.result = operatorNew(0x10, "award_int");
        if (c.result) {
            item_1 = operatorNew(0x24, "int_stat");
            if (item_1) {
                item_1 = initRecordValueInPlaceCopy(item_1, getCurrentIdentSlot(), c.arg0, *(s32 *)c.arg1, *(s32 *)((char *)c.arg1 + 4));
            }
            *(void **)c.result = item_1;
            *(void **)((char *)c.result + 4) = lbl_80338024;
            *(void **)((char *)c.result + 8) = 0;
            *(s32 *)((char *)c.result + 0xC) = 0;
            c.i = 0;
            c.j = 0;
            c.best2 = -1;
            c.best = -1;
            for (c.j = 0; c.j < 3; c.j++) {
                for (c.i = 0; c.i < getContestSlotCount(); c.i++) {
                    if (c.i == *(s32 *)c.arg1 && c.j == *(s32 *)((char *)c.arg1 + 4)) {
                        continue;
                    }
                    initRecordValue(sp, getCurrentIdentSlot(), c.arg0, c.i, c.j);
                    if (statValueIsSet(sp)) {
                        if (c.best < 0) {
                            c.best = c.i;
                            c.best2 = c.j;
                        } else {
                            initRecordValue(sp2, getCurrentIdentSlot(), c.arg0, c.best, c.best2);
                            if (recordSortsBefore(sp, sp2)) {
                                c.best = c.i;
                                c.best2 = c.j;
                            }
                        }
                    }
                }
            }
            if (c.best >= 0) {
                item_2 = operatorNew(0x24, "int_stat");
                if (item_2) {
                    item_2 = initRecordValueInPlaceCopy(item_2, getCurrentIdentSlot(), c.arg0, c.best, c.best2);
                }
                *(void **)((char *)c.result + 8) = item_2;
            }
        }
        return c.result;
    }
    case 0x100: {
        s32 sp2[9], sp[9];
        c.result = operatorNew(0x10, "award_real");
        if (c.result) {
            item_3 = operatorNew(0x24, "real_stat");
            if (item_3) {
                item_3 = initRecordValueInPlace(item_3, getCurrentIdentSlot(), c.arg0, *(s32 *)c.arg1, *(s32 *)((char *)c.arg1 + 4));
            }
            *(void **)c.result = item_3;
            *(void **)((char *)c.result + 4) = lbl_80338010;
            *(void **)((char *)c.result + 8) = 0;
            *(s32 *)((char *)c.result + 0xC) = 0;
            c.i = 0;
            c.j = 0;
            c.best = -1;
            c.best2 = -1;
            for (c.j = 0; c.j < 3; c.j++) {
                for (c.i = 0; c.i < getContestSlotCount(); c.i++) {
                    if (c.i == *(s32 *)c.arg1 && c.j == *(s32 *)((char *)c.arg1 + 4)) {
                        continue;
                    }
                    initRecordValue(sp, getCurrentIdentSlot(), c.arg0, c.i, c.j);
                    if (statValueIsSet(sp)) {
                        if (c.best < 0) {
                            c.best = c.i;
                            c.best2 = c.j;
                        } else {
                            initRecordValue(sp2, getCurrentIdentSlot(), c.arg0, c.best, c.best2);
                            if (recordSortsBefore(sp, sp2)) {
                                c.best = c.i;
                                c.best2 = c.j;
                            }
                        }
                    }
                }
            }
            if (c.best >= 0) {
                item_4 = operatorNew(0x24, "real_stat");
                if (item_4) {
                    item_4 = initRecordValueInPlace(item_4, getCurrentIdentSlot(), c.arg0, c.best, c.best2);
                }
                *(void **)((char *)c.result + 8) = item_4;
            }
        }
        return c.result;
    }
    }
}
#pragma pool_strings reset

void *__dt__Q34nw4r2ef6EffectFv_801CBCA4(void *arg0, int arg1) {
    /* Destructor for nw4r2ef::Effect variant: restore vtable at +4, run cleanup, and optionally free. */
    extern void releaseEffectOwnedBuffer(void *);
    if (arg0) {
        *(void **)((char *)arg0 + 4) = lbl_80338038;
        releaseEffectOwnedBuffer(arg0);
        if (arg1 > 0)
            fn_80128668(arg0);
    }
    return arg0;
}

/* Free the buffer owned at offset 0 of the effect object, if any, and clear the pointer. */ void releaseEffectOwnedBuffer(void *object) {
    /* If the object owns a buffer at offset 0, free it and clear the pointer. */
    void *ownedBuffer = *(void **)object;
    if (ownedBuffer != NULL) {
        fn_80128668(ownedBuffer);
        *(void **)object = NULL;
    }
}

/* Bounded string copy the game inlines everywhere: copies src into dst including the
   terminator, at most n bytes; when n runs out the last byte written is replaced by 0. */
#define STRNCPY_801CBD48(dst, src, n)                  \
    do {                                               \
        const char *s_ = (const char *)(src);          \
        int n_ = (n);                                  \
        char *d_ = (char *)(dst);                      \
        while ((*d_++ = *s_++) != 0) {                 \
            if (--n_ <= 0) { d_[-1] = 0; break; }      \
        }                                              \
    } while (0)
extern void *getContestSlotEntry(s32);
extern char *getLocalizedText(char *);
extern void formatTenthsTime(void *, s32, f32);
extern void formatGroupedInt(void *, s32, s32);
extern char *__AXGetStackHead(s32);
extern f32 getStatCurrentValue(void *);
extern void getContestEntryCountByIndex(int, s32, s32);
extern char *getIdentSlotName(int);
extern void startArtAnim(s32, s32);
extern void pauseArtAnim(s32, s32);
extern void advanceAnimPlayer(s32);
extern f32 sRevealStep;
extern f32 sRevealGain;
extern f32 sNeg19Float;
extern f32 sThreeFloat;
extern f32 sTwentySevenFloat;
extern f32 sNeg36Float;
extern f32 sTwentyFloat;
#pragma push
#pragma processor 750
/**
 * Fills the awards result panel (the sStatHandler's +0x2C0 sub-panel) from the
 * current stat handler state: picks new-record vs saved-record text, formats the
 * best time and count, lays out the top-5 record rows, then runs the panel's
 * 0->1->2->3 reveal animation state machine and eases the final stat values into
 * the handler's display fields. `panel` is the result-panel struct, `statKey`
 * the (type, index) pair selecting which stat to show.
 */
void fillResultPanelText(void *panel, void *statKey) {
    extern char sBlankString[4];
    extern f32 sTimeInvalidSentinel[];
    extern char sDashPlaceholder[4];
    extern void *getContestRecordEntry(s32, s32, s32);
    extern f32 s_floatEpsilon[];
    char *strings = sStatHandlerStrings;
    u8 *obj = (u8 *)panel;
    s32 *key = (s32 *)statKey;
    s32 sp8[9];
    s32 i;
    u8 *slot;
    char *s1;
    register char *s2;
    long isX;
    unsigned long valid;
    long idx;

    if (*(s32 *)(obj + 8) == 0 || sStatHandler == 0) {
        return;
    }
    initRecordValueInPlace(sp8, getCurrentIdentSlot(), 0x20507, key[0], key[1]);
    isX = *(s32 *)((u8 *)getContestSlotEntry(key[0]) + 8) == 0x180302;
    s2 = isX ? getLocalizedText(strings + 0x108) : getLocalizedText(strings + 0x120);
    s1 = isX ? getLocalizedText(strings + 0xC4) : getLocalizedText(strings + 0xE0);
    if (isX) {
        STRNCPY_801CBD48(obj + 0x276, getLocalizedText(strings + 0x140), 0x40);
    } else {
        STRNCPY_801CBD48(obj + 0x276, getLocalizedText(strings + 0x154), 0x40);
    }
    if (*((u8 *)sStatHandler + 0x2BC) != 0 &&
        ((s32 (*)(void *, f32))evaluateFloatStat)(sp8, *(f32 *)((u8 *)sStatHandler + 0x2B8)) != 0) {
        STRNCPY_801CBD48(obj + 0x19C, sBlankString, 100);
        STRNCPY_801CBD48(obj + 0x200, s1, 100);
        formatTenthsTime(obj + 0x188, 0x14, *(f32 *)((u8 *)sStatHandler + 0x2B8));
    } else {
        STRNCPY_801CBD48(obj + 0x200, sBlankString, 100);
        STRNCPY_801CBD48(obj + 0x19C, s2, 100);
        if (statValueIsSet(sp8)) {
            formatTenthsTime(obj + 0x188, 0x14, getStatCurrentValue(sp8));
        } else {
            formatTenthsTime(obj + 0x188, 0x14, -sTimeInvalidSentinel[0]);
        }
    }
    formatGroupedInt(obj + 0x14C, 0x14, *(s32 *)((u8 *)sStatHandler + 0x2AC));
    {
        s32 v = *(s32 *)((u8 *)sStatHandler + 0x2B0);
        STRNCPY_801CBD48(obj + 0x160, v != -1 ? __AXGetStackHead(v) : sBlankString, 0x14);
    }
    if (*((u8 *)sStatHandler + 0x2BC) != 0) {
        formatTenthsTime(obj + 0x174, 0x14, *(f32 *)((u8 *)sStatHandler + 0x2B8));
    } else {
        formatTenthsTime(obj + 0x174, 0x14, -sTimeInvalidSentinel[0]);
    }
    getContestEntryCountByIndex(getCurrentIdentSlot(), key[0], key[1]);
    slot = obj + 0x20;
    for (i = 0; i < 5; i++, slot += 0x3C) {
        s32 *e = (s32 *)((void *(*)(int, s32, s32, s32))getContestRecordEntry)(getCurrentIdentSlot(), key[0], key[1], i);
        if (e != 0) {
            formatGroupedInt(slot, 0x14, e[1]);
            STRNCPY_801CBD48(slot + 0x14, e[2] != -1 ? __AXGetStackHead(e[2]) : sBlankString, 0x14);
            formatTenthsTime(slot + 0x28, 0x14, *(f32 *)&e[3]);
        } else {
            STRNCPY_801CBD48(slot, sDashPlaceholder, 0x14);
            STRNCPY_801CBD48(slot + 0x14, sDashPlaceholder, 0x14);
            formatTenthsTime(slot + 0x28, 0x14, -sTimeInvalidSentinel[0]);
        }
    }
    STRNCPY_801CBD48(obj + 0x264, getIdentSlotName(getCurrentIdentSlot()), 0x12);
    valid = 0;
    idx = *(s32 *)((u8 *)sStatHandler + 0x2B4);
    if ((int)idx >= 0 && (u32)idx < 5) {
        valid = 1;
    }
    switch (*(s32 *)obj) {
    case 0:
        startArtAnim(*(s32 *)(obj + 8), *(s32 *)(obj + 0x1C));
        *(s32 *)obj = 1;
        break;
    case 1: {
        register u8 *o;
        s32 k;
        if (*(s32 *)(obj + 0x18) == 0) {
            break;
        }
        o = *(u8 **)(obj + 0xC);
        if (o) {
            o[0x4A] = 0;
            o[0x4B] = 1;
            o[0x49] = 1;
        }
        k = *(s32 *)((u8 *)sStatHandler + 0x2B4);
        if (k >= 0 && *(s32 *)(obj + 0x18) - 1 > k) {
            break;
        }
        pauseArtAnim(*(s32 *)(obj + 8), *(s32 *)(obj + 0x1C));
        o = *(u8 **)(obj + 0xC);
        if (o) {
            o[0x4A] = 1;
            o[0x4C] = 0;
        }
        if (valid) {
            o = *(u8 **)(obj + 0x10);
            if (o != 0) {
                o[0x49] = 1;
                o[0x4B] = 0;
                o[0x4A] = 0;
            }
        } else {
            o = *(u8 **)(obj + 0x14);
            if (o) {
                o[0x49] = 1;
                o[0x4B] = 0;
                o[0x4A] = 0;
            }
        }
        *(s32 *)obj = 2;
        break;
    }
    case 2: {
        f32 t = sRevealStep + *(f32 *)(obj + 4);
        *(f32 *)(obj + 4) = (sStatOneFloat < t) ? sStatOneFloat : t;
        if ((f32)__fabs(*(f32 *)(obj + 4) - sStatOneFloat) <= s_floatEpsilon[0]) {
            *(s32 *)obj = 3;
        }
        break;
    }
    case 3:
        break;
    default:
        ((void (*)(char *, ...))Abend_Panic)(strings + 0x16C, *(s32 *)obj);
        break;
    }
    if (valid) {
        f32 a = sStatOneFloat + sRevealGain * *(f32 *)(obj + 4);
        f32 b = sNeg19Float * *(f32 *)(obj + 4);
        f32 c = sThreeFloat * *(f32 *)(obj + 4);
        f32 d = sTwentySevenFloat * *(f32 *)(obj + 4);
        f32 g = sNeg36Float;
        *(f32 *)(obj + 0x2CC) = b;
        *(f32 *)(obj + 0x2B8) = a;
        *(f32 *)(obj + 0x2D8) = a;
        *(f32 *)(obj + 0x2C8) = a;
        *(f32 *)(obj + 0x2E8) = a;
        *(f32 *)(obj + 0x2EC) = d;
        *(f32 *)(obj + 0x2DC) = c;
        *(f32 *)(obj + idx * 16 + 0x2F8) = a;
        *(f32 *)(obj + idx * 16 + 0x2FC) = g * *(f32 *)(obj + 4);
    }
    {
        register f32 zeroVal = sStatZeroFloat;
        f32 oneVal = sStatOneFloat;
        *(f32 *)(obj + 0x34C) = zeroVal;
        *(f32 *)(obj + 0x348) = oneVal;
        *(f32 *)(obj + 0x350) = zeroVal;
        *(f32 *)(obj + 0x354) = zeroVal;
        if (!valid) {
            *(f32 *)(obj + 0x350) = zeroVal + sTwentyFloat * *(f32 *)(obj + 4);
        }
    }
    advanceAnimPlayer(*(s32 *)(obj + 8));
}
#pragma pop

extern int createSaveObject(void *);
extern int lookupStatTypeById(int);
extern void initInlinePtrVec7(void *);
extern void initStatFreeList(void *);
extern void *initSoundNameBlock(void *);
extern void **ptrVecPushSlot(void *);
extern void *createStatEntry();
extern void setSoundObjectVolume(void *, float);
extern void resetStatHandler(void *);
extern void *createSoundObject(void *, int);
extern void *ArtSetGet(void *);
extern float lbl_80562A04;
#pragma push
#pragma opt_common_subs off
#pragma opt_loop_invariants off
/* Allocate the StatHandler, set up its entry vector, stat-node free list, save/sound/art objects and one entry per stat type, then publish it in sStatHandler. */ void createStatHandler(void) {
    char *statStrings;
    void *handler;
    int statType;
    s32 *raceState;
    void *entry;
    void **entrySlot;
    void *soundObj;

    statStrings = sStatHandlerStrings;
    handler = operatorNew(0x618, statStrings + 0x190);
    if (handler != 0) {
        initInlinePtrVec7((char *)handler + 0x18);
        initStatFreeList((char *)handler + 0x29C);
        initSoundNameBlock((char *)handler + 0x2C0);
        *(int *)((char *)handler + 0x40) = createSaveObject(statStrings + 0x19C);
        *(int *)((char *)handler + 0x2A4) = createSaveObject(statStrings + 0x1AC);
        *((unsigned char *)handler + 0x10) = 0;
        raceState = getRaceStateBlock();
        *(s32 *)handler = raceState[0];
        *((s32 *)handler + 1) = raceState[2];
        *((unsigned char *)handler + 0x11) = 1;
        *((unsigned char *)handler + 0x12) = 1;
        *((unsigned char *)handler + 0x13) = 1;
        *((unsigned char *)handler + 0x14) = 1;
        statType = 1;
        do {
            int mode = lookupStatTypeById(statType);
            entry = ((void *(*)(int, void *))createStatEntry)(mode, handler);
            entrySlot = ptrVecPushSlot((char *)handler + 0x18);
            statType++;
            *entrySlot = entry;
        } while (statType <= 7);
        soundObj = createSoundObject(statStrings + 0x1BC, 1);
        *(void **)((char *)handler + 8) = soundObj;
        if (soundObj != 0)
            setSoundObjectVolume(soundObj, 0.5f);
        *(void **)((char *)handler + 0xC) = ArtSetGet(statStrings + 0x1C8);
        resetStatHandler(handler);
    }
    sStatHandler = (s32 *)handler;
}
#pragma pop
/* Prepares a freshly created award stat handler for its first race: hands every
 * entry of the current stat set back to its record, empties the node pool and
 * the free list that hands its nodes out, and returns the handler's counters,
 * its queued award and the ten float groups at the end of it to their starting
 * values.  The record pool the award objects share is cleared and those three
 * objects are told to start over.  createStatHandler (StatHandler::Create) calls it on
 * the new handler before sStatHandler points at it; resetAwardHandler is the same
 * reset once the handler is installed.  Nothing happens while it is paused.
 * The reset values are written through volatile pointers, so the compiler keeps
 * every one of them, in this order, in the handler. */
void resetStatHandler(void *object) {
    StatHandler *handler = (StatHandler *)object;
    register s32 byteOffset;
    register s32 index;
    s32 invalidIndex;
    void *statEntry;
    void *actor;
    void *pool;
    f32 one;
    f32 zero;
    f32 unsetValue;
    if (handler->paused != 0) return;
    index = 0;
    byteOffset = 0;
    while (index < handler->entryCount) {
        statEntry = *(void **)((u8 *)handler->entries + byteOffset);
        if (statEntry != 0) resetStatRecord(*(void **)statEntry);
        byteOffset += 4;
        ++index;
    }
    handler->freeListTail = &handler->freeList;
    index = 0;
    handler->freeList = (void *)index;
    memset(handler->nodes, index, sizeof(handler->nodes));
    zero = sStatZeroFloat;
    invalidIndex = -1;
    one = sStatOneFloat;
    unsetValue = lbl_80562A08;
    *(volatile s32 *)&handler->pendingPlace = index;
    *(volatile s32 *)&handler->newCount = index;
    *(volatile s32 *)&handler->newEntry = invalidIndex;
    *(volatile s32 *)&handler->unknown2B4 = invalidIndex;
    *(volatile f32 *)&handler->value = unsetValue;
    *(volatile u8 *)&handler->hasValue = index;
    *(volatile s32 *)&handler->state = index;
    *(volatile f32 *)&handler->unknown2C4 = zero;
    *(volatile s32 *)&handler->unknown2D8 = index;
    *(volatile f32 *)&handler->floats[0][0] = one;
    *(volatile f32 *)&handler->floats[0][1] = zero;
    *(volatile f32 *)&handler->floats[0][2] = zero;
    *(volatile f32 *)&handler->floats[0][3] = zero;
    *(volatile f32 *)&handler->floats[1][0] = one;
    *(volatile f32 *)&handler->floats[1][1] = zero;
    *(volatile f32 *)&handler->floats[1][2] = zero;
    *(volatile f32 *)&handler->floats[1][3] = zero;
    *(volatile f32 *)&handler->floats[2][0] = one;
    *(volatile f32 *)&handler->floats[2][1] = zero;
    *(volatile f32 *)&handler->floats[2][2] = zero;
    *(volatile f32 *)&handler->floats[2][3] = zero;
    *(volatile f32 *)&handler->floats[3][0] = one;
    *(volatile f32 *)&handler->floats[3][1] = zero;
    *(volatile f32 *)&handler->floats[3][2] = zero;
    *(volatile f32 *)&handler->floats[3][3] = zero;
    *(volatile f32 *)&handler->floats[4][0] = one;
    *(volatile f32 *)&handler->floats[4][1] = zero;
    *(volatile f32 *)&handler->floats[4][2] = zero;
    *(volatile f32 *)&handler->floats[4][3] = zero;
    *(volatile f32 *)&handler->floats[5][0] = one;
    *(volatile f32 *)&handler->floats[5][1] = zero;
    *(volatile f32 *)&handler->floats[5][2] = zero;
    *(volatile f32 *)&handler->floats[5][3] = zero;
    *(volatile f32 *)&handler->floats[6][0] = one;
    *(volatile f32 *)&handler->floats[6][1] = zero;
    *(volatile f32 *)&handler->floats[6][2] = zero;
    *(volatile f32 *)&handler->floats[6][3] = zero;
    *(volatile f32 *)&handler->floats[7][0] = one;
    *(volatile f32 *)&handler->floats[7][1] = zero;
    *(volatile f32 *)&handler->floats[7][2] = zero;
    *(volatile f32 *)&handler->floats[7][3] = zero;
    *(volatile f32 *)&handler->floats[8][0] = one;
    *(volatile f32 *)&handler->floats[8][1] = zero;
    *(volatile f32 *)&handler->floats[8][2] = zero;
    *(volatile f32 *)&handler->floats[8][3] = zero;
    pool = *(void * volatile *)&handler->pool;
    *(volatile f32 *)&handler->floats[9][0] = one;
    *(volatile f32 *)&handler->floats[9][1] = zero;
    *(volatile f32 *)&handler->floats[9][2] = zero;
    *(volatile f32 *)&handler->floats[9][3] = zero;
    if (pool != 0) ((void (*)(void *))resetAnimPlayer)(pool);
    actor = handler->actor[0];
    if (actor != 0) { ((u8 *)actor)[0x4A] = 1; ((u8 *)actor)[0x4C] = 0; }
    actor = handler->actor[1];
    if (actor != 0) { ((u8 *)actor)[0x4A] = 1; ((u8 *)actor)[0x4C] = 0; }
    actor = handler->actor[2];
    if (actor != 0) { ((u8 *)actor)[0x4A] = 1; ((u8 *)actor)[0x4C] = 0; }
}
#pragma scheduling on

/* Set a SoundObject's primary volume (float at +0x08), queuing it via the changed flag at +0x4D only when it differs. */ void setSoundObjectVolume(void *sndObj, f32 volume) {
    /* Set this object's float field at +8 to value, flagging +0x4D when it changes. */
    if (volume != *(f32 *)((u8 *)sndObj + 8)) {
        *(f32 *)((u8 *)sndObj + 8) = volume;
        *(u8 *)((u8 *)sndObj + 0x4D) = 1;
    }
}

/* A growable array of pointers: `data` holds the slots, `count` the number used. */
typedef struct PtrVec { void **data; s32 count; } PtrVec;

/* Reserve the next slot of a pointer vector: return the address of slot `count` and advance the vector's count. */ void **ptrVecPushSlot(void *vec) {
    /* Reserve the next slot of a pointer vector: return the address of slot `count` and advance the vector's count. */
    s32 index = ((PtrVec *)vec)->count;
    void **data = ((PtrVec *)vec)->data;
    ((PtrVec *)vec)->count = index + 1;
    return (void **)((s32)data + (index << 2));
}

extern void *memset(void *, int, unsigned long);
/* Initialize a sound-name sub-block: clear the four leading int fields, then fill every fixed-size name slot with the placeholder string "zzz". */ /* Initialize a sound-name sub-block: clear the four leading int fields, then fill every fixed-size name slot with the placeholder string "zzz". */ void *initSoundNameBlock(void *names) {
    unsigned char *loopEnd;
    unsigned char *nameSlot;
    long zero;
    unsigned char *namesBase;
    zero = 0;
    namesBase = (unsigned char *)names;
    loopEnd = namesBase + 0x14C;
    nameSlot = namesBase + 0x20;
    *(long *)(namesBase + 8) = zero;
    *(long *)(namesBase + 0xC) = zero;
    *(long *)(namesBase + 0x10) = zero;
    *(long *)(namesBase + 0x14) = zero;
    do {
        memset(nameSlot, 0x7A, 3);
        nameSlot[3] = zero;
        memset(nameSlot + 0x14, 0x7A, 3);
        nameSlot[0x17] = zero;
        memset(nameSlot + 0x28, 0x7A, 3);
        nameSlot[0x2B] = zero;
        nameSlot += 0x3C;
    } while (nameSlot < (namesBase + 0x14C));
    memset((namesBase + 0x14C), 0x7A, 3);
    namesBase[0x14F] = 0;
    memset(namesBase + 0x160, 0x7A, 3);
    namesBase[0x163] = 0;
    memset(namesBase + 0x174, 0x7A, 3);
    namesBase[0x177] = 0;
    memset(namesBase + 0x188, 0x7A, 3);
    namesBase[0x18B] = 0;
    memset(namesBase + 0x19C, 0x7A, 3);
    namesBase[0x19F] = 0;
    memset(namesBase + 0x200, 0x7A, 3);
    namesBase[0x203] = 0;
    memset(namesBase + 0x264, 0x7A, 3);
    namesBase[0x267] = 0;
    memset(namesBase + 0x276, 0x7A, 3);
    namesBase[0x279] = 0;
    return names;
}

/* Initialize the stat-node free-list head: empty head at +0 and tail pointing back at the head at +4. */ void initStatFreeList(void *freeList) {
    /* Initialize the stat-node free-list head: empty head at +0 and tail pointing back at the head at +4. */
    typedef struct {
        void *head;
        void **tail;
    } FreeListHead;
    FreeListHead *list = (FreeListHead *)freeList;
    list->tail = &list->head;
    list->head = 0;
}

/* Initializes a 7-slot pointer vector backed by inline storage at +0xC (count 0, capacity 7). */ void initInlinePtrVec7(void *vec) {
    /* Initialize a collection object: point its items at the inline storage
     * at +0xC, set the element count (+0x4) to 0 and its capacity (+0x8) to 7. */
    *(int *)vec = (int)((char *)vec + 0xC);
    *(int *)((char *)vec + 8) = 7;
    *(int *)((char *)vec + 4) = 0;
}

/* The StatHandler layout is at the top of this file, above resetStatHandler. */

#pragma scheduling invalid_target
/* Resets the award stat handler in sStatHandler between races: hands every entry
 * of the current stat set back to its record, empties the node pool and its free
 * list, and returns the handler's counters, its queued award and the ten float
 * groups at the end of it to their starting values.  The three objects it draws
 * the awards with are told to start over, and the record pool they share is
 * cleared.  Nothing happens while the handler is paused. */
/* Reset the award stat handler (sStatHandler) between races: release entries, clear the node pool and free list, restore counters/values/floats, and restart the three actors. */ void resetAwardHandler(void) {
    void *entry;
    f32 one;
    f32 zero;
    register s32 index;
    register u32 byteOffset;
    f32 unset;
    register StatHandler *handler;
    void *actor;
    void *pool;

    handler = (StatHandler *)sStatHandler;
    if (handler->paused != 0) return;
    index = 0;
    byteOffset = 0;
    for (; index < handler->entryCount; byteOffset += 4, ++index) {
        entry = *(void **)((char *)handler->entries + byteOffset);
        if (entry) resetStatRecord(*(void **)entry);
    }
    /* index is still zero from here on: the reset values are written from it. */
    index = 0;
    handler->freeList = (void *)index;
    handler->freeListTail = &handler->freeList;
    memset(handler->nodes, index, sizeof(handler->nodes));
    handler->pendingPlace = index;
    unset = lbl_80562A08;
    handler->newCount = index;
    zero = sStatZeroFloat;
    handler->newEntry = -1;
    one = sStatOneFloat;
    handler->unknown2B4 = -1;
    handler->value = unset;
    handler->hasValue = index;
    handler->state = index;
    handler->unknown2C4 = zero;
    handler->unknown2D8 = index;
    handler->floats[0][0] = one; handler->floats[0][1] = zero;
    handler->floats[0][2] = zero; handler->floats[0][3] = zero;
    handler->floats[1][0] = one; handler->floats[1][1] = zero;
    handler->floats[1][2] = zero; handler->floats[1][3] = zero;
    handler->floats[2][0] = one; handler->floats[2][1] = zero;
    handler->floats[2][2] = zero; handler->floats[2][3] = zero;
    handler->floats[3][0] = one; handler->floats[3][1] = zero;
    handler->floats[3][2] = zero; handler->floats[3][3] = zero;
    handler->floats[4][0] = one; handler->floats[4][1] = zero;
    handler->floats[4][2] = zero; handler->floats[4][3] = zero;
    handler->floats[5][0] = one; handler->floats[5][1] = zero;
    handler->floats[5][2] = zero; handler->floats[5][3] = zero;
    handler->floats[6][0] = one; handler->floats[6][1] = zero;
    handler->floats[6][2] = zero; handler->floats[6][3] = zero;
    handler->floats[7][0] = one; handler->floats[7][1] = zero;
    handler->floats[7][2] = zero; handler->floats[7][3] = zero;
    handler->floats[8][0] = one; handler->floats[8][1] = zero;
    handler->floats[8][2] = zero; handler->floats[8][3] = zero;
    handler->floats[9][0] = one; handler->floats[9][1] = zero;
    handler->floats[9][2] = zero; handler->floats[9][3] = zero;
    pool = handler->pool;
    if (pool != 0) ((void (*)(void *))resetAnimPlayer)(pool);
    actor = handler->actor[0];
    if (actor) {
        *(unsigned char *)((char *)actor + 0x4A) = 1;
        *(unsigned char *)((char *)actor + 0x4C) = 0;
    }
    actor = handler->actor[1];
    if (actor) {
        *(unsigned char *)((char *)actor + 0x4A) = 1;
        *(unsigned char *)((char *)actor + 0x4C) = 0;
    }
    actor = handler->actor[2];
    if (actor) {
        *(unsigned char *)((char *)actor + 0x4A) = 1;
        *(unsigned char *)((char *)actor + 0x4C) = 0;
    }
}
#pragma scheduling on
// Enables a per-racer flag byte (offset +0x11) in the race UI/state block for the current racer slot.
/* Set the per-racer flag byte (+0x11) in the race UI state block for the current racer slot; the flag argument is unused. */ void setRacerFlag(int flag) {
    int racerIndex;
    unsigned char *raceMgr;
    char *uiStateBase;
    (void)flag;
    uiStateBase = (char *)sStatHandler;
    raceMgr = getCarRecord();
    if (*raceMgr != 0) {
        racerIndex = raceMgr[0xB4] & 3;
    } else {
        racerIndex = -1;
    }
    if (racerIndex >= 0) {
        *(signed char *)(uiStateBase + racerIndex + 0x11) = 1;
    }
}

/* Clears the award handler's flag for the player driving car playerIndex: the byte
 * the handler keeps per player slot, at StatHandler+0x11+slot, where the slot is
 * the low two bits of the car record's +0xB4.  Nothing happens for a car that is
 * not in play.  setRacerFlag is the matching set. */
/* Clear the racer flag (StatHandler+0x11+slot) for the car's player slot; no-op when the car record is not in play. Matching clear for setRacerFlag. */ void clearRacerFlag(int playerIndex) {
    int racerIndex;
    u8 *carRecord;
    StatHandler *handler;
    handler = (StatHandler *)sStatHandler;
    carRecord = ((u8 *(*)(int))getCarRecord)(playerIndex);
    if (carRecord[0] != 0) {
        racerIndex = carRecord[0xB4] & 3;
    } else {
        racerIndex = -1;
    }
    if (racerIndex >= 0) {
        handler->player[racerIndex] = 0;
    }
}

/* Sets the paused flag of the award stat handler in sStatHandler. */ void setStatHandlerPaused(void) {
    /* Set the paused flag of the award stat handler in sStatHandler. */
    ((StatHandler *)sStatHandler)->paused = 1;
}

/* Clears the paused flag of the award stat handler in sStatHandler. */ void clearStatHandlerPaused(void) {
    /* Clear the paused flag of the award stat handler in sStatHandler. */
    ((StatHandler *)sStatHandler)->paused = 0;
}

extern void finalizeStatEntry(void *);
extern int recordContestResult(s32, s32, void *, s32, s32, f32);
#pragma scheduling invalid_target
void finalizePendingAwards(void) {
    /* Finalizes the pending awards: finalizes every queued stat entry, then, when an
     * award is queued (newCount != 0), records the result in the contest ranking for
     * the car record whose playback type is 0x50 (award ceremony). */
    StatHandler *handler;
    void *entry;
    void *carRecord;
    s32 index;
    s32 byteOffset;

    handler = (StatHandler *)sStatHandler;
    if (handler->paused != 0)
        return;

    index = 0;
    byteOffset = 0;
    goto check_first;
first_loop:
    entry = *(void **)((char *)handler->entries + byteOffset);
    if (entry != 0)
        finalizeStatEntry(*(void **)entry);
    byteOffset += 4;
    index += 1;
check_first:
    if (index < handler->entryCount)
        goto first_loop;

    if (statManagerIsUnavailable() != 0)
        return;
    if (handler->newCount == 0)
        return;

    index = 0;
    goto check_second;
second_loop:
    carRecord = getCarRecord(index);
    if (*(s32 *)((u8 *)carRecord + 0x44) == 0x50) {
        ((int (*)(s32, s32, s32, void *, s32, s32, f32))recordContestResult)(
            getCurrentIdentSlot(), *(s32 *)((u8 *)handler + 0), *(s32 *)((u8 *)handler + 4), (u8 *)carRecord + 0x48,
            handler->newCount, handler->newEntry, handler->value);
        return;
    }
    index += 1;
check_second:
    if (index < getRealCarRecordCount())
        goto second_loop;
}
#pragma scheduling on
extern void releaseArtSet(void);
extern void deleteThreads__6SystemFv(void *);
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void destroyStatHandler(void) {
    /* Tear down the global award stat handler (sStatHandler): release the active
       ArtSet handle, destroy the owned sound object and every stat entry through
       their vtable destroy slot, delete the embedded thread groups at +0x40/+0x2A4,
       clear the entries list, free the handler and null the global. */
    struct SoundObject { virtual void destroy(int); };
    struct EntryBase { int pad; };
    struct StatEntry : EntryBase { virtual void destroy(int); };
    struct HandlerState {
        char pad0[8];
        void *soundObject;    /* +0x08: createSoundObject result from StatHandler::Create */
        int artSetHandle;     /* +0x0C: ArtSetGet handle, released here */
        char pad10[8];
        void **entries;       /* +0x18: entryCount stat entry pointers */
        int entryCount;       /* +0x1C */
        int field20;          /* +0x20: cleared with the entries list */
    };
    int i;
    int offset;
    int artSetHandle;
    StatEntry *entry;
    SoundObject *soundObject;
    HandlerState *handler;
    int *handlerWords;

    handler = (HandlerState *)sStatHandler;
    if (handler != 0) {
        artSetHandle = handler->artSetHandle;
        if (artSetHandle != 0) ((void (*)(int))releaseArtSet)(artSetHandle);
        handler->artSetHandle = 0;
        soundObject = (SoundObject *)handler->soundObject;
        if (soundObject != 0) {
            if (soundObject != 0) soundObject->destroy(1);
        }
        deleteThreads__6SystemFv((char *)handler + 0x40);
        deleteThreads__6SystemFv((char *)handler + 0x2A4);
        i = 0;
        offset = 0;
        while (i < handler->entryCount) {
            entry = (StatEntry *)((char *)handler->entries + offset);
            entry = *(StatEntry **)entry;
            if (entry != 0) entry->destroy(1);
            offset += 4;
            i++;
        }
        handler->entryCount = 0;
        handlerWords = (int *)handler;
        if (&handlerWords[6] != 0) {
            if (&handlerWords[6] != 0) {
                handler->entries = 0;
                handler->entryCount = 0;
                handler->field20 = 0;
            }
        }
        fn_80128668(handler);
    }
    sStatHandler = 0;
}
#pragma scheduling on
#pragma cplusplus reset
extern char lbl_80337CA0[];
extern f32 sThreeFloat;
extern f32 lbl_80562A0C;
#pragma push
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma cplusplus on
extern "C" void pushAwardsStatInt(int statType, int carIndex, int count) {
    /* Push an integer stat value of statType for a car into the award stat handler
     * (sStatHandler): after the unavailable/paused and car-status checks, scan the
     * stat array for a slot whose type is statType (panicking "Awards: can't find
     * stat info for type %d!" when none), set the value through that stat object's
     * virtual setter v1(int), and when it is accepted restart or allocate a
     * 3-second award display node from the node pool and flag the HUD object. */
    struct StatNode {
        u8 active;
        u8 fading;
        u8 pad2[2];
        f32 timer;
        void *stat;
        u32 padC;
        StatNode *next;
    };
    struct StatHandlerView {
        u32 unknown0[2];
        u8 *hudObj;
        u32 unknownC;
        u8 paused;
        u8 player[4];
        u8 pad15[3];
        void **entries;
        s32 entryCount;
        u8 pad20[0x24];
        StatNode nodes[30];
        StatNode *head;
        StatNode **tail;
    };

    if (statManagerIsUnavailable() != 0) {
        return;
    }
    register StatHandlerView *handler = (StatHandlerView *)sStatHandler;
    if (handler->paused != 0) {
        return;
    }
    u8 *carRecord = ((u8 *(*)(s32))getCarRecord)(carIndex);
    s32 playerSlot = (carRecord[0] != 0) ? (carRecord[0xB4] & 3) : -1;
    s32 playerStatus = (playerSlot >= 0) ? handler->player[playerSlot] : 1;
    if (playerStatus != 0) {
        return;
    }

    register s32 idx;
    register void *stat;
    s32 offset;
    idx = 0;
    offset = 0;
    while (idx < handler->entryCount) {
        switch (awardStatMatches(*(int **)((u8 *)handler->entries + offset), statType)) {
        case 0:
            offset += 4;
            idx++;
            break;
        default:
            goto found;
        }
    }
    idx = -1;
found:
    if (idx < 0) {
        ((void (*)(const char *, ...))Abend_Panic)(lbl_80337CA0, statType);
    }

    stat = handler->entries[idx];
    if (stat == 0) {
        return;
    }
    if (((Dummy_801CCDAC *)stat)->v1(count) == 0) {
        return;
    }

    register s32 i;
    register StatNode *foundNode;
    register StatNode *freeNode;
    u8 *basePtr;
    StatNode *nodePtr;
    basePtr = (u8 *)handler;
    nodePtr = handler->nodes;
    foundNode = 0;
    freeNode = 0;
    for (i = 0; i < 30; basePtr += 0x14, nodePtr++, i++) {
        if (basePtr[0x44] == 0) {
            freeNode = nodePtr;
        } else if (*(void **)(basePtr + 0x4C) == stat) {
            foundNode = &handler->nodes[i];
            break;
        }
    }

    if (foundNode != 0) {
        foundNode->timer = 3.0f;
        if (foundNode->fading != 0) {
            foundNode->timer = foundNode->timer - 0.25f;
        }
    } else {
        if (freeNode == 0) {
            StatNode *head = handler->head;
            freeNode = 0;
            if (head != 0) {
                StatNode *next = head->next;
                freeNode = head;
                handler->head = next;
                if (next == 0) {
                    handler->tail = &handler->head;
                }
                head->next = 0;
            }
        }
        freeNode->active = 1;
        freeNode->fading = 0;
        freeNode->timer = 3.0f;
        freeNode->stat = stat;
        u8 *hud = handler->hudObj;
        if (hud != 0) {
            hud[0x49] = 1;
            hud[0x4B] = 0;
            hud[0x4A] = 0;
        }
        *handler->tail = freeNode;
        handler->tail = &freeNode->next;
        freeNode->next = 0;
    }
}
#pragma cplusplus reset
#pragma pop
extern char sIntStatTypeRejectedMsg[];
#pragma push
#pragma scheduling invalid_target
/* Report a fatal panic ("StatHandler: data type \"int\" is not accepted here!") via Abend_Panic and return 0 (unreachable). */
/* Fatal guard for the int stat-handler overload: report 'StatHandler: data type "int" is not accepted here!' through Abend_Panic and never return. */ s32 panicIntStatTypeNotAccepted(void) {
    ((void (*)(const char*, ...))Abend_Panic)(sIntStatTypeRejectedMsg);
    return 0;
}

#pragma push
#pragma processor 750
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma paired_single off
#pragma cplusplus on
#pragma paired_single off
extern "C" void pushAwardsStatValue(int statType, int carIndex, f32 value) {
    /* Push a float stat value of statType for a car into the award stat handler
     * (sStatHandler): after the unavailable/paused and car-status checks, scan the
     * stat array for a slot whose type is statType (panicking "Awards: can't find
     * stat info for type %d!" when none), set the value through that stat object's
     * virtual setter v2(), and when it is accepted restart or allocate a 3-second
     * award display node from the node pool and flag the HUD object. */
    struct StatNode {
        u8 active;
        u8 fading;
        u8 pad2[2];
        f32 timer;
        void *stat;
        u32 padC;
        StatNode *next;
    };
    struct StatHandlerView {
        u32 unknown0[2];
        u8 *hudObj;
        u32 unknownC;
        u8 paused;
        u8 player[4];
        u8 pad15[3];
        void **entries;
        s32 entryCount;
        u8 pad20[0x24];
        StatNode nodes[30];
        StatNode *head;
        StatNode **tail;
    };

    if (statManagerIsUnavailable() != 0) {
        return;
    }
    register StatHandlerView *handler = (StatHandlerView *)sStatHandler;
    if (handler->paused != 0) {
        return;
    }
    u8 *carRecord = ((u8 *(*)(s32))getCarRecord)(carIndex);
    s32 playerSlot = (carRecord[0] != 0) ? (carRecord[0xB4] & 3) : -1;
    s32 playerStatus = (playerSlot >= 0) ? handler->player[playerSlot] : 1;
    if (playerStatus != 0) {
        return;
    }

    register s32 idx;
    register void *stat;
    s32 offset;
    idx = 0;
    offset = 0;
    while (idx < handler->entryCount) {
        switch (awardStatMatches(*(int **)((u8 *)handler->entries + offset), statType)) {
        case 0:
            offset += 4;
            idx++;
            break;
        default:
            goto found;
        }
    }
    idx = -1;
found:
    if (idx < 0) {
        ((void (*)(const char *, ...))Abend_Panic)(lbl_80337CA0, statType);
    }

    stat = handler->entries[idx];
    if (stat == 0) {
        return;
    }
    if (((Dummy_801CCDAC *)stat)->v2(value) == 0) {
        return;
    }

    register s32 i;
    register StatNode *foundNode;
    register StatNode *freeNode;
    u8 *basePtr;
    StatNode *nodePtr;
    basePtr = (u8 *)handler;
    nodePtr = handler->nodes;
    foundNode = 0;
    freeNode = 0;
    for (i = 0; i < 30; basePtr += 0x14, nodePtr++, i++) {
        if (basePtr[0x44] == 0) {
            freeNode = nodePtr;
        } else if (*(void **)(basePtr + 0x4C) == stat) {
            foundNode = &handler->nodes[i];
            break;
        }
    }

    if (foundNode != 0) {
        foundNode->timer = 3.0f;
        if (foundNode->fading != 0) {
            foundNode->timer = foundNode->timer - 0.25f;
        }
    } else {
        if (freeNode == 0) {
            StatNode *head = handler->head;
            freeNode = 0;
            if (head != 0) {
                StatNode *next = head->next;
                freeNode = head;
                handler->head = next;
                if (next == 0) {
                    handler->tail = &handler->head;
                }
                head->next = 0;
            }
        }
        freeNode->active = 1;
        freeNode->fading = 0;
        freeNode->timer = 3.0f;
        freeNode->stat = stat;
        u8 *hud = handler->hudObj;
        if (hud != 0) {
            hud[0x49] = 1;
            hud[0x4B] = 0;
            hud[0x4A] = 0;
        }
        *handler->tail = freeNode;
        handler->tail = &freeNode->next;
        freeNode->next = 0;
    }
}
#pragma paired_single reset
#pragma cplusplus reset
#pragma paired_single reset
#pragma pop

#pragma pop

extern char sRealStatTypeRejectedMsg[];
#pragma push
#pragma scheduling invalid_target
/* Fatal guard for the real (float) stat-handler overload: report 'StatHandler: data type "real" is not accepted here!' through Abend_Panic and never return. */
s32 panicRealStatTypeNotAccepted(void) {
    ((void (*)(const char *, ...))Abend_Panic)(sRealStatTypeRejectedMsg);
    return 0;
}

extern void addPendingCounterValue(int, int);
extern char lbl_80337D34[];
void queueAwardPlace(int playerIndex, int place) {
    StatHandler *awards;
    u8 *carRecord;
    s32 playerSlot;
    u8 playerStatus;

    /* Queue a player's award place: bail out when the stat manager is
       unavailable or paused or the player's slot is not free, else store the
       place in pendingPlace (panicking "Awards: place was pushed to me twice!"
       if one is already queued) and bank a "win" counter for 1st place. */
    if (statManagerIsUnavailable() != 0) return;
    awards = (StatHandler *)sStatHandler;
    if (awards->paused != 0) return;

    carRecord = ((u8 *(*)(s32))getCarRecord)(playerIndex);
    if (carRecord[0] != 0) {
        playerSlot = carRecord[0xB4] & 3;
    } else {
        playerSlot = -1;
    }

    if (playerSlot >= 0) {
        playerStatus = (u8)awards->player[playerSlot];
    } else {
        playerStatus = 1;
    }
    if (playerStatus != 0) return;

    carRecord = ((u8 *(*)(s32))getCarRecord)(playerIndex);
    if (carRecord[0] == 0) return;

    if (awards->pendingPlace == 0) {
        awards->pendingPlace = place;
        if (place == 1) addPendingCounterValue(1, 1); /* ACH_COUNTER_WIN */
    } else {
        ((void (*)(char *, ...))Abend_Panic)(lbl_80337D34);
    }
}

extern int lookupContestRankIndex(int, int, int, float);
extern void addPendingNamedValueThunk(int, void *, int);
extern char lbl_80337D5C[];
extern void addPendingNamedValueThunk();
/* Push an award/grade for an object: store newCount/newEntry, start playback if idle, then rank the contest score if the prior entry is stale. */ void pushAward(int playerIndex, int newCount, int newEntry) {
    unsigned char *awardsState;
    unsigned char *entry;
    int entrySlot;
    int entryStatus;
    void *statData;
    int currentSlot;

    if (statManagerIsUnavailable() != 0)
        return;
    awardsState = (unsigned char *)sStatHandler;
    if (awardsState[0x10] != 0)
        return;

    entry = ((unsigned char *(*)(int))getCarRecord)(playerIndex);
    if (entry[0] != 0)
        entrySlot = entry[0xB4] & 3;
    else
        entrySlot = -1;
    if (entrySlot >= 0)
        entryStatus = (awardsState + entrySlot)[0x11];
    else
        entryStatus = 1;
    if (entryStatus != 0)
        return;

    entry = ((unsigned char *(*)(int))getCarRecord)(playerIndex);
    if (entry[0] == 0)
        return;
    if (*(int *)(awardsState + 0x2AC) != 0)
        goto warning;

    *(int *)(awardsState + 0x2AC) = newCount;
    *(int *)(awardsState + 0x2B0) = newEntry;
    addPendingCounterValue(0, newCount);
    if (*(int *)(awardsState + 0x2B0) == 0)
        addPendingCounterValue(2, 1);

    entry = ((unsigned char *(*)(int))getCarRecord)(playerIndex);
    statData = entry + 0x88;
    ((void (*)(int, void *, int))addPendingNamedValueThunk)(0, statData, 1);
    if (newEntry == 0)
        ((void (*)(int, void *, int))addPendingNamedValueThunk)(1, statData, 1);

    if (*(int *)(awardsState + 0x2B4) < 0 && awardsState[0x2BC] != 0) {
        entrySlot = *(int *)(awardsState + 0x2AC);
        if (entrySlot >= 0) {
            currentSlot = getCurrentIdentSlot();
            *(int *)(awardsState + 0x2B4) =
                ((int (*)(int, int, int, int, float))lookupContestRankIndex)(
                    currentSlot, *(int *)awardsState, *((int *)awardsState + 1), entrySlot,
                    *(float *)(awardsState + 0x2B8));
        }
    }
    goto done;

warning:
    ((void (*)(char *, ...))Abend_Panic)(lbl_80337D5C);
done:
    return;
}

/* Outputs two cached state values from sStatHandler (+0x2AC, +0x2B0) into the
 * provided pointers, or 0/-1 when the current context is unavailable. */
/* Outputs the cached stat value (+0x2AC) and cached stat index (+0x2B0) into the given pointers, or 0/-1 when the stat manager is unavailable. */ void getCachedStatValues(s32 *outValue, s32 *outIndex) {
    if (statManagerIsUnavailable() != 0) {
        if (outValue != 0) *outValue = 0;
        if (outIndex != 0) *outIndex = -1;
    } else {
        if (outValue != 0) *outValue = *(s32 *)((u8 *)sStatHandler + 0x2AC);
        if (outIndex != 0) *outIndex = *(s32 *)((u8 *)sStatHandler + 0x2B0);
    }
}

extern char lbl_80337D90[];
extern f32 sStatZeroFloat;
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
#pragma cplusplus on
/* Awards: push a race time for a player into the stat handler. After the
 * context/per-player status checks, scan the stat array for the slot whose
 * type is 0x20507, forward the time through that stat object's virtual setter
 * v2() (lbl_80337CA0 warns if none is found), cache it at +0x2B8 and start
 * award playback. lbl_80337D90 warns when a time was already cached. */
extern "C" void pushAwardsRaceTime(int playerIndex, int pushEnabled, f32 raceTime) {
    #pragma opt_propagation off
    register StatHandler *awards;
    register s32 statTypeBase;
    register s32 statType;
    register s32 slotIndex;
    register s32 slotOffset;
    s32 playerSlot;
    u8 *carRecord;
    s32 playerStatus;
    s32 score;
    s32 current;

    /* Awards: push a player's race time into the stat handler's race-time stat
     * (type 0x20507), cache it and start award playback; warn if a time is cached
     * already or the stat slot cannot be found. */
    if (statManagerIsUnavailable() != 0)
        goto done;
    awards = (StatHandler *)sStatHandler;
    if (awards->paused != 0)
        goto done;
    carRecord = ((u8 *(*)(s32))getCarRecord)(playerIndex);
    if (carRecord[0] != 0)
        playerSlot = carRecord[0xB4] & 3;
    else
        playerSlot = -1;
    if (playerSlot >= 0)
        playerStatus = (u8)awards->player[playerSlot];
    else
        playerStatus = 1;
    if (playerStatus != 0)
        goto done;
    carRecord = ((u8 *(*)(s32))getCarRecord)(playerIndex);
    if (carRecord[0] == 0 || pushEnabled == 0)
        goto done;
    if (awards->value < sStatZeroFloat) {
        statTypeBase = 0x20000;
        statType = statTypeBase + 0x507;
        slotIndex = 0;
        slotOffset = 0;
        while (slotIndex < awards->entryCount) {
            switch (awardStatMatches(*(int **)((u8 *)awards->entries + slotOffset), statTypeBase + 0x507)) {
            case 0:
                slotOffset += 4;
                slotIndex++;
                break;
            default:
                goto found;
            }
        }
        slotIndex = -1;
found:
        if (slotIndex < 0)
            ((void (*)(const char *, ...))Abend_Panic)(lbl_80337CA0, statType);
        ((Dummy_801CCDAC *)*(void **)((u8 *)awards->entries + slotIndex * 4))->v2(raceTime);
        awards->value = raceTime;
        awards->hasValue = 1;
        if (awards->unknown2B4 < 0 && awards->hasValue != 0) {
            score = awards->newCount;
            if (score >= 0) {
                current = getCurrentIdentSlot();
                awards->unknown2B4 = ((s32 (*)(s32, s32, s32, s32, f32))lookupContestRankIndex)(
                    current, awards->unknown0[0], awards->unknown0[1], score, awards->value);
            }
        }
    } else {
        ((void (*)(const char *, f32, ...))Abend_Panic)(
            lbl_80337D90, awards->value, (double)raceTime);
    }
done:
    return;
}
#pragma cplusplus reset
#pragma pop

extern f32 sStatOneFloat, sThreeFloat, sStatZeroFloat, lbl_80562A10, lbl_80562A14, lbl_80562A18;
extern s32 lbl_802F9930[3];
__declspec(section ".sdata") extern char lbl_8055AB38[];
extern f32 readFrameTime(void);
extern s32 isArenaEventSlotInUse(s32);
extern s32 getDifficultySceneType(s32, s32, s32 *);
extern void drawUiFrameArtSet();
extern s32 getStatTypeName(void);
extern s32 boundedSprintf(char *, s32, const char *, ...);
extern void hudSetEntryText(void *, const char *, void *, ...);
extern void drawEntryText();
#pragma processor 750
#pragma use_lmw_stmw off
void fn_801CD970(int arg0) {
    void *__repair_head;
    s32 temp2;
#pragma opt_common_subs off
    typedef struct { s32 field0; f32 field4; s32 field8; s32 fieldC; f32 field10; f32 field14; s32 field18; } DataA;
    typedef struct { s32 field0; f32 field4; s32 field8; s32 fieldC; f32 field10; f32 field14; s32 field18; s32 field1C; } DataB;
    typedef struct { u8 field0; u8 active; u8 pad2[2]; f32 timer; void *data; u32 padC; void *next; } Item;
    typedef struct { s32 v[3]; } Choices;
    StatHandler *manager; Item *item;
    f32 threshold, delta, temp, ratio, value, blend, clamp;
    char *strings;
    DataA *record0; DataB *recordA, *recordB, *recordC;
    DataB local1; DataA local0;
    char out2[0x10]; s32 choices[3]; char out1[0x40]; char vec[0x14];
    s32 index, zero, active;
    strings = sStatHandlerStrings;
    if (statManagerIsUnavailable() != 0) return;
    manager = (StatHandler *)sStatHandler;
    temp2 = *(s32 *)((char *)manager + 0x40);
    if (temp2 == 0) return;
    if (manager->freeList == 0) return;
    delta = readFrameTime();
    while ((item = (Item *)manager->freeList) != 0) {
        if (isArenaEventSlotInUse(arg0) != 0) {
            if (*(u8 *)((char *)item + 1) != 0) {
                if (*(f32 *)((char *)item + 4) < lbl_80562A0C) {
                    Item *head = (Item *)manager->freeList;
                    if (head != 0) {
                        Item *next = *(Item **)((char *)head + 0x10);
                        manager->freeList = next;
                        if (next == 0) manager->freeListTail = &manager->freeList;
                        *(void **)((char *)head + 0x10) = (void *)0;
                    }
                    *(f32 *)((char *)item + 4) = lbl_80562A10;
                    *(u8 *)item = (u8)0;
                } else {
                    *(f32 *)((char *)item + 4) = lbl_80562A14;
                }
            }
            item = 0;
            goto render_item;
        }
        *(u8 *)((char *)item + 1) = 1;
        temp = *(f32 *)((char *)item + 4) - delta;
        *(f32 *)((char *)item + 4) = temp;
        if (temp < 0.0f) {
            Item *head = (Item *)manager->freeList;
            if (head != 0) {
                Item *next = *(Item **)((char *)head + 0x10);
                manager->freeList = next;
                if (next == 0) manager->freeListTail = &manager->freeList;
                *(void **)((char *)head + 0x10) = (void *)0;
            }
            *(u8 *)item = 0;
            continue;
        }
        goto render_item;
    }
    item = 0;
render_item:
    if (item != 0) {
        record0 = (DataA *)fn_801CD970_v3(*(void **)((char *)manager + 0x40), strings + 0x310);
        if (record0 != 0) {
            value = *(f32 *)((char *)item + 4);
            value = (value < lbl_80562A0C) ? value : (sThreeFloat - value);
            blend = record0->field10 + (lbl_80562A18 - (record0->field4 + record0->field10));
            
            clamp = sStatOneFloat;
            clamp = (clamp < ((value - sStatZeroFloat) / lbl_80562A0C)) ? clamp : ((value - sStatZeroFloat) / lbl_80562A0C);
            clamp = (clamp > sStatZeroFloat) ? clamp : sStatZeroFloat;
            blend = blend + (clamp * (sStatZeroFloat - blend));
            if (record0 != 0) {
                typedef struct { s32 a; s32 b; } Pair8;
                local0.field0 = record0->field0;
                *(Pair8 *)((char *)&local0 + 4) = *(Pair8 *)((char *)record0 + 4);
                local0.fieldC = record0->fieldC;
                local0.field10 = record0->field10;
                local0.field14 = record0->field14;
                local0.field18 = record0->field18;
                local0.field4 += blend;
                drawUiFrameArtSet(&local0, -1, *(s32 *)((char *)manager + 0xC));
            }
            recordA = ((DataB *(*)(void *, char *))(*(void ***)*(void ****)((char *)manager + 0x40))[3])(*(void **)((char *)manager + 0x40), strings + 0x320);
            *(Choices *)choices = *(Choices *)lbl_802F9930;
            index = getDifficultySceneType(choices[1], choices[0], lbl_802F9930);
            recordB = ((DataB *(*)(void *, s32))(*(void ***)*(void ****)((char *)manager + 0x40))[3])(*(void **)((char *)manager + 0x40), choices[index]);
            recordC = ((DataB *(*)(void *, char *))(*(void ***)*(void ****)((char *)manager + 0x40))[3])(*(void **)((char *)manager + 0x40), strings + 0x334);
            if (recordA != 0 && recordB != 0 && recordC != 0) {
                typedef struct { s32 a; s32 b; } Pair8;
                s32 *data;
                local1.field0 = recordA->field0; *(Pair8 *)((char *)&local1 + 4) = *(Pair8 *)((char *)recordA + 4); local1.fieldC = recordA->fieldC;
                local1.field10 = recordA->field10; *(s32 *)((char *)&local1 + 0x14) = *(s32 *)((char *)recordA + 0x14); local1.field18 = recordA->field18; local1.field1C = recordA->field1C;
                local1.field4 += blend;
                data = (s32 *)item->data;
                formatRecordEntry(*data, vec, 0x14);
                getStatTypeWord(*data);
                boundedSprintf(out1, 0x40, lbl_8055AB38, getStatTypeName());
                boundedSprintf(out2, 0x10, lbl_8055AB38, vec);
                hudSetEntryText(&local1, lbl_8055AB38, out1);
                local1.field0 = recordB->field0; *(Pair8 *)((char *)&local1 + 4) = *(Pair8 *)((char *)recordB + 4); local1.fieldC = recordB->fieldC;
                local1.field10 = recordB->field10; *(s32 *)((char *)&local1 + 0x14) = *(s32 *)((char *)recordB + 0x14); local1.field18 = recordB->field18; local1.field1C = recordB->field1C;
                local1.field4 += blend;
                hudSetEntryText(&local1, lbl_8055AB38, out2);
                local1.field0 = recordC->field0; *(Pair8 *)((char *)&local1 + 4) = *(Pair8 *)((char *)recordC + 4); local1.fieldC = recordC->fieldC;
                local1.field10 = recordC->field10; *(s32 *)((char *)&local1 + 0x14) = *(s32 *)((char *)recordC + 0x14); local1.field18 = recordC->field18; local1.field1C = recordC->field1C;
                local1.field4 += blend;
                drawEntryText(&local1);
            }
        }
    }
}
/* Build the stats/awards manager's stat block at sStatHandler+0x2C0 via
 * initStatBlockFields, but only once the manager is available (tables loaded). */
void initStatManagerBlock(void) {
    if (statManagerIsUnavailable() == 0) {
        initStatBlockFields((s32)sStatHandler + 0x2C0);
    }
}

#pragma dont_inline on
void initStatBlockFields(s32 arg0) {
    extern char sStatHandlerStrings[];
    extern char sBlankString[4];
    extern char lbl_8055AB3C[4];
    extern char lbl_8055AB40[4];
    extern char lbl_8055AB44[4];
    extern char lbl_8055AB48[4];
    extern char lbl_8055AB4C[4];
    extern s32 lbl_802FAA40[];
    extern void *createAnimList(void *, s32);
    extern s32 addAnimByName(void *, char *, s32 *);
    void *tmp;
    s32 s31;
    char *base;
    char *obj;
    Struct_801CE670 t5, t4, t3, t2, t1, s30, s29, s28, s27, s26, s25, s24, s23, s22, s21, s20, s19, s18, s17, s16, s15, s14, s13, s12, s11, s10, s9, s8, s7, s6, s5, s4, s3, s2, s1;
    s32 dest[108];
    register s32 i;
    f32 *p;
    f32 one;
    f32 zero;
    base = sStatHandlerStrings;
    tmp = operatorNew(8, (void *)(base + 0x348));
    if (tmp != 0) tmp = (void *)((void *(*)(void *, s32))createAnimList)(tmp, 0x10);
    *(void **)((char *)arg0 + 8) = tmp;
    s31 = ((s32 (*)())getDifficultySceneType)();
    memset(dest, 0, sizeof(dest));
    makeDescriptorKind3(&s1, (s32)(base + 0x358), (s32)((char *)arg0 + 0x18));
    dest[0] = s1.field0; dest[1] = s1.field4; dest[2] = s1.field8;
    makeDescriptorKind1(&s2, (s32)(base + 0x368), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x20, s1.field4, s1.field0));
    dest[3] = s2.field0; dest[4] = s2.field4; dest[5] = s2.field8;
    makeDescriptorKind1(&s3, (s32)(base + 0x378), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x34, s2.field4, s2.field0));
    dest[6] = s3.field0; dest[7] = s3.field4; dest[8] = s3.field8;
    makeDescriptorKind1(&s4, (s32)(base + 0x388), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x48, s3.field4, s3.field0));
    dest[9] = s4.field0; dest[10] = s4.field4; dest[11] = s4.field8;
    makeDescriptorKind1(&s5, (s32)(base + 0x398), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x5c, s4.field4, s4.field0));
    dest[12] = s5.field0; dest[13] = s5.field4; dest[14] = s5.field8;
    makeDescriptorKind1(&s6, (s32)(base + 0x3a8), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x70, s5.field4, s5.field0));
    dest[15] = s6.field0; dest[16] = s6.field4; dest[17] = s6.field8;
    makeDescriptorKind1(&s7, (s32)(base + 0x3b8), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x84, s6.field4, s6.field0));
    dest[18] = s7.field0; dest[19] = s7.field4; dest[20] = s7.field8;
    makeDescriptorKind1(&s8, (s32)(base + 0x3c8), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x98, s7.field4, s7.field0));
    dest[21] = s8.field0; dest[22] = s8.field4; dest[23] = s8.field8;
    makeDescriptorKind1(&s9, (s32)(base + 0x3d8), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0xac, s8.field4, s8.field0));
    dest[24] = s9.field0; dest[25] = s9.field4; dest[26] = s9.field8;
    makeDescriptorKind1(&s10, (s32)(base + 0x3e8), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0xc0, s9.field4, s9.field0));
    dest[27] = s10.field0; dest[28] = s10.field4; dest[29] = s10.field8;
    makeDescriptorKind1(&s11, (s32)(base + 0x3f8), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0xd4, s10.field4, s10.field0));
    dest[30] = s11.field0; dest[31] = s11.field4; dest[32] = s11.field8;
    makeDescriptorKind1(&s12, (s32)(base + 0x408), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0xe8, s11.field4, s11.field0));
    dest[33] = s12.field0; dest[34] = s12.field4; dest[35] = s12.field8;
    makeDescriptorKind1(&s13, (s32)(base + 0x418), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0xfc, s12.field4, s12.field0));
    dest[36] = s13.field0; dest[37] = s13.field4; dest[38] = s13.field8;
    makeDescriptorKind1(&s14, (s32)(base + 0x428), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x110, s13.field4, s13.field0));
    dest[39] = s14.field0; dest[40] = s14.field4; dest[41] = s14.field8;
    makeDescriptorKind1(&s15, (s32)(base + 0x438), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x124, s14.field4, s14.field0));
    dest[42] = s15.field0; dest[43] = s15.field4; dest[44] = s15.field8;
    makeDescriptorKind1(&s16, (s32)(base + 0x448), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x138, s15.field4, s15.field0));
    dest[45] = s16.field0; dest[46] = s16.field4; dest[47] = s16.field8;
    makeDescriptorKind1(&s17, (s32)(base + 0x358), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x14c, s16.field4, s16.field0));
    dest[48] = s17.field0; dest[49] = s17.field4; dest[50] = s17.field8;
    makeDescriptorKind1(&s18, (s32)(base + 0x458), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x160, s17.field4, s17.field0));
    dest[51] = s18.field0; dest[52] = s18.field4; dest[53] = s18.field8;
    makeDescriptorKind1(&s19, (s32)(base + 0x468), (s32)((void *(*)(void*,s32,s32))noopStatValueCallback)((char *)arg0 + 0x174, s18.field4, s18.field0));
    dest[54] = s19.field0; dest[55] = s19.field4; dest[56] = s19.field8;
    makeDescriptorKind1(&s20, (s32)(base + 0x474), s31 == 0 ? (s32)((void *(*)(void*))noopStatValueCallback)((char *)arg0 + 0x188) : (s32)sBlankString);
    dest[57] = s20.field0; dest[58] = s20.field4; dest[59] = s20.field8;
    makeDescriptorKind1(&s21, (s32)(base + 0x488), s31 == 1 ? (s32)((void *(*)(void*))noopStatValueCallback)((char *)arg0 + 0x188) : (s32)sBlankString);
    dest[60] = s21.field0; dest[61] = s21.field4; dest[62] = s21.field8;
    makeDescriptorKind1(&s22, (s32)(base + 0x49c), s31 == 2 ? (s32)((void *(*)(void*))noopStatValueCallback)((char *)arg0 + 0x188) : (s32)sBlankString);
    dest[63] = s22.field0; dest[64] = s22.field4; dest[65] = s22.field8;
    makeDescriptorKind1(&s23, (s32)(base + 0x4b0), (s32)((void *(*)(void*,s32,s32))noopStub801CE6A0)((char *)arg0 + 0x19c, s22.field4, s22.field0));
    dest[66] = s23.field0; dest[67] = s23.field4; dest[68] = s23.field8;
    makeDescriptorKind1(&s24, (s32)(base + 0x4c4), (s32)((void *(*)(void*,s32,s32))noopStub801CE6A0)((char *)arg0 + 0x200, s23.field4, s23.field0));
    dest[69] = s24.field0; dest[70] = s24.field4; dest[71] = s24.field8;
    makeDescriptorKind1(&s25, (s32)(base + 0x4dc), (s32)((void *(*)(void*,s32,s32))noopStatManagerStub2)((char *)arg0 + 0x276, s24.field4, s24.field0));
    dest[72] = s25.field0; dest[73] = s25.field4; dest[74] = s25.field8;
    makeDescriptorKind1(&s26, (s32)(base + 0x4ec), (s32)((void *(*)(void*,s32,s32))noopStatManagerStub)((char *)arg0 + 0x264, s25.field4, s25.field0));
    dest[75] = s26.field0; dest[76] = s26.field4; dest[77] = s26.field8;
    ((void (*)(Struct_801CE670*,s32,s32,s32))makeDescriptorKind5)(&s27, (s32)(base + 0x4f8), (s32)((char *)arg0 + 0x2b8), s26.field4);
    dest[78] = s27.field0; dest[79] = s27.field4; dest[80] = s27.field8;
    ((void (*)(Struct_801CE670*,s32,s32,s32))makeDescriptorKind5)(&s28, (s32)(base + 0x358), (s32)((char *)arg0 + 0x2c8), s27.field4);
    dest[81] = s28.field0; dest[82] = s28.field4; dest[83] = s28.field8;
    ((void (*)(Struct_801CE670*,s32,s32,s32))makeDescriptorKind5)(&s29, (s32)(base + 0x458), (s32)((char *)arg0 + 0x2d8), s28.field4);
    dest[84] = s29.field0; dest[85] = s29.field4; dest[86] = s29.field8;
    ((void (*)(Struct_801CE670*,s32,s32,s32))makeDescriptorKind5)(&s30, (s32)(base + 0x468), (s32)((char *)arg0 + 0x2e8), s29.field4);
    dest[87] = s30.field0; dest[88] = s30.field4; dest[89] = s30.field8;
    ((void (*)(Struct_801CE670*,s32,s32,s32))makeDescriptorKind5)(&t1, (s32)lbl_8055AB3C, (s32)((char *)arg0 + 0x2f8), s30.field4);
    dest[90] = t1.field0; dest[91] = t1.field4; dest[92] = t1.field8;
    ((void (*)(Struct_801CE670*,s32,s32,s32))makeDescriptorKind5)(&t2, (s32)lbl_8055AB40, (s32)((char *)arg0 + 0x308), t1.field4);
    dest[93] = t2.field0; dest[94] = t2.field4; dest[95] = t2.field8;
    ((void (*)(Struct_801CE670*,s32,s32,s32))makeDescriptorKind5)(&t3, (s32)lbl_8055AB44, (s32)((char *)arg0 + 0x318), t2.field4);
    dest[96] = t3.field0; dest[97] = t3.field4; dest[98] = t3.field8;
    ((void (*)(Struct_801CE670*,s32,s32,s32))makeDescriptorKind5)(&t4, (s32)lbl_8055AB48, (s32)((char *)arg0 + 0x328), t3.field4);
    dest[99] = t4.field0; dest[100] = t4.field4; dest[101] = t4.field8;
    ((void (*)(Struct_801CE670*,s32,s32,s32))makeDescriptorKind5)(&t5, (s32)lbl_8055AB4C, (s32)((char *)arg0 + 0x338), t4.field4);
    dest[102] = t5.field0; dest[103] = t5.field4; dest[104] = t5.field8;
    dest[107] = lbl_802FAA40[2]; dest[106] = lbl_802FAA40[1]; dest[105] = lbl_802FAA40[0];
    *(s32 *)((char *)arg0 + 0x1c) = addAnimByName(*(void **)((char *)arg0 + 8), base + 0x504, dest);
    *(void **)((char *)arg0 + 0xc) = createSoundObject((void *)(base + 0x514), 1);
    *(void **)((char *)arg0 + 0x10) = createSoundObject((void *)(base + 0x528), 1);
    *(void **)((char *)arg0 + 0x14) = createSoundObject((void *)(base + 0x53c), 1);
    one = sStatOneFloat;
    zero = sStatZeroFloat;
    *(s32 *)arg0 = 0;
    *(f32 *)((char *)arg0 + 4) = zero;
    *(s32 *)((char *)arg0 + 0x18) = 0;
    p = (f32 *)((char *)arg0 + 0x2b8);
    p[0] = one; p[1] = zero; p[2] = zero; p[3] = zero;
    p[4] = one; p[5] = zero; p[6] = zero; p[7] = zero;
    p[8] = one; p[9] = zero; p[10] = zero; p[11] = zero;
    p[12] = one; p[13] = zero; p[14] = zero; p[15] = zero;
    p[16] = one; p[17] = zero; p[18] = zero; p[19] = zero;
    p[20] = one; p[21] = zero; p[22] = zero; p[23] = zero;
    p[24] = one; p[25] = zero; p[26] = zero; p[27] = zero;
    p[28] = one; p[29] = zero; p[30] = zero; p[31] = zero;
    p[32] = one; p[33] = zero; p[34] = zero; p[35] = zero;
    p[36] = one; p[37] = zero; p[38] = zero; p[39] = zero;
    if (*(void **)((char *)arg0 + 8) != 0) resetAnimPlayer();
    obj = *(char **)((char *)arg0 + 0xc);
    if (obj != 0) {
        *(u8 *)(obj + 0x4a) = 1;
        *(u8 *)(obj + 0x4c) = 0;
    }
    obj = *(char **)((char *)arg0 + 0x10);
    if (obj != 0) {
        *(u8 *)(obj + 0x4a) = 1;
        *(u8 *)(obj + 0x4c) = 0;
    }
    obj = *(char **)((char *)arg0 + 0x14);
    if (obj != 0) {
        *(u8 *)(obj + 0x4a) = 1;
        *(u8 *)(obj + 0x4c) = 0;
    }
}
#pragma dont_inline off

#pragma pop
#pragma paired_single off
#pragma scheduling invalid_target
/* Build a 3-word descriptor with fixed kind tag 5 and the two caller values, for the stat manager's descriptor tables. */ void makeDescriptorKind5(Struct_801CE670 *out, s32 value1, s32 value2) {
    /* Initialize a 3-word descriptor with a fixed kind tag (5) and two caller values. */
    Struct_801CE670 desc;
    desc.field4 = value1;
    desc.field0 = 5;
    desc.field8 = value2;
    *out = desc;
}

/* No-op stub. */
/* Empty placeholder in the stat-manager/awards module; no callers found. */ void noopStatManagerStub(void) {

}

/* No-op stub. */
/* Empty placeholder in the stat-manager/awards module; no callers found. */ void noopStatManagerStub2(void) {

}

/* No-op stub. */
/* Unreferenced no-op stub in the stat-manager unit. */ void noopStub801CE6A0(void) {

}

/* Initialize a 3-word descriptor with a fixed kind tag (1) and two caller values. */
/* Build a 3-word descriptor with fixed kind tag 1 and the two caller values, for the stat manager's descriptor tables. */ void makeDescriptorKind1(Struct_801CE670 *out, s32 firstValue, s32 secondValue) {
    Struct_801CE670 desc;
    desc.field4 = firstValue;
    desc.field0 = 1;
    desc.field8 = secondValue;
    *out = desc;
}

/* No-op stub. */
/* No-op stat value callback invoked through a function pointer in initStatBlockFields' descriptor tables; this build returns nothing. */ void noopStatValueCallback(void) {

}

extern unsigned char *getCarRecord();
extern s32 *sStatHandler;
extern void fillResultPanelText(void *, void *);
extern void applyEffectTimeline(void *);
extern void showContinueMenu(void);
// Initializes a 3-word descriptor with a fixed kind tag (3) and two caller values.
/* Build a 3-word descriptor with fixed kind tag 3 and the two caller values, for the stat manager's descriptor tables. */ void makeDescriptorKind3(Struct_801CE670 *out, s32 value1, s32 value2) {
    Struct_801CE670 desc;
    desc.field4 = value1;
    desc.field0 = 3;
    desc.field8 = value2;
    *out = desc;
}

/* Per-frame refresh of the awards stat manager: refill the results panel text, fire its finish timeline, and show the continue menu once the panel reaches state 3. */ void updateAwardsResultPanel(void) {
    /* Update the active race/menu state each frame, skipping when unavailable. */
    s32 *state;
    if (statManagerIsUnavailable() != 0) return;
    state = sStatHandler;
    fillResultPanelText((void *)(state + 0x2C0 / 4), (void *)state);
    if (state[0x2C8 / 4] != 0)
        ((void (*)(void *, void *))applyEffectTimeline)((void *)state[0x2C8 / 4], (void *)(state + 0x608 / 4));
    if (state[0x2C0 / 4] == 3)
        showContinueMenu();
}

/* RealName: StatManager_IsComplete (stat manager unavailable, or its block state has reached 3). */
/* Stat manager unavailable, or its block state (0x2C0) has reached 3 (done). */ int statManagerIsComplete(void) {
#define StatManager_IsUnavailable statManagerIsUnavailable
#define sStatManager sStatHandler
    if (StatManager_IsUnavailable() != 0) {
        return 1;
    }
    return sStatManager[0x2C0 / 4] == 3;
#undef StatManager_IsUnavailable
#undef sStatManager
}

extern unsigned int statManagerIsUnavailable(void);
extern void destroyEntrySetHolder(void *, int);
/* The one stat/awards manager (0x618 bytes): made by createStatHandler, reset by
   resetStatHandler / resetAwardHandler and freed by destroyStatHandler.  Its stat block starts at
   +0x2C0; the four pointers below the block's state word are the stat objects
   the manager owns. */
#define sStatManager sStatHandler
struct StatBlock {
    char pad0[0x2C0];
    s32 state;            /* 0x2C0: block state, 3 once it is done (statManagerIsComplete) */
    f32 field2C4;         /* 0x2C4 */
    void *entrySet;       /* 0x2C8: set of 0x74-byte stat entries, freed by destroyEntrySetHolder */
    void *statObjects[3]; /* 0x2CC, 0x2D0, 0x2D4: stat objects with a virtual destroy */
};
#pragma cplusplus on
extern "C" void releaseStatManagerStats(void) {
    /* Give back the four stat objects the manager owns and clear their slots:
       the entry set at +0x2C8 is freed by destroyEntrySetHolder(obj, 1), the three stat
       objects after it through their virtual destroy(1).  Nothing to do while
       the stat info tables are not loaded (statManagerIsUnavailable). */
    class StatObject {
    public:
        virtual void destroy(s32);
    };
    StatBlock *statBlock;
    StatObject *ownedStat;

    if (statManagerIsUnavailable() != 0) return;
    statBlock = (StatBlock *)sStatManager;
    ownedStat = (StatObject *)statBlock->entrySet;
    if (ownedStat != 0) { destroyEntrySetHolder(ownedStat, 1); statBlock->entrySet = 0; }
    ownedStat = (StatObject *)statBlock->statObjects[0];
    if (ownedStat != 0) { if (ownedStat != 0) ownedStat->destroy(1); statBlock->statObjects[0] = 0; }
    ownedStat = (StatObject *)statBlock->statObjects[1];
    if (ownedStat != 0) { if (ownedStat != 0) ownedStat->destroy(1); statBlock->statObjects[1] = 0; }
    ownedStat = (StatObject *)statBlock->statObjects[2];
    if (ownedStat != 0) { if (ownedStat != 0) ownedStat->destroy(1); statBlock->statObjects[2] = 0; }
}
#pragma cplusplus reset
/* Read a byte from the current entry; index is forwarded to the entry accessor as its argument. */
/* Return the in-use flag (byte at +0) of the CarMgrEntry for car index; callers gate awards/results on it. */ int isCarSlotInUse(int index) {
    return *getCarRecord();
}

/* Return 1 when the stats record count is at least 2, else 0, as a branchless compare. */ unsigned int statManagerIsUnavailable(void) {
    /* Stat-manager flag (StatManager_IsUnavailable): 1 when the record count from getRecordEntryCount is >= 2, else 0. */
    int recordCount = getRecordEntryCount();
    int flipped = recordCount ^ 1;
    int half = flipped >> 1;
    flipped &= recordCount;
    return (unsigned int)(half - flipped) >> 31;
}

extern s32 *getRaceStateBlock(void);
extern int getCurrentIdentSlot(void);
extern void *getContestRecordEntry(s32, s32, s32);
extern int getActiveRank(void);
extern void getCachedStatValues(s32 *, s32 *);
#pragma dont_inline on
int canAccessStats(void) {
    /* Stat-access check: 1 when stats may be touched, 0 only when neither the
     * ident-slot record nor the cached stat state holds a usable index.
     * The manager-unavailable case also answers 1. The limit is the rank bound
     * from getActiveRank; a record's index is the word at +0x8, the cached one is
     * the value at sStatHandler+0x2B0 (getCachedStatValues). */
    s32 cachedIndex;
    s32 cachedValue;
    s32 *lfoTable2;
    s32 *lfoTable1;
    s32 recordValue;
    s32 limit;
    void *record;

    if (statManagerIsUnavailable() != 0) return 1;

    limit = getActiveRank();
    lfoTable2 = getRaceStateBlock();
    lfoTable1 = getRaceStateBlock();
    record = (void *)getCurrentIdentSlot();
    record = ((void *(*)(int, s32, s32, s32))getContestRecordEntry)((int)record, *lfoTable1, lfoTable2[2], 0);
    if (record != NULL) {
        recordValue = ((s32 *)record)[2];
        if ((recordValue >= 0) && (recordValue <= limit)) return 1;
    }

    cachedIndex = -1;
    cachedValue = 0;
    getCachedStatValues(&cachedValue, &cachedIndex);
    if ((cachedIndex >= 0) && (cachedIndex <= limit)) return 1;
    return 0;
}
#pragma dont_inline reset
/* Deleting destructor for an effect object: releases subobjects, runs base cleanup, and optionally frees storage. */
/* Deleting destructor for the int stat-record object (vtable lbl_80338024): release its two record items at +8/+0xC, switch to the base vtable, run the base cleanup (frees the owned buffer at +0), and free the object when shouldDelete. */ void *destroyIntStatRecord(void *self, s32 shouldDelete) {
    if (self != 0) {
        *(void **)((char *)self + 4) = &lbl_80338024[0];
        releaseStatRecordBuffer((char *)self + 8);
        releaseStatRecordBuffer((char *)self + 0xC);
        if (self != 0) {
            void (*cleanup)(void *);
            cleanup = releaseEffectOwnedBuffer;
            *(void **)((char *)self + 4) = &lbl_80338038[0];
            cleanup(self);
        }
        if (shouldDelete > 0)
            fn_80128668(self);
    }
    return self;
}
/* Free the buffer stored at the given slot and clear the slot. */
/* Free the buffer stored in the given record slot, if any, and clear the slot pointer. */ void releaseStatRecordBuffer(void *recordSlot) {
    void *ownedBuffer = *(void **)recordSlot;
    if (ownedBuffer != NULL) {
        fn_80128668(ownedBuffer);
        *(void **)recordSlot = NULL;
    }
}

extern int fn_80128668(void *);
extern void releaseEffectOwnedBuffer(void *);
extern int evaluateIntStat(int);
extern int setResourceOverrideFieldTrampoline(int, int);
#pragma scheduling on
/* Integer twin of trySetFloatStatOverride: value must beat the primary stat record (+0x0) and every set optional record (+0x8/+0xC); the primary record then stores value as its override. Returns 0 on first refusal, 1 when all accept. */
int trySetIntStatOverride(void *records, int value) {
#define BeatsRecord evaluateIntStat /* (record, value): does value beat the record? */
#define SetOverride setResourceOverrideFieldTrampoline /* (record, value): store value in the record */
    int record;
    record = *(int *)records;
    if (BeatsRecord(record) == 0) goto fail; /* r4 still carries `value` here */
    SetOverride(record, value);
    record = *(int *)((char *)records + 8);
    if (record != 0) {
        if (((int (*)(int, int))BeatsRecord)(record, value) == 0) goto fail;
    }
    record = *(int *)((char *)records + 0xC);
    if (record != 0) {
        if (((int (*)(int, int))BeatsRecord)(record, value) == 0) goto fail;
    }
    return 1;
fail:
    return 0;
#undef BeatsRecord
#undef SetOverride
}

#pragma scheduling on
/* Destroys an object: resets its vtable/owned fields and optionally frees it. */
/* Deleting destructor of the float stat-record object: releases the record slots at +8/+0xC, switches to the base vtable, runs the base cleanup, then frees the object when deleteFlag is set. */ void *destroyFloatStatRecord(void *record, s32 deleteFlag) {
    if (record != 0) {
        *(void **)((char *)record + 4) = &lbl_80338010[0];
        releaseOwnedBufferSlot((char *)record + 8);
        releaseOwnedBufferSlot((char *)record + 0xC);
        if (record != 0) {
            void (*cleanup)(void *);
            cleanup = releaseEffectOwnedBuffer;
            *(void **)((char *)record + 4) = &lbl_80338038[0];
            cleanup(record);
        }
        if (deleteFlag > 0)
            fn_80128668(record);
    }
    return record;
}
/* Free the owned buffer pointer stored at the slot (if non-NULL) and clear the slot. */ void releaseOwnedBufferSlot(void *slot) {
#define FreeOwnedBuffer fn_80128668
    void *buf = *(void **)slot;
    if (buf != NULL) {
        FreeOwnedBuffer(buf);
        *(void **)slot = NULL;
    }
#undef FreeOwnedBuffer
}

/* Check/apply a float value against up to three handles stored at +0x0, +0x8, +0xC: requires +0x0 to pass evaluateFloatStat, applies setResourceFloatOverride to it, and optional handles at +0x8/+0xC must also pass evaluateFloatStat when non-null. */
/* Float twin (paired with the integer variant above): value must pass the primary record's evaluateFloatStat, then becomes its override via setResourceFloatOverride; optional records at +0x8/+0xC must also accept value. Returns 0 on first refusal, 1 when all accept. */ s32 trySetFloatStatOverride(void *records, f32 value) {
    s32 primaryRecord = *(s32 *)records;
    if (((s32 (*)(s32, f32))evaluateFloatStat)(primaryRecord, value) == 0) goto fail;
    setResourceFloatOverride(primaryRecord, value);
    if (*(s32 *)((char *)records + 8) != 0 &&
        ((s32 (*)(s32, f32))evaluateFloatStat)(*(s32 *)((char *)records + 8), value) == 0) goto fail;
    if (*(s32 *)((char *)records + 0xC) != 0 &&
        ((s32 (*)(s32, f32))evaluateFloatStat)(*(s32 *)((char *)records + 0xC), value) == 0) goto fail;
    return 1;
fail:
    return 0;
}

