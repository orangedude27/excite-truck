#include "decomp.h"
// OPEN ITEM (readable flag never recorded): fillEveRecord at 0x80012B50 is already
// fully readable C (block comment, named params/locals/globals, EveVT struct with
// vslot meanings) and matches byte-for-byte, but make_readable/polish_function are
// broken (drop target_function), so the flag was never set and claim_readable keeps
// returning it. Its claim expired on its own; once the tool layer is fixed, only the
// readable flag is needed - no source change.
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
/* Global table of registered resource handles: up to 32 handles followed by the count. */
typedef struct HandleTable { void *handles[32]; int count; } HandleTable;

extern void Abend_Panic(void *, ...);
extern char modeInfoTable[];
extern char modeNotFoundMsg[];
extern char contestEntryTable[];
extern char evesValStrings[];
extern char sEveFieldAbsentPanicMsg[];
extern int lbl_8055D51C;
extern int savedEveCount;
extern int savedContestCount;
extern int selectedObject;
extern int currentGameMode;
extern int contestEntryCount;
extern void *eveCount;
extern char lbl_80351828[];
extern void qsort(void *, int, int, void *);
extern int myoEveCount;
extern char resourcesReady;
extern char eveRecordTable[];
extern void applyMyoEventCounts(void);
extern void registerResourceObject(int);
extern void loadCarClassObjects(void);
extern void freeCarClassObjects(void);
extern int fn_8019B3C(void);
extern int fn_8019B54(void);
extern void sortEveTables(void);
extern int getEventNameById(int);
extern int boundedSprintf(void *, int, const char *, ...);
void loadModeResources();
typedef void *(*Vfn_8001335C)();
struct Obj_8001335C;
typedef struct VT_8001335C {
    void *pad0, *pad1;
    char *(*name)(struct Obj_8001335C *);
    struct Obj_8001335C *(*child)(struct Obj_8001335C *, int);
    void *pad4;
    char *(*get)(struct Obj_8001335C *, char *);
    void (*set)(struct Obj_8001335C *, char *, int);
} VT_8001335C;
typedef struct Obj_8001335C { VT_8001335C *vt; } Obj_8001335C;
#define VCALL_8001335C(o, slot) ((Vfn_8001335C)((*(void ***)(o))[slot]))
#pragma scheduling invalid_target
/* Look up the mode-info entry for a mode id in modeInfoTable (5 entries of 0x14
 * bytes); panic if the id is not found. */
void *lookupModeInfoEntry(int modeId) DECOMP_DONT_INLINE {
    volatile int *table = (volatile int *)modeInfoTable;
    int index = 0;
    if (modeId != table[0]) {
        index = 1;
        if (modeId != table[5]) {
            index = 2;
            if (modeId != table[10]) {
                index = 3;
                if (modeId != table[15]) {
                    index = 4;
                    if (modeId != table[20])
                        index = 5;
                }
            }
        }
    }
    if (index >= 5)
        Abend_Panic(modeNotFoundMsg, modeId); /* "get_mode_info: can't find mode %d" */
    return modeInfoTable + index * 0x14;
}
#pragma scheduling on
/* Load the resource set for arcade mode (id 0x12F), via loadModeResources. */
void loadArcadeResources(void) { loadModeResources(0x12F); }

/* Load the resource set for career mode (id 0x130), via loadModeResources. */
void loadCareerResources(void) { loadModeResources(0x130); }

/* Load the resource set for demo mode (id 0x132), via loadModeResources. */
void loadDemoResources(void) { loadModeResources(0x132); }

/* Initialize/load the resource set for the given game mode id (tail-call to loadModeResources). */
void loadModeResourcesThunk(int modeId) {
    loadModeResources(modeId);
}

extern int currentGameMode;
/* Return the current game mode id (callers feed it to lookupModeInfoEntry as prev/current mode). */
int getGameMode(void) {
    return currentGameMode;
}

extern void *eveCount;
/* Return the number of event/menu entries registered in eveRecordTable (global counter eveCount). */
int getEveRecordCount(void) {
    return (int)eveCount;
}

extern int contestEntryCount;
/* Return the count of 0x28-byte contest-entry records in the global contestEntryTable. */
int getContestSlotCount(void) {
    return contestEntryCount;
}

/* Return a pointer to the 0x28-byte contest slot entry at index in the table
 * contestEntryTable. */
void *getContestSlotEntry(int index) DECOMP_DONT_INLINE {
    return &contestEntryTable[index * 0x28];
}

extern char contestEntryTable[];
extern char sEveContestNotFoundPanicMsg[];
extern void releaseValueFile(void *);
extern char resourceHandleTable[];
extern char resourcesReady;
extern int selectedObject;
#pragma scheduling invalid_target
/* Release every registered resource handle (releaseValueFile drops one reference
 * each), then empty the table, switch the game mode to 0x134 and clear the
 * resource-ready and selected-object flags. */
