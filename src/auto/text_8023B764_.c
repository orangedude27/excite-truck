// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef struct { s32 w[40]; } Tail8023C210;
typedef struct { s32 pad; s32 a, b, c; u8 d, e, f, g; Tail8023C210 t; } Dst8023C210;
typedef struct { s32 a, b, c; u8 d, e, f, g; Tail8023C210 t; } Src8023C210;
extern s32 getCarDef(s32);
extern s32 getInputNibble(void);
extern s32 initLeagueEntry(s32, s32);
extern void resetDriverSlot(s32);
extern void setBaseEntryCount(s32);

extern void MRoll_Reset(void);
extern int MRoll_SelectTrucks(int);
extern void MSingle_RefreshDrivers(void);
extern void MSingle_DoEvent(int, int, int, int, int);
extern void clearAchievementBlocksThunk(void);
extern int MEvent_SelectMultiplayer(int *, int *, int *);
extern s32 fn_80128668(void);
extern void runGameLoop(void *);
extern void restartGameFromContext(void);
extern u8 lbl_803413A8[];
extern s32 atoi();
extern void Abend_Panic(const char *, ...);
extern const char lbl_80341354[]; /* "Can't set %d players.  That's crazy." */
extern s32 lbl_8055BB30;
extern s32 Difficulty_ReadBool(s32, s32, s32);
extern void HomeMenu_setMode(s32);
extern void showContestEntryScreen(s32, s32, s32);
extern void stopMusic(void);
extern void clearEventPathGroups(void);
extern void shutdownUiCompletely(void);
extern void setupContestTrack(void *, s32, s32);
extern void buildEntrySelectionList(void *, s32);
extern void setupVehicleIds(void *, void *, s32, s32);
extern void buildReversedEntryPairs(s32 *, s32, void *);
extern void setupRaceEntryState(void *, s32 *);
extern s32 isWidescreenMode(void);
extern void setScreenCaptureRect(s32, s32, s32, s32);
extern const char mirrorModeKey[];
/* Queries the "mirror_mode" setting for the given key/index through the
 * resource lookup in Difficulty_ReadBool; returns nonzero when it is enabled. */
/* Return nonzero when the "mirror_mode" setting (mirrorModeKey) is enabled for the given key/index. */ s32 isMirrorModeEnabled(s32 key, s32 index) {
    return Difficulty_ReadBool((s32)&mirrorModeKey, key, index);
}

#pragma dont_inline on
#pragma scheduling invalid_target
/* Submit the event screen's GX region (640-wide pixel x/y/width/height, widescreen-dependent) to setScreenCaptureRect. */ void submitEventScreenRect(void) {
    /* Compute a horizontal scissor/rect region and submit it; values depend on isWidescreenMode(). */
    s32 leftEdge;
    s32 rightEdge;

    leftEdge = 0x129;
    rightEdge = 0x18D;
    if (isWidescreenMode() == 0) {
        leftEdge = 0x136;
        rightEdge = 0x1BC;
    }
    setScreenCaptureRect((leftEdge * 0x280) / 512, 0x188, ((rightEdge - leftEdge) * 0x280) / 512, 0x1F);
}
#pragma scheduling on
#pragma dont_inline reset

#pragma push
#pragma opt_common_subs off
/* Initialize and run one game context frame sequence, preparing buffers/state used by subsequent systems. */
/* Prepare one event frame: reset home-menu mode, run the entry-selection UI flow, set the screen rect, stop music, clear event-path slots, fully shut down the UI, then copy the contest track name, build the entry selection/vehicle lists and load race resources. */ void MSingle_BeginEventFrame(void *context, s32 cupIndex, s32 eventIndex, s32 mirrorMode) {
    s32 tempBuf[16];
    HomeMenu_setMode(0);
    showContestEntryScreen(cupIndex, eventIndex, mirrorMode);
    submitEventScreenRect();
    stopMusic();
    clearEventPathGroups();
    shutdownUiCompletely();
    setupContestTrack(context, cupIndex, eventIndex);
    buildEntrySelectionList((u8 *)context + 0x3F8, cupIndex);
    setupVehicleIds(context, (u8 *)context + 0x3F8, 0, 1);
    buildReversedEntryPairs(tempBuf, *(s32 *)((u8 *)context + 0x3E4), (u8 *)context + 0x3F8);
    setupRaceEntryState(context, tempBuf);
}
#pragma pop
/* Run one context/frame update: initialize per-frame state, run subsystems, then post-update steps. */
/* Runs one event-screen context/frame update: unloads overlay state, releases the carstate block, draws the black DL context, submits the event screen rect, runs the UI step, then (when not direct-to-track) rebuilds player group event entries and enables music. */ void MSingle_EndEventFrame(s32 context) {
    unloadTrackResources();
    freeVehicleIds(context, context + 0x3F8);
    drawBlackScreenContext();
    submitEventScreenRect();
    initUiSubsystemMode1();
    if (isDirectToTrackOptionSet() == 0) {
        initPlayerGroupEventEntries();
    }
    startMusic();
}

