/*
 * Bootstrap/menu initialization cluster.
 *
 * This is intentionally source-coverage-first code. The functions are bounded
 * and reviewed, but most names are still placeholder `fn_XXXXXXXX` aliases and
 * several differences are FUZZY source-shape/scheduling issues. Treat this TU as
 * a NonMatching review/promote-later cluster unless a dedicated promotion pass
 * proves section ownership and preserves the final DOL hash.
 */

#include <revolution/OS.h>
#include <extras.h>
#include <string.h>

/* Readable aliases for the placeholder symbols below. rename_symbol cannot rename these
   emitted symbols because stray game_menu_init.o artifacts break this unit's build, so
   these macros keep the file readable while the emitted symbols stay unchanged. */
#define resolveMenuEntry ResolveMenuSelectionByName
#define selectionString lbl_8034EC58
#define menuActiveFlag s_optionFlags
#define menuLogStrings lbl_802FAEA0

extern void KERNEL_ReadStartupCalendar(void* out);
extern void seedRngSlot(int, u32, u32);
extern int  randomInt(int, int);
extern int  resourceExists(const char* fmt);
extern void getLocaleNameForCurrentLanguage(void);
extern void queueResourceSetTocLoad(void);
extern void releaseResourceSet(void);
extern int  ResolveMenuSelectionByName(const char*);
extern int  sprintf(char*, const char*, ...);
extern void parseBootOptions(void);
extern int  fn_80028F94(char*, const char*, int);
extern void beginFrameHook(void);
extern void initRandomAndResources(void);
extern void Abend_Log(const char*, void (*)(void), ...);
extern const char sAppMainLogFormat[];
extern const char sLogosPssName[];
extern const u32 sSizeTextureNameTable[10];
extern int  isGxTestOptionSet(void);
extern int  isModelTestOptionSet(void);
extern int  isPaHintOptionSet(void);
extern int  isDirectToTrackOptionSet(void);
extern void runMenuLoopFrame(void);
extern void fn_8024BE04(void);
extern void runGxTestMode(void);
extern void shutdownRandomAndResources(void);
extern void endFrameHook(void);
extern void ProbeEventMenus(void) DECOMP_DONT_INLINE;
extern void AppMain(void);
extern void InitGameMenuSubsystems(void);
extern void ShutdownGameMenuSubsystems(void);

extern void stopMusic(void);
extern void roadSoundStartupStub(void);
extern void roadSoundTeardownStub(void);
extern void shutdownMusicManager(void);
extern void initSoundSystem(void);

extern void shutdownUiCompletely(void);
extern void initUiSubsystemMode1(void);
extern void TrackMusic_initBuffer(void);

extern void noopGameMenuInitHook(void);
extern void noopSceneCallbackInitHook(void);
extern void menuShutdownEmptyHook(void);
extern void initUIRenderer(void);
extern void shutdownUIRenderer(void);
extern void loadArtSetRecords(void);
extern void shutdownArtSetRecords(void);
extern void KERNEL_GetTimeMs(void);
extern void ClearKeyHistory(void);
extern void memCardPreReadHook(void);
extern void nandSaveNoopHook(void*);
extern void ignoreMenuHandlerRegistrationNoop(void*);
extern void ignoreSaveConfirmCallbackNoop(void*);
extern void ignoreNandSaveCallbackNoop(void*);
extern void nandSaveNoopHook2(void*);
extern void ignoreMenuHandlerRegistrationNoop2(void*);
extern void nandSaveNoopHook3(void*);
extern void ignoreNandSaveCallbackNoop2(void*);
extern void startMemoryUiFlow(void);
extern void startTimedAction(void);
extern void fn_8023F0E8(void);
extern void fn_8023F4B8(void);
extern void fn_8023F694(void);
extern void fn_8023EEF8(void);
extern void fn_8023F2C4(void);
extern void fn_8023ED30(void);
extern void InitMenuSelectionState(void);
extern void PrepareMenuSelectionLookup(void);
extern void gameDoEvent(int, int);
extern void WaitForNamedResource(void*);
extern void PumpSystemTasks(void);
extern void clearModeExitRequest(void);