void unloadModeResources(void) {
    HandleTable *table;
    HandleTable *slot = (HandleTable *)&resourceHandleTable;
    int index = 0;
    table = slot;
    currentGameMode = 0x134;
    while (index < table->count) {
        releaseValueFile((void *)slot->handles[0]);
        slot = (HandleTable *)((char *)slot + 4);
        index++;
    }
    table->count = 0;
    resourcesReady = 0;
    selectedObject = 0;
}
#pragma scheduling on
extern char eveRecordTable[];
extern char myoEveRecordTable[];
/* Look up a record by signed id: nonnegative ids index eveRecordTable (0x84-byte
 * records), negative ones index myoEveRecordTable (0x88-byte records) with -1-id. */
char *getEveRecord(int id) DECOMP_DONT_INLINE {
    if (id >= 0) {
        return &eveRecordTable[id * 0x84];
    }
    return &myoEveRecordTable[(-1 - id) * 0x88];
}
#pragma scheduling invalid_target
/* Find the nth active contest entry for an event id in the contest table: walk the
 * 0x28-byte contestEntryTable records, counting the ones whose event id matches and
 * whose active flag (+0x24) is set; panic with the "eve %d, contest %d" message if
 * the table runs out before contestIndex matching entries are found. */
void *getEventContestEntry(int eventId, int contestIndex) {
    unsigned char *entryPtr = (unsigned char *)contestEntryTable;
    int matchCount = 0;
    unsigned int entryIndex = 0;
    int count = contestEntryCount;
    for (; count > 0; count--, entryPtr += 0x28, entryIndex++) {
        if (eventId == *(int *)(entryPtr + 4) && entryPtr[0x24] != 0) {
            if (matchCount == contestIndex)
                return &contestEntryTable[entryIndex * 0x28];
            matchCount++;
        }
    }
    Abend_Panic(sEveContestNotFoundPanicMsg, eventId, contestIndex);
    return 0;
}
#pragma scheduling on
extern void *getContestSlotEntry();
extern char *getEveRecord(int);
extern const char *getRaceEventDisplayName(int);
extern int classifyAboveThreshold(float);
extern volatile float kEventValueClassifyThreshold;
/* Look up the display name for the current contest slot entry's event type
 * (field +0x8 of the contestEntryTable entry); the lookup logs unknown ids. */
void getCurrentEventName(void) {
    getRaceEventDisplayName(*(int *)((char *)getContestSlotEntry() + 8));
}

#define kClassifyThreshold kEventValueClassifyThreshold

#pragma dont_inline on
/* Classifies value against the 16.0 threshold: 2 when above it, 1 otherwise. */
int classifyAboveThreshold(float value) {
    if (value > kEventValueClassifyThreshold) {
        return 2;
    }
    return 1;
}
#pragma dont_inline reset

#pragma dont_inline classifyAboveThreshold
/* Classify the current contest event: look up the record for the first contest
 * entry's event id and bucket its float at +0x78 (2 = above 16.0, 1 = not). */
void classifyCurrentEventValue(void) {
    char *record = getEveRecord(*(int *)((char *)getContestSlotEntry() + 4));
    classifyAboveThreshold(*(float *)(record + 0x78));
}

#pragma use_lmw_stmw off
/* Initialize/load resource data for the given mode id: look up the mode info,
 * reset the eve/contest counters, register optional extra value-file objects,
 * sort the eve tables, and format per-contest-entry strings when the mode
 * requests it; finally mark the resources ready. */
void loadModeResources(int modeId) {
    char pathBuf[0x80];
    register char *strBase = evesValStrings;
    register char *entry;
    register int i;
    void *modeInfo;
    int includeObject;

    loadCarClassObjects();
    modeInfo = lookupModeInfoEntry(modeId);
    selectedObject = 0;
    currentGameMode = *(int *)modeInfo;
    contestEntryCount = 0;
    lbl_8055D51C = 0;
    eveCount = 0;
    myoEveCount = 0;

    includeObject = *(int *)((char *)modeInfo + 8);
    if (includeObject != 0) {
        registerResourceObject(includeObject);
    }
    if (fn_8019B3C() != 0) {
        registerResourceObject((int)(strBase + 0x128));
    }
    if (fn_8019B54() != 0) {
        registerResourceObject((int)(strBase + 0x138));
    }
    sortEveTables();
    savedEveCount = (int)eveCount;
    savedContestCount = contestEntryCount;

    if (*(unsigned char *)((char *)modeInfo + 0x11) != 0) {
        entry = contestEntryTable;
        for (i = 0; i < savedContestCount; entry += 0x28, i++) {
            boundedSprintf(pathBuf, 0x80, strBase + 0x144,
                        *(int *)((char *)modeInfo + 4),
                        eveRecordTable + *(int *)(entry + 4) * 0x84 + 8,
                        getEventNameById(*(int *)(entry + 8)));
        }
    }
    applyMyoEventCounts();
    freeCarClassObjects();
    resourcesReady = 1;
}