#pragma scheduling invalid_target
/* Run one game-loop frame through the result callback: install the lbl_803413A8
 * vtable (whose submit() slot copyEventResultRecord copies the frame result into
 * `callback`), then copy the submitted record into `result`; when `reset` is
 * nonzero, restart the frame context through restartGameFromContext instead. */
void MSingle_RunEventFrame(void *context, void *result, s32 reset) {
    struct EventResultCallback {
        u8 *vtable;                        /* lbl_803413A8: begin/submit/finish slots */
        s32 field0, field1, field2;       /* result words filled by submit() */
        u8 field3, field4, field5, field6;
        Tail8023C210 tail;                /* 0xA0-byte result tail */
    } callback;
    Src8023C210 *record;
    if (reset == 0) {
        callback.vtable = lbl_803413A8;
        ((void (*)(void *, void *))runGameLoop)(context, &callback);
        if (result != 0) {
            record = (Src8023C210 *)result;
            record->a = callback.field0;
            record->b = callback.field1;
            record->c = callback.field2;
            record->d = callback.field3;
            record->e = callback.field4;
            record->f = callback.field5;
            record->t = callback.tail;
        }
    } else {
        restartGameFromContext();
    }
}
#pragma scheduling on
/* Deleting-destructor helper: free obj via the pool allocator when it is non-null and deleteIt is set, then return it. */ s32 safeDeleteObject3(s32 obj, s32 deleteIt) {
    /* CodeWarrior deleting-destructor helper: free the object when deleting, then return it. */
    if (obj != 0 && deleteIt > 0) {
        fn_80128668();
    }
    return obj;
}

extern s32 getHeapRingAllocBytes(s32);
extern s32 getHeapRingThirdFigureStub(void);
extern s32 isGameActive(void);
extern void reloadResourceTocs(void);
extern void resetEventContext(void *);
extern void Abend_Log(const char *, ...);
extern void setActiveController(s32);
extern s32 isSingleMovieMode(void);
extern void retireSingleMovie(void);
extern void playUiSingleMovie(void);
extern char lbl_80341314[];
extern char lbl_80341328[];
#pragma scheduling invalid_target
#pragma use_lmw_stmw off
#pragma dont_inline on
void MSingle_DoEvent(s32 cupIndex, s32 eventIndex, s32 resultBuffer, s32 mirrorMode, s32 resetFlag) {
    /* Single-player event loop ("msingle:do_event()"): every iteration fills in a
       frame record, resets the frame context, sets up and plays the event (querying
       the mirror-mode option), submits the result and closes the frame, until the
       loop reports itself inactive. */
    struct Context {
        u8 pad[0x3E4];
        s32 value;      /* +0x3E4: event state word read by the mirror-mode query */
        s32 unk_3E8;
        s32 mirrorMode; /* +0x3EC: the caller's mirror-mode flag */
        s32 zero;       /* +0x3F0 */
        s32 flags;      /* +0x3F4: bit 1 set when the mirror-mode query fails */
        u8 trailing[0x40];
    };
    struct Frame {
        const char *resource;
        s32 resource0;
        s32 resource1;
        s32 resource2;
        struct Context context;
    } frame;
    const char *eventResource;
    s32 wasEventActive = isSingleMovieMode();
    if (wasEventActive != 0)
        retireSingleMovie();
    eventResource = lbl_80341314;
    do {
        frame.resource = eventResource;
        frame.resource0 = getHeapRingAllocBytes(0);
        frame.resource1 = getHeapRingAllocBytes(1);
        frame.resource2 = getHeapRingThirdFigureStub();
        if (isGameActive() != 0)
            reloadResourceTocs();
        resetEventContext(&frame.context);
        MSingle_BeginEventFrame(&frame.context, cupIndex, eventIndex, mirrorMode);
        frame.context.zero = 0;
        frame.context.mirrorMode = mirrorMode;
        if (isMirrorModeEnabled(mirrorMode, frame.context.value) != 0) {
            Abend_Log(lbl_80341328);
            frame.context.flags |= 2;
        }
        MSingle_RunEventFrame(&frame.context, (void *)resultBuffer, resetFlag);
        MSingle_EndEventFrame((s32)&frame.context);
    } while (isGameActive() != 0);
    setActiveController(0);
    if (wasEventActive != 0)
        playUiSingleMovie();
}
/* Refresh the cached per-driver state (vehicle, override, league) for every active driver slot. */
void MSingle_RefreshDrivers(void) {
    s32 vehicleId, league, overrideValue;
    s32 driverCount = MRoll_getActivePlayerCountWrapper();
    s32 driverIndex;
    s32 driverId;
    setRecordEntryCount();
    for (driverIndex = 0; driverIndex < driverCount; driverIndex++) {
        driverId = *(s32 *)((u8 *)getCarDef(driverIndex) + 4);
        MRoll_getDriverInfo(driverIndex, &vehicleId, &overrideValue, &league);
        initLeagueEntry(league, driverIndex);
        resetPlayerDriver(driverIndex);
        applyDriverSelection(driverIndex, driverId, vehicleId, overrideValue);
    }
}