extern void initializeLocaleFormat(void);
extern void shutdownLocaleData(void);
extern void optionsInit(void);
extern void shutdownOptionsTable(void);
extern void buildLeagueTables(void);
extern void shutdownLeagueTables(void);
extern void zoneMasterInitStub(void);
extern void zoneMasterTeardownStub(void);
extern void noopBootStepStub(void);
extern void raceResultsTeardownStub(void);
extern void initWhiteTextureAndSphereModel(void);
extern void releaseWhiteTextureAndSphereModel(void);
extern void installNandSaveInterface(void);
extern void shutdownNandSaveInterface(void);
extern void InitMenuVideoMode(int);
extern void shutdownDrawAndTextureState(void);
extern void registerCareerResultsChunk(void);
extern void initRaceEventSubsystem(void);
extern void shutdownRaceEventSubsystem(void);
extern void noopMenuShutdownCallback(void);
extern void noopSceneLifecycleCallback(void);
extern void initIdentInfoSystem(void);
extern void shutdownIdentInfoSystem(void);
extern void ResetProgressMessageBlock(void);
extern void PostProgressMessage(void*, int, int, f32);
extern char lbl_802FAEA0[];
DECL_SECTION(".sdata") extern u32 s_optionFlags;

static inline void MenuLog(const char* format, const char* name) {
    Abend_Log(format, (void (*)(void))name);
}

static inline void SaveMenuFlag(int* saved) {
    *saved = s_optionFlags & 1;
    s_optionFlags |= 1;
}

static inline void RestoreMenuFlag(int* saved) {
    if (saved) {
        s_optionFlags = (s_optionFlags & ~1) | *saved;
    }
}
DECL_SECTION(".sdata") extern int lbl_80558900;
DECL_SECTION(".sdata2") extern const f32 lbl_80560100;
extern void advanceProgressMessage(void);
extern void resetProgressStateBlock(void);
extern int getEveRecordCount(void);
extern void initDriverVehicleData(void);
extern void shutdownDriverVehicleTables(void);
extern void initUnlocks(void);
extern void shutdownUnlockManager(void);
extern void registerReputationRecord(void);
extern void shutdownGameReputation(void);
extern void enableStatSystem(void);
extern void shutdownStatSystem(void);
extern void initAchievementsSubsystem(void);
extern void shutdownAchievementSystem(void);
extern void initOverlayConfig(void);
extern void shutdownTipsOverlay(void);

extern u32 localeEntryId;
extern u32 sLocaleEntryTable[];
extern char lbl_8034EC58[];
extern const char interludeOptionName[];
DECL_SECTION(".sdata") extern const char resPathPrefix[];
extern u8 interludeModeFlag;
extern const char kDirectToTrackMenuName[];
extern const char kEventMenuNameFormat[];
extern u32 sMenuSelectionBlock[];
extern u32 sGameMenuDtorRecord;
extern u8 sGameMenuDefaultFlagA[4];
extern u8 sGameMenuDefaultFlagB[4];
extern void fn_8000D838(u32*);

extern u8* getEveRecord(int);
extern u8* getEventContestEntry(int, int);
extern int fn_8002B130(const char*, const char*);
extern int findContestEntryByName(int* eventIndex, int* subIndex, const char* name);
DECL_SECTION(".sdata") extern const char kNameMemberKey[];
DECL_SECTION(".sdata") extern u32 lbl_80558920[];

typedef struct GameVirtualObject GameVirtualObject;

typedef struct GameVirtualTable {
    void* reserved[3];
    int (*isReady)(GameVirtualObject*);
    void* reserved10;
    u32 (*getValue)(GameVirtualObject*, u32);
    const char* (*getName)(GameVirtualObject*, const char*, u32*);
} GameVirtualTable;