#pragma cplusplus on
#pragma dont_inline on
extern "C" int isDirectToTrackOptionSet(void);
extern int strModeKey;
extern "C" char *strstr(const char *, const char *);
/* Returns 1 if this resource field is enabled for the current game mode: forced on when the direct-to-track option is set, else true when the field's "mode" option string contains the mode name from the mode info table. */ extern "C" int fieldMatchesCurrentMode(void *object) {
    /* Returns whether the given object matches the current mode (by "vr" string containing mode name), or 1 if forced. */
    struct Dummy {
        virtual int f0();
        virtual int f1();
        virtual int f2();
        virtual int f3();
        virtual const char *f4(const char *, int);
    };
    void *modeEntry;
    char *modeName;
    int isEnabled;
    const char *valueStr;
    if (isDirectToTrackOptionSet() != 0)
        return 1;
    modeEntry = lookupModeInfoEntry(currentGameMode);
    modeName = *(char **)((char *)modeEntry + 4);
    isEnabled = *(unsigned char *)((char *)modeEntry + 0x10);
    valueStr = ((Dummy *)object)->f4((const char *)&strModeKey, 0);
    if (valueStr != 0) {
        isEnabled = 0;
        if (strstr(valueStr, modeName) != 0)
            isEnabled = 1;
    }
    return isEnabled;
}
#pragma dont_inline reset
#pragma cplusplus reset

extern void clearStringList(void *list, int capacity);
extern void appendSuffixToStringList(void *buffer, int capacity, int suffix);
extern int getLeagueData(int league);
extern int findRaceEventIndex(void *eventName);
extern int getCarClassTypeByName(void);
extern int findChassisClassType(int chassisName);
extern void assertEveFieldAbsent(char *fieldName, void *fieldChecker, char *ownerName);
extern int findEventIdByName(void);
extern float kDefaultEveEventValue;
extern char strEveFieldLeague[];
extern char strEveFieldTrack[];
extern char strEveFieldName2[];
extern char strEveFieldName[4];
extern char strEveFieldLaps[];
extern char strEveFieldDrivers[];
extern char strEveFieldPurse[];
extern char strEveFieldContest[];
extern char strColonSpaceFormat[];
extern char strEveFieldRounds[];
extern char strEveFieldDate[];
extern char strEveFieldTime[];
extern int sprintf(char *, char *, ...);
extern char strEveFieldLeague[4];
extern char strEveFieldTrack[4];
extern char strEveFieldName2[4];
extern char strEveFieldLaps[4];
extern char strEveFieldDrivers[4];
extern char strEveFieldPurse[4];
extern char strEveFieldContest[4];
extern char strColonSpaceFormat[4];
extern char strEveFieldRounds[4];
extern char strEveFieldDate[4];
extern char strEveFieldTime[4];
extern void *memset(void *, int, unsigned int);
extern char *strncpy(char *, const char *, unsigned int);
extern int stricmp(const char *, const char *);
extern void fillEveRecord(void *, int, void *, void *);
/* Offsets into the eves.val string pool (evesValStrings); names reflect how
 * fillEveRecord uses each string, not the (unreadable) pool text. */