#pragma dont_inline on
/* Runs the multiplayer event selection and race loop: repeatedly prompts for an event (MEvent_SelectMultiplayer), runs truck selection (MRoll_SelectTrucks), and if not canceled refreshes driver slots and executes the event (MSingle_DoEvent). */
/* Multiplayer event loop: prompt for an event, run truck selection, then refresh drivers and run the event unless canceled. */ void runMultiplayerEventLoop(void) {
    s32 cupIndex;
    s32 eventIndex;
    s32 mirrorMode;

    cupIndex = 0;
    eventIndex = 0;
    mirrorMode = 0;
    goto select_event;
run_event:
    MRoll_Reset();
    if (MRoll_SelectTrucks(1) != 1) {
        MSingle_RefreshDrivers();
        MSingle_DoEvent(cupIndex, eventIndex, 0, mirrorMode, 0);
        clearAchievementBlocksThunk();
    }
select_event:
    if (MEvent_SelectMultiplayer(&cupIndex, &eventIndex, &mirrorMode) != 0) goto run_event;
}
#pragma dont_inline reset

#pragma dont_inline reset
#pragma scheduling on
extern int createRecordCollection(int);
extern int fn_8024DAE0(int, int, int, int, int);
#pragma push
#pragma cplusplus on
extern "C" int runPlayerSetupMenu(int unused, int slotA, int slotB) {
    struct Object { virtual void destroy(int); };
    /* Single-player setup screen: build the selectable car collection
     * (createRecordCollection(1)), run the setup-menu state machine
     * fn_8024DAE0 with the caller's two selection slots and the collection,
     * release the collection, and return the menu's result. */
    Object *collection = (Object *)createRecordCollection(1);
    int result = fn_8024DAE0(slotA, slotB, 0, (int)collection, 0);
    if (collection != 0) {
        collection->destroy(1);
    }
    return result;
}
#pragma pop
/* Deleting-destructor helper: free obj via the pool allocator when it is non-null and deleteIt is set, then return it. */ int safeDeleteObject4(int obj, int deleteIt) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (obj != 0 && deleteIt > 0) fn_80128668();
    return obj;
}