struct GameVirtualObject {
    GameVirtualTable* vtable;
};

#pragma scheduling invalid_target
/* Seed RNG slot 6 from the startup calendar's date/time halfwords, then draw a random index and probe the size-texture names (the existence checks are stubs that always miss). */ void seedRngFromStartupCalendar(void) DECOMP_DONT_INLINE {
    struct NameTable { const char* names[10]; };
    struct { u32 date[6]; struct NameTable table; } calendar;
    int randomIndex;
    u32 halfwordC, halfwordD, halfwordB, halfwordA, scaledA, scaledC, scaledB;

    calendar.table = *(const struct NameTable*)sSizeTextureNameTable;
    KERNEL_ReadStartupCalendar(&calendar);

    halfwordA = *(u16*)((u8*)&calendar.date[1]);
    halfwordB = *(u16*)((u8*)&calendar.date[2]);
    halfwordC = *(u16*)((u8*)&calendar.date[1] + 2);
    halfwordD = *(u16*)((u8*)&calendar.date[2] + 2);

    scaledA = halfwordA * 43200;
    scaledC = halfwordC * 3600;
    scaledB = halfwordB * 60;

    seedRngSlot(6, (halfwordD ^ scaledC) & (halfwordB << 8), (scaledB ^ scaledA) & (halfwordD << 8));

    randomIndex = randomInt(6, 10);
    if (resourceExists(sLogosPssName) != 0) {
        resourceExists(calendar.table.names[randomIndex]);
    }
}
#pragma scheduling on
/* Handle one init-table entry: when it matches the special winky id, run the per-language init. */
/* Handles one init-table entry: when it matches the locale entry id, runs the per-language init. */ void handleInitTableLocaleEntry(u32 entryId) DECOMP_DONT_INLINE {
    if (entryId == localeEntryId) {
        getLocaleNameForCurrentLanguage();
    }
}

/* Queue a TOC load for every resource set named in the null-terminated startup
 * table at sLocaleEntryTable (genesis.res, common.res, race.res, uibig.res,
 * ghostcar.res, hobbyset.res, part.res, mcbanner.res), giving each entry to the
 * per-entry hook first. */
void LoadInitTableResources(void) DECOMP_DONT_INLINE {
#define sInitTable sLocaleEntryTable
#define handleStartupEntry handleInitTableLocaleEntry
    u32 *resourceName;

    for (resourceName = sInitTable; *resourceName != 0; resourceName++) {
        handleStartupEntry(*resourceName);
        queueResourceSetTocLoad();
    }

#undef handleStartupEntry
#undef sInitTable
}

/* Iterate a null-terminated table of IDs, handling each and stepping related state. */
void ReleaseInitTableResources(void) DECOMP_DONT_INLINE {
    /* During bootstrap teardown, walk the null-terminated init table, handling each entry and releasing its resource. */
#define sInitTable sLocaleEntryTable
#define HandleEntry handleInitTableLocaleEntry
#define ReleaseResource releaseResourceSet
    u32 *entry;
    for (entry = sInitTable; *entry != 0; entry++) {
        HandleEntry(*entry);
        ReleaseResource();
    }
#undef sInitTable
#undef HandleEntry
#undef ReleaseResource
}

/* Start the "Direct To Track" menu flow by resolving its name (kDirectToTrackMenuName) in the event/menu table. */ void startDirectToTrackMenu(void) DECOMP_DONT_INLINE {
    ResolveMenuSelectionByName(kDirectToTrackMenuName);
}

extern void parseBootOptions(void);
extern int fn_80028F94(char*, const char*, int);