#define EVE_STR_UNKNOWN_TRACK_PANIC   0x168 /* panic: track name not in gRaceEvents */
#define EVE_STR_CAR_CLASS_FIELD       0x18C /* field naming the event's car class */
#define EVE_STR_CAR_CLASS_PANIC       0x198 /* panic: class resolved to "no chassis" (6) */
#define EVE_STR_PRIZE_FIELD           0x1C8 /* child list holding the prize entries */
#define EVE_STR_PRIZE_CHASSIS_PANIC   0x1D8 /* panic: prize chassis unknown (class 6) */
#define EVE_STR_PRIZE_COUNT_PANIC     0x208 /* panic: more than 8 prizes */
#define EVE_STR_EVENT_FIELD           0x244 /* field naming the contest's event */
#define EVE_STR_DRIVER_BIT_FIELD      0x250 /* driver bit index (1 << (n-1)) */
#define EVE_STR_CONTEST_COUNT_FIELD   0x25C /* count stored at contest +0x10, max 8 */
#define EVE_STR_SOLO_FIELD_A          0x268 /* one of a pair: exactly one must be set */
#define EVE_STR_SOLO_FIELD_B          0x278 /* ... the other of the pair */
#define EVE_STR_SOLO_PANIC            0x284 /* panic: pair check failed on the event */
#define EVE_STR_MASK_SOURCE_FIELD     0x2C8 /* driver-mask value (-1 = derive from bit) */
#define EVE_STR_CONTEST_FULL_PANIC    0x2D8 /* panic: contest table full (>= 0xFA) */
#define EVE_STR_CONTEST_LIMIT_PANIC   0x31C /* panic: >= 0x40 contests on one event */
#define EVE_STR_UNKNOWN_EVENT_PANIC   0x360 /* panic: event id resolved to 0 */
#define EVE_STR_MISSING_EVENT_PANIC   0x388 /* panic: contest has no event field */
#define EVE_STR_CONTEST_COUNT_PANIC   0x3B0 /* panic: contest count field > 8 */
#define EVE_STR_MASK_CLEAR_FIELD      0x3D0 /* bits cleared from the driver mask */
#define EVE_STR_CONTEST_SOLO_PANIC    0x3E8 /* panic: pair check failed on a contest */
#define EVE_STR_CONTEST_COUNT2_PANIC  0x428 /* panic: count*2 > 8 for event flag 0x400 */
#define EVE_STR_NO_CONTEST_PANIC      0x468 /* panic: event ended up with no contests */
#define H2(o, k) ((int (*)(void *, char *))*(void **)((char *)*(void **)(o) + 0xC))((o), (k))
#define H3(o, k, v) ((int (*)(void *, char *, int))*(void **)((char *)*(void **)(o) + 0xC))((o), (k), (v))
#pragma cplusplus on
/**
 * Fills one event (Eve) record slot while parsing eves.val.  The 0x84-byte record
 * is zeroed first, then: +0 event id, +4 league enum, +8 track name (0x20 bytes,
 * panics when findRaceEventIndex does not know it), +0x28 event name (0x40 bytes),
 * +0x68/+0x6C version flags (both 1), +0x70 number of contest children, +0x74 car
 * class (6 = "no chassis", panics), +0x78 the event value (kDefaultEveEventValue,
 * 12.0, until classifyCurrentEventValue buckets it against the 16.0 threshold),
 * +0x7C the prize list node and +0x80 the parsed source node.
 *
 * Everything else comes through the source node's virtuals: the event name (the
 * "name2" override when present), the car class by name, the prize list (each
 * entry's chassis class is validated, at most 8 prizes) and the child nodes.
 * Every "Contest" child is appended to contestEntryTable with lap/round/purse/
 * driver-mask validation, and the record must end up with at least one child.
 * `record` is the output slot, `eventId` its index, `srcNode` the parsed event
 * node, `panicStr` a context string for the panics.
 */
