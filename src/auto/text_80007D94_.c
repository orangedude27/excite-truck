// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
// Symbol guide (the project cannot rename game symbols yet): loadRaceEvents
// (loadRaceEventTable), freeRaceEventConfig (releaseRaceEventConfig), initRaceEvents (initRaceEventSubsystem),
// shutdownRaceEvents (shutdownRaceEventSubsystem), getEventName (getEventNameById), getEventTypeName
// (getRaceEventDisplayName), getEventId (findEventIdByName), getRaceEventCount,
// findRaceEventIndex, getRaceEventName,
// getRaceEventDisplayString (getEventDisplayName), getRaceEventEnviron (getEventEnvironName).
#include <types.h>
#include <macros.h>

/* Parsed "excite_beta_race" config: 0xC-byte records, the entry count at +0x1E0
   and the owning config object at +0x1E4. */
typedef struct {
    u8 entries[0x1E0];
    u32 count;
    void *config;
} RaceEventTable;

/* One row of the static event-id table: id, internal name, display name. */
typedef struct {
    u32 eventId;
    const char *name;
    const char *displayName;
} EventNameEntry;

extern RaceEventTable gRaceEvents;   /* global race-event table */
extern EventNameEntry gEventNameTable[]; /* event-id/name table */
extern const char s_cantFindEventTypeMsg[];
extern const char sQuestionMark[1];
extern const char s_unknownString[1];
extern const char kInvalidEventName[1];
void resetRaceEventBootstrap(void);
void loadArcadeResources(void);
void releaseValueFile(void*);
void Abend_Panic(const char*, ...);

int stricmp(const char*, const char*);
extern void qsort(void *, u32, u32, int (*)(const void *, const void *));
const char* getRaceEventName(s32);
void unloadModeResources(void);
void runAlarmHandlerStages(void);
void Abend_Log(const char*, ...);
extern const char sNoSuchEventIdentifierFmt[];
/* qsort comparator for race-event names: compares the two name pointers case-insensitively. */
/* qsort comparator for race-event names: compares the two name pointers case-insensitively via stricmp. */ void compareRaceEventNames(const char** lhs, const char** rhs) {
    stricmp(*lhs, *rhs);
}

extern void *getValueFile(void *);
extern char sExciteBetaRaceStrings[];
DECL_SECTION(".sdata") extern const char sTrackItemName[];
DECL_SECTION(".sdata") extern const char sTrackNameKey[];
DECL_SECTION(".sdata") extern const char sEmptyDefaultString[];
DECL_SECTION(".sdata") extern const char sEnvironKey[];
#pragma cplusplus on
#pragma scheduling invalid_target
extern "C" void loadRaceEventTable(void) {
    struct Config {
        virtual void unused();
        virtual void *getEntry(u32);
    };
    struct Item {
        virtual const char *getName();
        virtual void unused1();
        virtual void unused2();
        virtual const char *getValue(const char *);
        virtual void *getString(const char *, const char *);
    };
    volatile u32 *table;
    char *base;
    void *initialConfig;
    u32 nextEntryIndex;

    /* Load "track" items from the "excite_beta_race" config into gRaceEvents.
     * Each 0xC-byte slot holds {name, display string, environ}; abort past 0x28
     * entries, then sort the table by name with compareRaceEventNames. */
    base = sExciteBetaRaceStrings;
    initialConfig = getValueFile(base + 0x68);
    table = (volatile u32 *)&gRaceEvents;
    table[0x79] = (u32)initialConfig;
    nextEntryIndex = 0;
    table[0x78] = 0;

loop:
    {
        void *config;
        Item *entry;
        void *value;
        u32 count;
        u32 entryIndex;

        config = (void *)table[0x79];
        entryIndex = nextEntryIndex;
        nextEntryIndex++;
        entry = (Item *)((Config *)config)->getEntry(entryIndex);
        if (entry == 0) {
            goto done;
        }
        if (stricmp(entry->getName(), sTrackItemName) != 0) {
            goto loop;
        }

        value = (void *)entry->getValue(sTrackNameKey);
        *(void **)((u8 *)table + table[0x78] * 0xC) = value;

        value = entry->getString(base + 0x74, sEmptyDefaultString);
        *(void **)((u8 *)table + table[0x78] * 0xC + 4) = value;

        value = entry->getString(sEnvironKey, sEmptyDefaultString);
        *(void **)((u8 *)table + table[0x78] * 0xC + 8) = value;

        count = table[0x78] + 1;
        table[0x78] = count;
        if (count < 0x28) {
            goto loop;
        }
        Abend_Panic(base + 0x84);
    }

done:
    qsort(&gRaceEvents, *(volatile u32 *)((u8 *)&gRaceEvents + 0x1E0), 0xC, (int (*)(const void *, const void *))compareRaceEventNames);
}
#pragma scheduling on
#pragma cplusplus reset

#pragma dont_inline on
/* Tear down the parsed "excite_beta_race" config: release the config object
 * held at offset 0x1E4 of the global race-event table and clear the pointer. */
void releaseRaceEventConfig(void) {
    RaceEventTable *raceTable = &gRaceEvents;
    releaseValueFile(raceTable->config);
    raceTable->config = 0;
}
#pragma dont_inline reset

/* Bootstrap the race-event subsystem: parse the config, then reset controllers. */
void initRaceEventSubsystem(void) {
    loadRaceEventTable();
    resetRaceEventBootstrap();
    loadArcadeResources();
}