/* Globals of scanBootArguments:
 *   interludeOptionName  .data  "interlude" - boot option name, written "-interlude" or "/interlude"
 *   resPathPrefix  .sdata "res:"      - resource-path prefix, compared for but never used
 *   interludeModeFlag  .sbss              - boot flag, set to 1 once the interlude option was given
 * parseBootOptions walks the option-name table at lbl_802FD528 (name, flag, handler) over the argument
 * string and ORs the flags of the options it finds into gBootOptionMask. */
#define INTERLUDE_OPT_LEN 9 /* strlen("interlude") */
#define RES_PATH_PREFIX_LEN 4 /* strlen("res:") */

/* Boot option scan run by main() before anything else: hands the argument string to the option-name
 * table parser, then looks through it for "-interlude"/"/interlude" and turns on the interlude-mode
 * flag when it finds one. Always returns 1, so the boot continues either way. */
/* Boot argument scan: parse the option table, then set the interlude flag when "-interlude" or "/interlude" appears; always returns 1. */ int scanBootArguments(char* args) {
    char* argPtr;

    if (args != NULL) {
        parseBootOptions(); /* option table parser; the argument string is still in r3 */
        for (argPtr = args; *argPtr != '\0'; argPtr++) {
            switch (*argPtr) {
            case '-':
            case '/':
                if (strncmp(argPtr + 1, interludeOptionName, INTERLUDE_OPT_LEN) == 0) {
                    interludeModeFlag = 1;
                } else {
                    strncmp(argPtr + 1, resPathPrefix, RES_PATH_PREFIX_LEN); /* result unused */
                }
                break;
            case ' ':
                break;
            }
        }
    }
    return 1;
}

/* Initialize the game/menu subsystems in boot order (core services, resources/UI, audio/DSP, game modules), register the scene callbacks, then finalize; paired with ShutdownGameMenuSubsystems. */ /* Initialize the game/menu subsystems in boot order (core services, resources/UI, audio/DSP, game modules), register the scene callbacks, then finalize setup; paired with ShutdownGameMenuSubsystems's shutdown. */ void InitGameMenuSubsystems(void) {
    /* Runs the main game/menu initialization sequence: core subsystems, resources/UI,
       audio/DSP, game modules, then registers scene/callback handlers and finalizes setup. */
    void* menuDataBlock = lbl_802FAEA0;
    KERNEL_GetTimeMs();
    LoadInitTableResources();
    WaitForNamedResource((char*)menuDataBlock + 0x90);
    optionsInit();
    InitMenuVideoMode(lbl_80558900);
    PumpSystemTasks();
    PumpSystemTasks();
    initSoundSystem();
    initUIRenderer();
    initializeLocaleFormat();
    installNandSaveInterface();
    memCardPreReadHook();
    ResetProgressMessageBlock();
    PostProgressMessage((char*)menuDataBlock + 0x128, 1, 1, lbl_80560100);
    PumpSystemTasks();
    WaitForNamedResource((char*)menuDataBlock + 0x9c);
    loadArtSetRecords();
    buildLeagueTables();
    initDriverVehicleData();
    advanceProgressMessage();
    PumpSystemTasks();
    advanceProgressMessage();
    PumpSystemTasks();
    initWhiteTextureAndSphereModel();
    initRaceEventSubsystem();
    initIdentInfoSystem();
    enableStatSystem();
    initAchievementsSubsystem();
    __AXDSPInitCallback();
    zoneMasterInitStub();
    registerCareerResultsChunk();
    TrackMusic_initBuffer();
    noopBootStepStub();
    registerReputationRecord();
    initUnlocks();
    noopGameMenuInitHook();
    roadSoundStartupStub();
    PumpSystemTasks();
    initOverlayConfig();
    initUiSubsystemMode1();
    nandSaveNoopHook((void*)startMemoryUiFlow);
    ignoreMenuHandlerRegistrationNoop((void*)startTimedAction);
    ignoreSaveConfirmCallbackNoop((void*)fn_8023F0E8);
    ignoreNandSaveCallbackNoop((void*)fn_8023F4B8);
    nandSaveNoopHook2((void*)fn_8023F694);
    nandSaveNoopHook3((void*)fn_8023EEF8);
    ignoreMenuHandlerRegistrationNoop2((void*)fn_8023F2C4);
    ignoreNandSaveCallbackNoop2((void*)fn_8023ED30);
    noopSceneCallbackInitHook();
    PumpSystemTasks();
    ClearKeyHistory();
    seedRngFromStartupCalendar();
}