extern "C" void fillEveRecord(void *record, int eventId, void *srcNode, void *panicStr)
{
  /* The parsed parameter-table object (text_8023B764_.c's "table object" vtable):
   * v08 = the entry's identifier string; v0C = hasElement (nonzero when the table
   * holds that element); v14 = getString; v20 = getInt(element, default);
   * v54 = getEnum(element string -> index in a string list);
   * v5C = the named child list node (the prize list); v60 = child(i), 0 past the end;
   * v10 = list entry i -> two int outputs, nonzero while entries remain. */
  struct EveVT {
    virtual char *v08();
    virtual int v0C(char *);
    virtual int v10(int, int *, int *);
    virtual char *v14(char *);
    virtual void v18();
    virtual void v1C();
    virtual int v20(char *, int);
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual int v54(char *, char *);
    virtual void v58();
    virtual void *v5C(char *);
    virtual void *v60(int);
    int getEnum(char *key, char *list) {
      if (v0C(key) != 0) {
        return v54(key, list);
      }
      return 0;
    }
  };
  char *rec = (char *)record;
  register char *eveStrings = evesValStrings;
  char leagueList[0x100];
  char contestLabel[0xC0];
  EveVT *child;
  int carClassId;
  int unusedOut; /* second output of the prize list's v10 entry read; the prize's chassis class (carClassId) is all that matters */
  char copyChar;
  int leagueIndex;
  char *text;
  int remaining;
  int prizeIndex;
  int childIndex;
  int enumValue;
  int eventMask;
  char *dest;
      memset(record, 0, 0x84);
    *((int *)record) = eventId;
    clearStringList(leagueList, 0x100);
    leagueIndex = 0;
    do
    {
      int leagueNameAddr = getLeagueData(leagueIndex) + 8;
      appendSuffixToStringList(leagueList, 0x100, leagueNameAddr);
      leagueIndex++;
    }
    while (leagueIndex < 4);
    {
      register char *leagueKey;
      *((int *)(rec + 4)) = ((EveVT *)srcNode)->v0C(leagueKey = strEveFieldLeague) ? ((EveVT *)srcNode)->v54(leagueKey, leagueList) : 0;
    }
    text = ((EveVT *)srcNode)->v14(strEveFieldTrack);
    dest = rec + 8;
    remaining = 0x20;
    goto copy_body;
    copy_dec:
    if ((--remaining) > 0)
    {
      goto copy_body;
    }
    *(--dest) = 0;
    goto copy_done;
    copy_body:
    copyChar = *(text++);
    *(dest++) = copyChar;
    if (((signed char)copyChar) != 0)
    {
      goto copy_dec;
    }
    copy_done:
    if (findRaceEventIndex(rec + 8) == (-1))
    {
      Abend_Panic(eveStrings + EVE_STR_UNKNOWN_TRACK_PANIC, panicStr, rec + 8);
    }
    *((int *)(rec + 0x6C)) = 1;
    *((int *)(rec + 0x68)) = 1;
    if (((EveVT *)srcNode)->v0C(strEveFieldName2) != 0)
    {
      text = ((EveVT *)srcNode)->v14(strEveFieldName2);
    }
    else
    {
      text = ((EveVT *)srcNode)->v14(strEveFieldName);
    }
    strncpy(rec + 0x28, text, 0x40);
    rec[0x67] = 0;
    if (((EveVT *)srcNode)->v0C(eveStrings + EVE_STR_CAR_CLASS_FIELD) != 0)
    {
      enumValue = ((int (*)(char *))getCarClassTypeByName)(((EveVT *)srcNode)->v14(eveStrings + EVE_STR_CAR_CLASS_FIELD));
      *((int *)(rec + 0x74)) = enumValue;
      if (enumValue == 6)
      {
        Abend_Panic(eveStrings + EVE_STR_CAR_CLASS_PANIC, panicStr, rec + 0x28);
      }
    }
    else
    {
      *((int *)(rec + 0x74)) = 1;
    }
    *((float *)(rec + 0x78)) = kDefaultEveEventValue;
    *((void **)(rec + 0x7C)) = ((EveVT *)srcNode)->v5C(eveStrings + EVE_STR_PRIZE_FIELD);
    if ((*((void **)(rec + 0x7C))) != 0)
    {
      prizeIndex = 0;
      while (((EveVT *)(*((void **)(rec + 0x7C))))->v10(prizeIndex, &carClassId, &unusedOut) != 0)
      {
        if (findChassisClassType(carClassId) == 6)
        {
          Abend_Panic(eveStrings + EVE_STR_PRIZE_CHASSIS_PANIC, rec + 0x28, carClassId);
        }
        prizeIndex++;
      }
      if (prizeIndex > 7)
      {
        Abend_Panic(eveStrings + EVE_STR_PRIZE_COUNT_PANIC, rec + 0x28, prizeIndex, 7);
      }
    }
    *((void **)(rec + 0x80)) = srcNode;
    assertEveFieldAbsent(eveStrings + EVE_STR_EVENT_FIELD, srcNode, rec + 0x28);
    assertEveFieldAbsent(strEveFieldLaps, srcNode, rec + 0x28);
    assertEveFieldAbsent(strEveFieldDrivers, srcNode, rec + 0x28);
    assertEveFieldAbsent(eveStrings + EVE_STR_DRIVER_BIT_FIELD, srcNode, rec + 0x28);
    assertEveFieldAbsent(eveStrings + EVE_STR_CONTEST_COUNT_FIELD, srcNode, rec + 0x28);
    assertEveFieldAbsent(strEveFieldPurse, srcNode, rec + 0x28);
    if (((((EveVT *)srcNode)->v0C(eveStrings + EVE_STR_SOLO_FIELD_A) != 0) || (((EveVT *)srcNode)->v0C(eveStrings + EVE_STR_SOLO_FIELD_B) != 0)) && ((((EveVT *)srcNode)->v0C(eveStrings + EVE_STR_SOLO_FIELD_A) == 0) || (((EveVT *)srcNode)->v0C(eveStrings + EVE_STR_SOLO_FIELD_B) == 0)))
    {
      Abend_Panic(eveStrings + EVE_STR_SOLO_PANIC, rec + 0x28);
    }
    eventMask = ((EveVT *)srcNode)->v20(eveStrings + EVE_STR_MASK_SOURCE_FIELD, 0);
    childIndex = 0;
    while ((child = (EveVT *)((EveVT *)srcNode)->v60(childIndex)) != 0)
    {
      if (stricmp(child->v08(), strEveFieldContest) == 0)
      {
        char *contest;
        if (contestEntryCount >= 0xFA)
        {
          Abend_Panic(eveStrings + EVE_STR_CONTEST_FULL_PANIC, contestEntryCount);
        }
        if ((*((int *)(rec + 0x70))) >= 0x40)
        {
          Abend_Panic(eveStrings + EVE_STR_CONTEST_LIMIT_PANIC, rec + 0x28, *((int *)(rec + 0x70)));
        }
        contest = &contestEntryTable[contestEntryCount * 0x28];
        *((int *)contest) = contestEntryCount;
        *((int *)(contest + 4)) = *((int *)rec);
        contest[0x24] = 1;
        if (child->v0C(eveStrings + EVE_STR_EVENT_FIELD) != 0)
        {
          enumValue = ((int (*)(char *))findEventIdByName)(child->v14(eveStrings + EVE_STR_EVENT_FIELD));
          *((int *)(contest + 8)) = enumValue;
          if (enumValue == 0)
          {
            Abend_Panic(eveStrings + EVE_STR_UNKNOWN_EVENT_PANIC, rec + 0x28, contestEntryCount + 1);
          }
        }
        else
        {
          Abend_Panic(eveStrings + EVE_STR_MISSING_EVENT_PANIC, rec + 0x28, contestEntryCount + 1);
        }
        sprintf(contestLabel, strColonSpaceFormat, rec + 0x28, getRaceEventDisplayName(*((int *)(contest + 8))));
        *((int *)(contest + 0xC)) = child->v20(strEveFieldLaps, 0);
        *((int *)(contest + 0x10)) = child->v20(eveStrings + EVE_STR_CONTEST_COUNT_FIELD, 8);
        if ((*((int *)(contest + 0x10))) > 8)
        {
          Abend_Panic(eveStrings + EVE_STR_CONTEST_COUNT_PANIC, contestLabel, *((int *)(contest + 0x10)), 8);
        }
        enumValue = child->v20(eveStrings + EVE_STR_MASK_SOURCE_FIELD, -1);
        *((int *)(contest + 0x14)) = enumValue;
        if (((unsigned int)(enumValue + 0x10000)) == 0xffffU)
        {
          int maskBits = child->v20(eveStrings + EVE_STR_DRIVER_BIT_FIELD, 0);
          if (maskBits != 0)
          {
            *((int *)(contest + 0x14)) = 1 << (maskBits - 1);
          }
          else
          {
            *((int *)(contest + 0x14)) = 0;
          }
        }
        *((int *)(contest + 0x14)) |= eventMask;
        *((int *)(contest + 0x14)) &= ~child->v20(eveStrings + EVE_STR_MASK_CLEAR_FIELD, 0);
        *((int *)(contest + 0x18)) = child->v20(strEveFieldRounds, 1);
        *((int *)(contest + 0x1C)) = child->v20(strEveFieldPurse, 0x3E8);
        *((void **)(contest + 0x20)) = child;
        assertEveFieldAbsent(strEveFieldLeague, child, contestLabel);
        assertEveFieldAbsent(strEveFieldDate, child, contestLabel);
        assertEveFieldAbsent(strEveFieldTime, child, contestLabel);
        if (((child->v0C(eveStrings + EVE_STR_SOLO_FIELD_A) != 0) || (child->v0C(eveStrings + EVE_STR_SOLO_FIELD_B) != 0)) && ((child->v0C(eveStrings + EVE_STR_SOLO_FIELD_A) == 0) || (child->v0C(eveStrings + EVE_STR_SOLO_FIELD_B) == 0)))
        {
          Abend_Panic(eveStrings + EVE_STR_CONTEST_SOLO_PANIC, contestLabel);
        }
        if ((((*((int *)(contest + 8))) & 0x400) != 0) && (((*((int *)(contest + 0x10))) * 2) > 8))
        {
          Abend_Panic(eveStrings + EVE_STR_CONTEST_COUNT2_PANIC, contestLabel, *((int *)(contest + 0x10)), *((int *)(contest + 0x10)), 8);
        }
        contestEntryCount++;
        *((int *)(rec + 0x70)) += 1;
      }
      childIndex++;
    }
    if ((*((int *)(rec + 0x70))) <= 0)
    {
      Abend_Panic(eveStrings + EVE_STR_NO_CONTEST_PANIC, rec + 0x28);
    }
}
/* Virtual lookup: when the object's isReady predicate (+0xC) passes, return what
 * its getValue(argument) (+0x1C) gives; otherwise return the caller's fallback. */