extern u8 lbl_8055F291;
#pragma opt_propagation off
/* Runs the single-player contest/event selection screen for player 0 (re-reading the bound driver each pass) and executes the chosen event with MSingle_DoEvent, then resets the player's driver slot. */ void runSingleEventSelection(void) {
    /* Run the single-player menu/event selection loop for player 0 and execute the chosen event. */
    s32 resultBuffer[0x2C];
    s32 driverId;
    s32 vehicleParam;
    s32 trackParam;
    s32 cupIndex;
    s32 eventIndex;
    s32 mirrorMode;
    u8 resetFlag;
    setBaseEntryCount(1);
    initLeagueEntry(getInputNibble(), 0);
    driverId = *(s32 *)((u8 *)getCarDef(0) + 4);
    vehicleParam = *(s32 *)((u8 *)getVehicleByIndex(*(s32 *)((u8 *)getCarDef(0) + 0x4C)) + 4);
    trackParam = *(s32 *)((u8 *)getCarDef(0) + 0x50);
    cupIndex = 0;
    eventIndex = 0;
    mirrorMode = 0;
    while (runEventSelectionMenuNoFilter((s32)&cupIndex, (s32)&eventIndex, (s32)&mirrorMode) != 0) {
        if (((int (*)(s32 *, s32 *, s32 *, s32))runPlayerSetupMenu)(&driverId, &vehicleParam, &trackParam, 0) != 0) {
            resetFlag = lbl_8055F291;
            getCurrentIdentSlot();
            setIdentSlotName(getIdentSlotName(), 0);
            applyDriverSelection(0, driverId, vehicleParam, trackParam);
            MSingle_DoEvent(cupIndex, eventIndex, (s32)resultBuffer, mirrorMode, resetFlag);
            resetDriverSlot(0);
        }
    }
}
#pragma opt_propagation reset
extern int getPlayerEntryCount(void);
/* Call resetDriverSlot for each index from 0 up to (but not including) getPlayerEntryCount(), then call setBaseEntryCount(1). */
/* After the truck-selection flow: reset every base-table driver slot (resetDriverSlot 0..getPlayerEntryCount()-1) and shrink the base table back to 1 entry. */ void resetAllDriverSlots(void) {
    int index = 0;
    goto check;
body:
    resetDriverSlot(index);
    index++;
check:
    if (index < getPlayerEntryCount()) goto body;
    setBaseEntryCount(1);
}

#pragma dont_inline on
/* Run the truck-selection flow for mode 0x130: reload mode resources, reset MRoll, then the multiplayer event loop or a polling loop until selection completes. */ void runTruckSelectionMode(int unused, int runMultiplayerLoop) {
    /* Run the truck-selection flow, then either the multiplayer event loop or a polling loop until selection completes. */
    unloadModeResources();
    loadModeResourcesThunk(0x130);
    MRoll_Reset();
    if (runMultiplayerLoop != 0) {
        runMultiplayerEventLoop();
    } else {
        while (MRoll_SelectTrucks(runMultiplayerLoop) != 1) {
            MSingle_RefreshDrivers();
            truckSelectionPollNoop();
        }
    }
    resetAllDriverSlots();
    unloadModeResources();
    loadArcadeResources();
}
#pragma dont_inline reset

#pragma scheduling off
/* Launch head-to-head (two-player versus) mode: run the truck-selection flow with the multiplayer event loop, tagged "GameDoHeadToHead". */ void launchHeadToHeadMode(void) {
    extern const char headToHeadModeName[];
    /* Launch head-to-head (two-player versus) mode: run the truck-selection
     * flow with the multiplayer event loop, tagged with the "GameDoHeadToHead"
     * mode name. */
    runTruckSelectionMode((int)headToHeadModeName, 1);
}
#pragma scheduling reset
extern void *getContestSlotEntry(void);
extern void *getEveRecord(s32);
extern s32 *getEventContestEntry(s32, s32);
extern void runTruckSelectionMode(int, int);
#pragma dont_inline on
/* Run the context/frame sequence with the given context id, index and parameter,
 * leaving the two extra options of MSingle_DoEvent at their zero defaults. */
/* Run MSingle_DoEvent with the given context id, index and parameter, defaults for the two extra options (0, 0). */ void MSingle_DoEventDefault(s32 contextId, s32 index, s32 param) {
    MSingle_DoEvent(contextId, index, param, 0, 0);
}
#pragma dont_inline reset

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Find the contest entry whose event id matches eventId (scanning the event's
 * contest slots downward from the count at +0x70) and run that event, leaving
 * the result in resultBuffer; index -1 (the event default) if none matches. */