#pragma scheduling invalid_target
int resolveMenuEntry(const char *menuName)
{
    char *logBase = menuLogStrings;
    int resolved;
    int savedMenuActiveFlag;
    int entryIndex;
    int eventIndex;
    char selectionPrefix;
    /* Resolve a menu selection string by contest ('$'/'@'), track name, or menu name, then launch the matched entry. */
    clearModeExitRequest();
    InitMenuSelectionState();
    PrepareMenuSelectionLookup();
    SaveMenuFlag(&savedMenuActiveFlag);
    entryIndex = 0;
    eventIndex = getEveRecordCount();
    selectionPrefix = selectionString[0];
    if (selectionPrefix == '$' || selectionPrefix == '@') {
        resolved = findContestEntryByName(&eventIndex, &entryIndex, selectionString + 1);
        if (!resolved) MenuLog(logBase + 0x150, selectionString + 1);
    } else if (selectionPrefix != '\0') {
        resolved = findEventByTrackName(&eventIndex, &entryIndex, selectionString);
        if (!resolved) MenuLog(logBase + 0x180, selectionString);
    } else {
        resolved = findEventByName(&eventIndex, &entryIndex, menuName);
        if (!resolved) MenuLog(logBase + 0x1b0, menuName);
    }
    if (resolved) {
        startMusic();
        gameDoEvent(eventIndex, entryIndex);
    } else if (selectionString[0] != '\0') {
        MenuLog(logBase + 0x1dc, selectionString);
    } else {
        MenuLog(logBase + 0x1f0, menuName);
    }
    RestoreMenuFlag(&savedMenuActiveFlag);
    return 0;
}
/* Shuts down all game/menu subsystems in order during bootstrap teardown: music, scene-callback
   hooks, UI, stats/ident info, achievements, race/league tables, locale, save interface, and
   finally the boot init-table resources. Pairs with InitGameMenuSubsystems. */
void ShutdownGameMenuSubsystems(void) {
    stopMusic();
    /* Scene-callback de-registration hooks (registered with callbacks in InitGameMenuSubsystems);
       these are empty no-ops in this build. */
    ignoreMenuHandlerRegistrationNoop2(0);
    nandSaveNoopHook3(0);
    ignoreNandSaveCallbackNoop(0);
    ignoreSaveConfirmCallbackNoop(0);
    nandSaveNoopHook(0);
    shutdownUiCompletely();
    shutdownTipsOverlay();
    roadSoundTeardownStub();
    menuShutdownEmptyHook(); /* Empty teardown hook paired with init noopGameMenuInitHook */
    shutdownUnlockManager();
    shutdownGameReputation(); /* Game Reputation shutdown: nothing to release (see registerReputationRecord) */
    raceResultsTeardownStub();
    zoneMasterTeardownStub();
    noopMenuShutdownCallback(); /* Empty callback in the scene/menu shutdown chain */
    shutdownAchievementSystem();
    shutdownStatSystem();
    shutdownIdentInfoSystem();
    shutdownRaceEventSubsystem();
    releaseWhiteTextureAndSphereModel();
    shutdownDriverVehicleTables();
    shutdownLeagueTables();
    shutdownArtSetRecords();
    resetProgressStateBlock();
    shutdownLocaleData();
    shutdownNandSaveInterface();
    shutdownUIRenderer();
    shutdownMusicManager();
    shutdownDrawAndTextureState();
    shutdownOptionsTable();
    ReleaseInitTableResources();
    noopSceneLifecycleCallback(); /* Empty callback paired with static-destructor registration */
}