#pragma dont_inline releaseRaceEventConfig
void releaseRaceEventConfig(void);
#pragma dont_inline releaseRaceEventConfig
/* Tear down the race-event subsystem: release the per-controller model list, resume the pending alarm thread, then free the parsed config. */ void shutdownRaceEventSubsystem(void) {
    /* Tear down the race-event subsystem: release the per-controller model
       list, resume the pending alarm thread, then free the parsed config. */
    unloadModeResources();
    runAlarmHandlerStages();
    releaseRaceEventConfig();
}
#pragma scheduling invalid_target
/* Look up an event ID's name string in gEventNameTable; panic if the table has no such ID. */ const char* getEventNameById(u32 eventId) {
    /* Look up the name string for an event ID in the event table, or return "?" if not found. */
    EventNameEntry *entry = gEventNameTable;
    while (entry->eventId) {
        if (entry->eventId == eventId) return entry->name;
        entry++;
    }
    Abend_Panic(s_cantFindEventTypeMsg, eventId);
    return sQuestionMark;
}
#pragma scheduling on
/* Returns the display name for a race event type id from gEventNameTable; panics ("can't find event type") if the id is absent, falling back to "unknown". */ const char* getRaceEventDisplayName(u32 eventType) {
    /* Look up the display name for an event type ID in the event type table, or return "unknown" if not found. */
    EventNameEntry *entry;
    u32 id;
    for (entry = gEventNameTable; (id = entry->eventId) != 0; ++entry) {
        if (id == eventType) return entry->displayName;
    }
    Abend_Panic(s_cantFindEventTypeMsg, eventType);
    return s_unknownString;
}

#pragma scheduling invalid_target
/* Find the event id for an identifier string, scanning the event-name table. */
/* Return the id of the event named by `eventName`, scanning gEventNameTable; log and return 0 when absent. */ u32 findEventIdByName(const char* eventName) {
    register u32 eventId;
    register EventNameEntry *entry;
    for (entry = gEventNameTable; (eventId = entry->eventId) != 0; ++entry) {
        if (strcmp(entry->name, eventName) == 0) return eventId;
    }
    Abend_Log(sNoSuchEventIdentifierFmt, eventName);
    return 0;
}
#pragma scheduling on
/* Returns the number of populated race-event entries in the global event table. */
/* Return how many race-event entries the parsed event table holds. */ u32 getRaceEventCount(void) {
    return gRaceEvents.count;
}

#pragma dont_inline on
/* Returns the index of the named entry in the gRaceEvents table, or -1 if not found. */
/* Finds the index of the gRaceEvents entry with the given event name (case-insensitive), or -1 if absent. */ s32 findRaceEventIndex(eventName)
const char* eventName;
{
    s32 index = 0;
    goto compare;
body:
    if (stricmp(eventName, getRaceEventName(index)) == 0) {
        return index;
    }
    index++;
compare:
    if (index < (s32)getRaceEventCount()) {
        goto body;
    }
    return -1;
}
#pragma dont_inline reset

/* Return the name string of the race-event table entry at index (0xC-byte records,
 * count at offset 0x1E0), or "invalid" if the index is out of range. */
const char* getRaceEventName(s32 index) {
    if (index < 0) {
        goto done;
    }
    if (index >= *(s32 *)((u8 *)&gRaceEvents + 0x1E0)) {
        goto done;
    }
    return *(const char **)((u8 *)&gRaceEvents + index * 0xC);

done:
    return kInvalidEventName;
}

/* Returns the display-string field (offset 4) of the race-event table entry selected by the caller's name lookup. */
const char* getEventDisplayName(void) {
    return *(const char**)((u8*)&gRaceEvents + findRaceEventIndex() * 0xC + 4);
}

/* Returns the "environ" field (offset 8) of the race-event table entry whose name
 * matches; the caller's name argument is forwarded in r3 to the lookup findRaceEventIndex. */
s32 getEventEnvironName(void) {
    return *(s32 *)((u8 *)&gRaceEvents + findRaceEventIndex() * 0xC + 8);
}

s32 getContestLapCount(void *ref) {
    /* Return the lap count of the contest this reference record points at; a set first flag yields 200. */
    typedef struct { s32 contestIndex; u8 pad04[0x0C]; u32 flags; } ContestRef;
    typedef struct { s32 pad00[3]; s32 laps; } ContestLaps;
    s32 laps;
    if (((ContestRef *)ref)->flags & 1) goto done;
    laps = ((ContestLaps *)getContestSlotEntry(((ContestRef *)ref)->contestIndex))->laps;
    return laps;
done:
    return 0xC8;
}

#pragma dont_inline on
/* Reset a 0x14-byte contest reference record to its empty state: index -1 at offset 0, all other fields 0. */
/* Reset a 0x14-byte contest reference record to empty: index -1 at +0, remaining fields zeroed. */ void resetContestRef(void *ref) {
    *(s32 *)((u8 *)ref + 0) = -1;
    *(u32 *)((u8 *)ref + 4) = 0;
    *(u32 *)((u8 *)ref + 0x10) = 0;
    *(u32 *)((u8 *)ref + 0xC) = 0;
    *(u32 *)((u8 *)ref + 8) = 0;
}
#pragma dont_inline reset

#pragma dont_inline resetContestRef
/* Reset a 0x14-byte contest reference record, then fill it from contestEntryTable[index]:
 * the contest's index overwrites the reset -1 at +0 and its type word lands at +4. */
void initContestRef(void *ref, s32 index) {
    void *entry;

    resetContestRef(ref);
    entry = (void *)getContestSlotEntry(index);
    *(u32 *)((u8 *)ref) = *(u32 *)((u8 *)entry);
    *(u32 *)((u8 *)ref + 4) = *(u32 *)((u8 *)entry + 8);
}