extern "C" int getVirtualValueWithFallback(void *object, int argument, int fallback) {
    struct VirtualObject {
        virtual int _08();
        virtual int isReady();
        virtual int _10();
        virtual int _14();
        virtual int _18();
        virtual int getValue(int index);
    };
    int result;
    if (((VirtualObject *)object)->isReady()) {
        result = ((VirtualObject *)object)->getValue(argument);
    } else {
        result = fallback;
    }
    return result;
}
#pragma cplusplus reset
extern char strEveFieldName[4];
extern char strEveFieldInclude[4];
extern char strEveFieldEve[4];
extern char strEveFieldMyoEve[4];
extern int stricmp();
extern int isResourceRegistered();
extern int fieldMatchesCurrentMode();
extern void fillEveRecord();
#pragma cplusplus on
/**
 * Walks the children of the "Eves" value file (rootHandle): an "Include" child
 * registers its Name resource; an "Eve" child that matches the current mode fills
 * the next eveRecordTable slot; a "MyoEve" child fills myoEveRecordTable; any other
 * name becomes selectedObject. panicContext (the source object id) is forwarded to
 * fillEveRecord for its panic messages.
 */
extern "C" void initEveValueFields(int rootHandle, int panicContext) {
    struct Dummy {
        virtual char *name();
        virtual void *child(int);
        virtual void *_10();
        virtual char *get(char *);
        virtual void set(char *, int);
    };
    int i;
    Dummy *obj;
    char *base = evesValStrings;
    if (rootHandle != 0) {
        for (i = 0; (obj = (Dummy *)((Dummy *)rootHandle)->child(i)) != 0; i++) {
            if (stricmp(obj->name(), strEveFieldInclude) == 0) {
                if (isResourceRegistered(obj->get(strEveFieldName)) == 0)
                    Abend_Panic(evesValStrings + 0x488, obj->get(strEveFieldName));
                obj->set(strEveFieldName, 0);
                ((void (*)())registerResourceObject)();
            } else if (stricmp(obj->name(), strEveFieldEve) == 0) {
                if ((int)eveCount >= 0x23)
                    Abend_Panic(evesValStrings + 0x4B4, (int)eveCount - 1);
                if (fieldMatchesCurrentMode(obj) != 0) {
                    fillEveRecord(eveRecordTable + (int)eveCount * 0x84, (int)eveCount, obj, panicContext);
                    eveCount = (void *)((int)eveCount + 1);
                }
            } else if (stricmp(obj->name(), strEveFieldMyoEve) == 0) {
                if (myoEveCount >= 0x23)
                    Abend_Panic(evesValStrings + 0x4E4, myoEveCount - 1);
                if (fieldMatchesCurrentMode(obj) != 0) {
                    fillEveRecord(myoEveRecordTable + myoEveCount * 0x88, -1 - myoEveCount, obj, panicContext);
                    *(int *)(myoEveRecordTable + myoEveCount * 0x88 + 0x84) = 0;
                    myoEveCount += 1;
                }
            } else if (stricmp(obj->name(), base + 0x524) == 0 && selectedObject == 0) {
                selectedObject = (int)obj;
            }
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
/* Panics with "Eve: <owner> shouldn't have a <field> field" if the checker accepts
 * fieldName. */
extern "C" void assertEveFieldAbsent(char *fieldName, void *fieldChecker, char *ownerName) {
    /* Reports an error if the checker accepts fieldName: ownerName should not have that field. */
    struct FieldCheckerVTable {
        virtual int f0();
        virtual int Matches(char *);
    };
    if (((FieldCheckerVTable *)fieldChecker)->Matches(fieldName) != 0)
        Abend_Panic(sEveFieldAbsentPanicMsg, ownerName, fieldName);
}
#pragma cplusplus reset
extern char lbl_802FCB74[];
extern int isResourceRegistered(void);
extern int getValueFile(int);
extern void initEveValueFields(int, int);
#pragma scheduling invalid_target
/* Register a resource object: if the resource is enabled for the current mode,
 * load its value file, append the handle to resourceHandleTable and initialize the
 * entry. */
void registerResourceObject(int object) {
    int count;
    int handle;
    int *table;
    if (object == 0)
        return;
    if (isResourceRegistered() == 0)
        return;
    handle = getValueFile(object);
    table = (int *)resourceHandleTable;
    count = table[0x20];
    table[count] = handle;
    table[0x20] = count + 1;
    initEveValueFields(handle, object);
}

#pragma scheduling on
#pragma cplusplus on
/* qsort comparator: order records by the "display_order" attribute (default 99)
   of the child object at +0x80, read through virtual slot 6. */
/* qsort comparator: order records by their child's display_order attribute (default 99). */ extern "C" int compareDisplayOrder(void *__restrict lhs, void *rhs) {
    struct DisplayOrderProvider {
        virtual int f0();
        virtual int f1();
        virtual int f2();
        virtual int f3();
        virtual int f4();
        virtual int f5();
        virtual int getDisplayOrder(char *, int);
    };
    void *provider = *(void **)((char *)lhs + 0x80);
    int lhsOrder = ((DisplayOrderProvider *)provider)->getDisplayOrder(lbl_802FCB74, 0x63);
    int rhsOrder = ((DisplayOrderProvider *)*(void **)((char *)rhs + 0x80))->getDisplayOrder(lbl_802FCB74, 0x63);
    return lhsOrder - rhsOrder;
}
#pragma cplusplus reset
#pragma scheduling invalid_target
/* qsort comparator: order eve records by the primary value at +0x68, breaking ties
 * with the secondary value at +0x6C. */
int compareEveRecords(void *lhs, void *rhs) {
    int rhsPrimary = ((int *)rhs)[0x1A];
    int lhsPrimary = ((int *)lhs)[0x1A];
    if (lhsPrimary == rhsPrimary) {
        return ((int *)lhs)[0x1B] - ((int *)rhs)[0x1B];
    }
    return lhsPrimary - rhsPrimary;
}

void sortEveTables(void)
{
  char *base = lbl_80351828;
    long i;
  if (currentGameMode == 0x133)
  {
    qsort(base + 0x98, (int) eveCount, 0x84, (void *) compareDisplayOrder);
    qsort(base + 0x39B8, myoEveCount, 0x88, (void *) compareDisplayOrder);
  }
  else
    if (currentGameMode == 0x130)
  {
    qsort(base + 0x98, (int) eveCount, 0x84, (void *) compareEveRecords);
    qsort(base + 0x39B8, myoEveCount, 0x88, (void *) compareEveRecords);
  }
  {
    int xcount = contestEntryCount;
    char *entry = base + 0x12a8;
    int n1 = (int) eveCount;
    int n2 = myoEveCount;
    int y;
    int x;
    int found;
    for (x = 0; x < xcount; entry += 0x28, x++)
    {
      found = 0;
      {
        char *p = base + 0x98;
        int y;
        for (y = 0; y < n1; p += 0x84, y++)
        {
          if ((*((int *) p)) == (*((int *) (entry + 4))))
          {
            *((int *) (entry + 4)) = y;
            found = 1;
            break;
          }
        }

      }
      if (!found)
      {
        char *p = base + 0x39b8;
        for (y = 0; y < n2; y++, p += 0x88)
        {
          if ((*((int *) p)) == (*((int *) (entry + 4))))
          {
            *((int *) (entry + 4)) = (-1) - y;
            break;
          }
        }

      }
    }

  }
  {
    int n = (int) eveCount;
    for (i = 0; i < n; i++)
    {
      *((int *) (base + 0x98 + (i * 0x84))) = i;
    }

  }
  {
    int n = myoEveCount;
    for (i = 0; i < n; i++)
    {
      *((int *) (base + 0x39b8 + (i * 0x88))) = (-1) - i;
    }

  }
}

extern int myoEveCount;

/* One record of myoEveRecordTable (stride 0x88): a myo event.  getEveRecord
 * maps the negative id -1-y to record y, so its id field is negative. */
typedef struct MyoEveRecord {
    int id;              /* +0x00: event id, referenced by ContestEntry.eventId */
    char unk_04[0x6C];
    int pendingCount;    /* +0x70: count to add to totalCount on the next flush */
    char unk_74[0x10];
    int totalCount;      /* +0x84: accumulated count */
} MyoEveRecord;

/* One entry of the global contest table contestEntryTable (stride 0x28,
 * count contestEntryCount); see getContestSlotEntry. */
typedef struct ContestEntry {
    int index;            /* +0x00 */
    int eventId;          /* +0x04: the event the contest belongs to */
    int type;             /* +0x08 */
    int unk_0C[5];
    void *table;          /* +0x20 */
    unsigned char inUse;  /* +0x24: the entry holds a contest */
} ContestEntry;

#pragma scheduling 603
/* Flush each myo event record's pending count into its total, then clear the
   in-use flag of every contest entry whose eventId is one of those records. */
void applyMyoEventCounts(void) {
    MyoEveRecord *record = (MyoEveRecord *)myoEveRecordTable;
    int recordIndex;
    for (recordIndex = 0; recordIndex < myoEveCount; recordIndex++, record++) {
        record->totalCount += record->pendingCount;
        record->pendingCount = 0;
    }
    {
        ContestEntry *entry = (ContestEntry *)contestEntryTable;
        MyoEveRecord *match;
        int entryIndex;
        for (entryIndex = 0; entryIndex < contestEntryCount; entry++, entryIndex++) {
            int matchIndex;
            match = (MyoEveRecord *)myoEveRecordTable;
            for (matchIndex = 0; matchIndex < myoEveCount; matchIndex++, match++) {
                if (entry->eventId == match->id)
                    entry->inUse = 0;
            }
        }
    }
}
#pragma scheduling reset
extern char lbl_802FCB74[];
extern int isResourceRegistered(void);
extern int getValueFile(int);
extern void initEveValueFields(int, int);