/* Application entry point and main loop: bring up the frame hook, the random/resource
   subsystems and the game/menu subsystems, log the entry, then dispatch to the mode chosen
   by the command-line test flags (GX test, model test, PA event menus, direct-to-track), or
   otherwise run the menu loop. Afterwards shut the menu and resource subsystems down. */
void AppMain(void) {
    beginFrameHook();
    initRandomAndResources();
    InitGameMenuSubsystems();
    Abend_Log(sAppMainLogFormat, AppMain);
    if (isGxTestOptionSet() != 0) {
        runGxTestMode();
    } else if (isModelTestOptionSet() != 0) {
        fn_8024BE04();
    } else if (isPaHintOptionSet() != 0) {
        ProbeEventMenus();
    } else if (isDirectToTrackOptionSet() != 0) {
        startDirectToTrackMenu();
    } else {
        runMenuLoopFrame();
    }
    ShutdownGameMenuSubsystems();
    shutdownRandomAndResources();
    endFrameHook();
}

/* Copy a name into the 32-byte global selection string, truncating with a NUL if the source fills the buffer so the result is always terminated. */ /* Copy a name into the 32-byte global selection string, truncating with a NUL if the source fills the buffer so the result is always terminated. */ void setSelectionString(const char* name) {
    int remaining = 0x20;
    volatile char* destination = (volatile char*)&lbl_8034EC58;

    while ((*destination++ = *name++) != '\0') {
        if (--remaining > 0) {
            continue;
        }
        destination[-1] = '\0';
        return;
    }
}

#pragma cplusplus on
extern "C" u32 getVirtualValue(GameVirtualObject* object, u32 argument, u32 fallback) {
    /* Return the virtual object's value for argument when it reports ready, else the fallback. */
    struct VirtualObject {
        virtual s32 reserved0();
        virtual s32 isReady();
        virtual s32 reserved2();
        virtual u32 getValue(u32);
    };
    u32 result;
    if (((VirtualObject*)object)->isReady()) {
        result = ((VirtualObject*)object)->getValue(argument);
    } else {
        result = fallback;
    }
    return result;
}
#pragma cplusplus reset
/* Unit .ctors initializer, same shape as initRaceStateDefaults: chains this
   unit's destructor record (sGameMenuDtorRecord) onto the global dtor list via
   fn_8000D838, stores localeEntryId at sLocaleEntryTable[1], clears the
   sMenuSelectionBlock header (word 1 = 0x7B; the 32-byte selection string
   setSelectionString writes lives at +0x18) and writes the 0xFFFF0000 /
   0x7F000000 defaults into sGameMenuDefaultFlagA / sGameMenuDefaultFlagB (no other C code
   references those two words). Readability claim 47b477f0c965f7285ab0ebf4:
   names/comments done via rename_symbol; the readable flag needs
   make_readable/polish_function, still broken ("missing target_function"). */
void initGameMenuDefaults(void) {
    fn_8000D838(&sGameMenuDtorRecord);
    *(u32 *)&sGameMenuDefaultFlagA = 0xFFFF0000; sMenuSelectionBlock[1] = 0x7B; sMenuSelectionBlock[0] = 0; sLocaleEntryTable[1] = localeEntryId;
    sMenuSelectionBlock[3] = sMenuSelectionBlock[2] = 0;
    sMenuSelectionBlock[4] = 0;
    *(u32 *)&sGameMenuDefaultFlagB = 0x7F000000;
}
/* .ctors gap (pre-existing): the original has 1 item in this unit's .ctors
   range 0x802ED064-0x802ED068 but its value is not a pointer to
   initGameMenuDefaults (file_status marks a direct entry "only yours"), so the
   slot stays unfilled until the original's value is recovered. */