void MSingle_DoEventForTarget(s32 eventId, s32 resultBuffer) {
    s32 contextId;
    s32 foundIndex;
    s32 index;

    contextId = *(s32 *)((u8 *)getContestSlotEntry() + 4);
    foundIndex = -1;
    index = *(s32 *)((u8 *)getEveRecord(contextId) + 0x70);
    goto check;
body:
    if (eventId == *getEventContestEntry(contextId, index)) {
        foundIndex = index;
    }
check:
    if (index-- > 0) {
        goto body;
    }
    MSingle_DoEventDefault(contextId, foundIndex, resultBuffer);
}
#pragma scheduling on
#pragma use_lmw_stmw reset
/* Forwards a packed contest event Args block to MSingle_DoEvent with resetFlag 0. */ void MSingle_DoEventFromArgs(void *eventArgs) {
    /* Unpack a debug-command Args block (list, found at +4, arg2 at +8, arg0 at +0xC) and forward it to the command runner. */
    MSingle_DoEvent(*(s32 *)((u8 *)eventArgs + 0),
                *(s32 *)((u8 *)eventArgs + 4),
                *(s32 *)((u8 *)eventArgs + 0xC),
                *(s32 *)((u8 *)eventArgs + 8), 0);
}

/* lbl_8055BB30: how many players the debug console asked the next race to run
 * with (debugSetPlayerCount rejects 0 and anything past 4).  A negative count gives
 * every player its own index instead of the currently selected player. */
#define player_count lbl_8055BB30
/* Debug_SetPlayerCount: the debug console's player-count command.  The command
 * text its caller hands over is parsed with atoi() and kept for gameDoEvent to
 * run the next race with; 0 players or more than 4 of them (in absolute value,
 * a negative count being the "one index per player" form) is reported -- and
 * stays set all the same. */
/* Debug console command: parse and set the player count. */ void debugSetPlayerCount(const char *countText) {
    s32 playerCount = atoi(countText);
    player_count = playerCount;
    if (playerCount == 0 || (((playerCount >> 31) ^ playerCount) - (playerCount >> 31)) > 4) {
        Abend_Panic(lbl_80341354, playerCount);
    }
}

extern void initContestRef(void *, s32);
extern u32 sTrackElementName; /* the string "track": the table element a contest's track is read from */

/* One event (a cup) of the event table at eveRecordTable, 0x84 bytes each;
 * fillEveRecord fills a record from the event's parameter table object.  Only
 * the fields this unit reads are named. */
struct EventRecord {
    s32 index;        /* +0x00: its index in the table */
    s32 league;       /* +0x04: the table's "league" element */
    char track[0x20]; /* +0x08: the table's "track" element */
    char name[0x40];  /* +0x28: "name2", or "name" when the table has none */
    u8 unk_68[0x18];
    void *table;      /* +0x80: the event's parameter table object */
};

/* One contest (a course of an event) of the table at contestEntryTable, 0x28 bytes
 * each, count contestEntryCount; fillEveRecord appends one per contest of an event. */
struct ContestEntry {
    s32 index;    /* +0x00: its index in the table */
    s32 eventId;  /* +0x04: the event the contest belongs to */
    s32 type;     /* +0x08: contest type word; getRaceEventDisplayName turns it into a name */
    s32 unk_0C[5];
    void *table;  /* +0x20: the contest's parameter table object */
    s32 inUse;    /* +0x24: the entry holds a contest */
};