#pragma push
#pragma use_lmw_stmw off
/* Look up the race event whose track name matches `trackName` case-insensitively:
 * scan every event record of the event table and, on a match, write its index and
 * contest 0 to the outputs and return 1; return 0 when no event matches. */
int findEventByTrackName(int* eventIndex, int* subIndex, const char* trackName) {
    /* One event (a cup) of the event table, 0x88 bytes each; only the fields this
       lookup reads are named. */
    struct EventRecord {
        int index;        /* +0x00: its index in the table */
        int league;       /* +0x04: the table's "league" element */
        char track[0x20]; /* +0x08: the table's "track" element, a NUL-terminated name */
    };
    int found = 0;
    int eventId;

    for (eventId = 0; eventId < getEveRecordCount(); eventId++) {
        struct EventRecord *event = (struct EventRecord *)getEveRecord(eventId);
        if (stricmp(trackName, event->track) == 0) {
            *eventIndex = eventId;
            *subIndex = 0;
            found = 1;
            break;
        }
    }
    return found;
}

#pragma pop

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw off
extern "C" int findContestEntryByName(int* eventIndex, int* subIndex, const char* name) {
    /* The contestant object stored at +0x20 of a contest entry; two hidden vtable
       slots precede the four unknown hooks, and slot 6 (byte 0x18) fetches a
       member's string value by key. */
    class ContestantObj {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual const char* getName(const char*, u32*);
    };
    int found = 0;
    int eventId;
    /* Look up a contest entry by its contestant's name (case-insensitive): scan every registered event's entries and, on a match, write the event and entry indices to the outputs and return 1; return 0 if none match. */
    for (eventId = 0; eventId < getEveRecordCount(); eventId++) {
        u8* eventRecord = getEveRecord(eventId);
        int entryIndex;
        for (entryIndex = 0; entryIndex < *(int*)(eventRecord + 0x70); entryIndex++) {
            u8* contestEntry = getEventContestEntry(eventId, entryIndex);
            ContestantObj* contestant = *(ContestantObj**)(contestEntry + 0x20);
            const char* contestantName = contestant->getName(kNameMemberKey, lbl_80558920);
            if (stricmp(contestantName, name) == 0) {
                *eventIndex = eventId;
                *subIndex = entryIndex;
                found = 1;
                break;
            }
        }
        if (found != 0) {
            break;
        }
    }
    return found;
}
#pragma cplusplus off
#pragma pop

#pragma push
#pragma use_lmw_stmw off
/* Look up an event/menu entry by name: scan the registered event records (menu name at +0x28)
   case-insensitively, store the matched event index and sub-index 0, and return whether a
   match was found. */
int findEventByName(int* eventIndex, int* subIndex, const char* name) {
    /* One event record of the event table; only the fields this lookup reads are named. */
    struct EventRecord {
        int index;        /* +0x00: its index in the table */
        int league;       /* +0x04: the table's "league" element */
        char track[0x20]; /* +0x08: the event's track name */
        char name[0x5C];  /* +0x28: the event's menu name, matched case-insensitively */
    };
    int found = 0;
    int eventId;

    for (eventId = 0; eventId < getEveRecordCount(); eventId++) {
        struct EventRecord *event = (struct EventRecord *)getEveRecord(eventId);
        if (stricmp(event->name, name) == 0) {
            *eventIndex = eventId;
            *subIndex = 0;
            found = 1;
            break;
        }
    }
    return found;
}

#pragma pop

/* Main-loop test hook: build successive PA_Eve%d event-menu names and resolve each until one is not found. */ /* Main-loop test hook: build successive "PA_Eve%d" event-menu names and resolve each until one is not found. */ void ProbeEventMenus(void) DECOMP_DONT_INLINE {
    char menuName[64];
    int index = 0;
    while (1) {
        sprintf(menuName, kEventMenuNameFormat, index);
        if (ResolveMenuSelectionByName(menuName) == 0) {
            return;
        }
        index++;
    }
}