#pragma cplusplus on
/* Copy this contest's (or its event's) track name into the setup buffer and record which contest it is. */
void setupContestTrack(void *setup, s32 eventId, s32 contestIdx) {
    /* A contest's parameter table object (ContestEntry+0x20): slot 0xC asks
     * whether the table holds an element, slot 0x14 reads one as a string. */
    struct TableObject {
        virtual void f0();
        virtual s32 hasElement(const char *elementName);
        virtual void f2();
        virtual const char *getString(const char *elementName);
    };
    struct EventRecord *event = (struct EventRecord *)getEveRecord(eventId);
    struct ContestEntry *contest = (struct ContestEntry *)getEventContestEntry(eventId, contestIdx);
    const char *trackName;
    s32 count;
    char *dest;

    /* The contest's own "track" element when its table has one, otherwise the
     * track its event was defined with. */
    if (((struct TableObject *)contest->table)->hasElement((const char *)&sTrackElementName) != 0) {
        trackName = ((struct TableObject *)contest->table)->getString((const char *)&sTrackElementName);
        count = 0x20;
        dest = (char *)setup;
        while ((s8)(*dest++ = *trackName++) != 0) {
            if (--count <= 0) {
                dest[-1] = 0;
                break;
            }
        }
    } else {
        trackName = event->track;
        count = 0x20;
        dest = (char *)setup;
        while ((s8)(*dest++ = *trackName++) != 0) {
            if (--count <= 0) {
                dest[-1] = 0;
                break;
            }
        }
    }
    /* which contest of which event this setup was built for */
    initContestRef((char *)setup + 0x3e4, contest->index);
}
#pragma cplusplus reset

/* No-op virtual slot +0x8 of the race-result callback vtable lbl_803413A8
 * (installed by MSingle_RunEventFrame): this callback does nothing. */
/* Empty placeholder callback in the event-result UI code; returns immediately. */ void MSingle_EventResultNoopSlot(void) {}

/* Copies a source record (three s32 header fields, three bytes, and a 0xA0-byte tail)
 * into a destination record that has a 4-byte leading pad, field-by-field so the
 * compiler emits the same bytewise tail copy as the original. */
/* Copy a frame-result record (header words, bytes, 0xA0 tail) from src into dst field-by-field so the compiler emits the target's counted tail copy. */ void copyEventResultRecord(Dst8023C210 *dst, Src8023C210 *src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    dst->e = src->e;
    dst->f = src->f;
    dst->t = src->t;
}

/* Intentionally empty placeholder callback: does nothing and returns immediately. */
/* Empty placeholder callback in the event-result UI code; returns immediately. */ void noopEventCallbackSlot(void) {}
#pragma cplusplus on
extern "C" s32 getRaceEventDisplayName(s32);
extern "C" s32 setPlayerDriverSlot(s32, s32);
extern "C" u32 lbl_8055BB34;
extern const char lbl_8034137C[]; /* "GameDoEve: eve [%s] contest [%s] at %s" */

/* lbl_8055BB34: the .sdata string "name", the parameter-table element a
 * contest's own name is read from. */
#define contest_name_key lbl_8055BB34
extern "C" void gameDoEvent(s32 eventId, s32 contestIdx) {
    /* Runs one event contest ("GameDoEvent"): log which event, contest and track
     * this (event, contest) pair picked, then run it with as many players as the
     * debug console asked for (player_count, |value|): every player channel is set
     * up first and released again once the race ends. */
    struct ParamTable {
        virtual void f0();
        virtual s32 hasElement(const char *elementName);
        virtual void f2();
        virtual const char *getString(const char *elementName);
        virtual const char *getName(const char *elementName, const char *fallback);
    };
    struct EventRecord *event;
    struct ContestEntry *contest;
    const char *typeName;
    s32 players;
    s32 sign;
    s32 channelCount;
    const char *contestName;

    event = (struct EventRecord *)getEveRecord(eventId);
    contest = (struct ContestEntry *)getEventContestEntry(eventId, contestIdx);
    typeName = (const char *)getRaceEventDisplayName(contest->type);
    contestName = ((struct ParamTable *)contest->table)->getName((const char *)&contest_name_key, typeName);
    Abend_Log(lbl_8034137C, event->name, contestName, event->track);
    players = player_count;
    sign = players >> 31;
    channelCount = (sign ^ players) - sign;
    setBaseEntryCount(channelCount);
    {
        s32 i;
        for (i = 0; i < channelCount; i++) {
            if (player_count >= 0) {
                initLeagueEntry(getInputNibble(), i);
            } else {
                initLeagueEntry(i, i);
            }
            setPlayerDriverSlot(*(s32 *)((u8 *)getCarDef(i) + 4), i);
        }
    }
    MSingle_DoEventDefault(eventId, contestIdx, 0);
    {
        s32 i;
        for (i = 0; i < channelCount; i++) {
            resetDriverSlot(i);
        }
    }
}
#pragma cplusplus reset
