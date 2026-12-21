// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sSelectedLeague;         /* index of the selected AI league, or -1 for none */
extern void *sLeagueTable[4];      /* per-league data blocks (Dirt, Modified, Truck, Cup) */
extern int sContextLeagueMap[4];        /* context -> league map, 4 means "not assigned" */
extern unsigned char sLeagueTablesBuilt; /* set once the league tables have been built */
extern int leagueNameCup;           /* "Cup" */
extern int leagueNameTruck;           /* "Truck" */
extern int leagueNameDirt;           /* "Dirt" */
extern char leagueNameModified[];        /* "Modified" */
extern char sLeagueNotSetMsg[];        /* "AIDriver: league not set!" */
extern char badLeaguePanicMsg[];        /* "driver: bad league %d" */
extern void fn_80128668(void*);    /* free */
extern void Abend_Panic(const char *, ...); /* debug/log print */
extern int getRecordEntryCount(void);
void initLeagueEntry(int, int);
extern void *getValueFile(void *);       /* load a .val file */
extern void releaseValueFile(void *);        /* close a .val file */
extern int sprintf(char *, const char *, ...);
extern int stricmp(const char *, const char *);
extern char sValPathFormat, sInfoEntryName, sCarWidthKey, sCarLengthKey; /* val path / "Info" / "car_wid" / "car_len" */
__declspec(section ".sdata") extern char sLeagueHeapName[]; /* heap name "league" */
extern void *operatorNew(int, const char *); /* allocate from a named heap */
extern void *memset(void *, int, unsigned long);
extern char *strcpy(char *, const char *);
#pragma push
#pragma scheduling invalid_target
/* Returns the league-name string for a driver's league id (0 Dirt, 1 Modified,
 * 2 Truck, 3 Cup); an unknown id raises a fatal "bad league" panic. */
char *leagueNameForId(int league) {
    int badLeague;
    switch (league) {
        case 3:
            return (char *)&leagueNameCup;
        case 1:
            return leagueNameModified;
        case 2:
            return (char *)&leagueNameTruck;
        case 0:
            return (char *)&leagueNameDirt;
        default:
            badLeague = league;
            Abend_Panic(badLeaguePanicMsg, badLeague);
            return (char *)0;
    }
}
#pragma pop

#pragma push
#pragma scheduling invalid_target
/* Returns the data for the currently selected AI driver league, warning if none is set. */
/* Return the data block for the selected AI league, panicking with sLeagueNotSetMsg if none is set. */ int getCurrentLeagueData(void) {
    if ((int)sSelectedLeague == -1) {
        Abend_Panic(sLeagueNotSetMsg);
    }
    return (int)sLeagueTable[(int)sSelectedLeague];
}
#pragma pop
#pragma inline_depth(0)
#pragma scheduling invalid_target
#pragma cplusplus on
/* Reads the current league's "Info" entry from "<name>.val" and stores its "car_wid"/"car_len" floats in the league data block. */ extern "C" void loadLeagueCarInfo(void) {
    /* Load "car_wid"/"car_len" for the current league's "Info" entry from "<name>.val". */
    struct ValList { virtual void v0(); virtual void *get(int); };
    struct ValItem {
        virtual const char *getName();
        virtual void f1(); virtual void f2(); virtual void f3();
        virtual void f4(); virtual void f5(); virtual void f6();
        virtual float getF(const char *);
    };
    char valPath[0x100];
    char *leagueData = (char *)getCurrentLeagueData();
    void *valFile;
    int index;
    void *item;
    const char *itemName;
    sprintf(valPath, (const char *)(void *)&sValPathFormat, leagueData + 8);
    valFile = getValueFile(valPath);
    index = 0;
    for (;;) {
        item = ((ValList *)valFile)->get(index++);
        if (item == 0)
            break;
        itemName = ((ValItem *)item)->getName();
        if (stricmp(itemName, (const char *)(void *)&sInfoEntryName) == 0) {
            *(float *)leagueData = ((ValItem *)item)->getF((const char *)(void *)&sCarWidthKey);
            *(float *)(leagueData + 4) = ((ValItem *)item)->getF((const char *)(void *)&sCarLengthKey);
        }
    }
    releaseValueFile(valFile);
}
#pragma cplusplus reset
#pragma scheduling on
/* Set the currently selected AI driver league index (0 Dirt, 1 Modified,
   2 Truck, 3 Cup; -1 for none). */
/* Set the currently selected AI driver league index (0 Dirt, 1 Modified, 2 Truck, 3 Cup; -1 for none). */ void setSelectedLeague(void* leagueIndex) {
    sSelectedLeague = leagueIndex;
}

/* Clear the selected AI league: set the current-league index to -1 (none). */
#define s_currentLeague sSelectedLeague
/* Mark no AI league as selected (-1), so callers fall back to the default. */
void clearSelectedLeague(void) {
    s_currentLeague = (void*)-1;
}
#undef s_currentLeague

#pragma use_lmw_stmw off
/* Build the AI driver's four league entries: allocate one block per league
 * (Dirt, Modified, Truck, Cup) under the heap name "league", store the name
 * that loadLeagueCarInfo opens as "<name>.val", and read that file's Info entry
 * (car_wid/car_len) into it.  Marks the table built (sLeagueTablesBuilt), leaves no
 * league selected and no context assigned to one; shutdownLeagueTables frees it again. */
void buildLeagueTables(void) {
    // One entry of the league table, as allocated here.
    typedef struct League {
        float carWidth;   // at 0x00  "car_wid" of the league's Info entry
        float carLength;  // at 0x04  "car_len" of the same entry
        char name[0x20];  // at 0x08  league name, also its "<name>.val" file
    } League;
    League **slot = (League **)sLeagueTable;
    int league = 0;
    sLeagueTablesBuilt = 1;
    sSelectedLeague = (void *)-1;  // no league selected
    do {
        *slot = operatorNew(sizeof(League), sLeagueHeapName);  // "league"
        memset(*slot, 0, sizeof(League));
        // leagueNameForId: 0 Dirt, 1 Modified, 2 Truck, 3 Cup
        strcpy((char *)*slot + 8, leagueNameForId(league));
        setSelectedLeague((void *)league);  // make it the current league
        getCurrentLeagueData();                // warns "league not set" if none
        sContextLeagueMap[0] = 4;          // 4 = no league for that context yet
        sContextLeagueMap[1] = 4;
        sContextLeagueMap[2] = 4;
        sContextLeagueMap[3] = 4;
        loadLeagueCarInfo();  // read "<name>.val" into the current league
        clearSelectedLeague();  // and select no league again
        league++;
        slot++;
    } while (league < 4);
    setSelectedLeague((void *)0);  // Dirt is the league to start on
}
/* Delete the four per-league data blocks and mark the league tables uninitialized */ void shutdownLeagueTables(void) {
    // Free and clear a fixed table of four heap-allocated pointers, then mark it uninitialized.
    void **tableSlot = sLeagueTable;
    int i = 0;

    do {
        fn_80128668(*tableSlot);
        i++;
        *tableSlot = 0;
        tableSlot++;
    } while (i < 4);

    sLeagueTablesBuilt = 0;
}

/* Return the index of the currently selected AI driver league held in sSelectedLeague
 * (-1 means none is selected). */
/* Returns the index of the currently selected AI league in sSelectedLeague (-1 means none). */ void* getSelectedLeague(void) {
    return sSelectedLeague;
}

/* Return the AI league data block for 'league' (0 Dirt, 1 Modified, 2 Truck, 3 Cup); -1 uses the currently selected league. */ void* getLeagueData(int league) {
    // Return the AI league data for 'league' (0 Dirt, 1 Modified, 2 Truck, 3 Cup)
    // from the table at sLeagueTable; -1 substitutes the current one (sSelectedLeague).
    if (league == -1) {
        league = (int)sSelectedLeague;
    }
    return sLeagueTable[league];
}

/* RealName: getBaseEntryCount. Forwards to getRecordEntryCount (the base-table entry count, gBaseEntryCount), whose return value passes through this tail call; callers use it as the player/record count. */
/* Player/record count: tail-call to getRecordEntryCount (the base record table's entry count). */ void getPlayerEntryCount(void) {
    getRecordEntryCount();
}

/* Tail-call thunk: forwards to the setter (setRecordEntryCount) that writes the argument ('count', passed through in this tail call) into gBaseEntryCount, the base-table entry/player count read by getPlayerEntryCount. */
/* Tail-call thunk: set the base record-table entry/player count via setRecordEntryCount. */ void setBaseEntryCount(void) {
    setRecordEntryCount();
}

extern void setupPlayerDriver(void *carDefId, int slotIndex);
/* Player-driver setup thunk: forwards (carDefId, slotIndex) unchanged to setupPlayerDriver,
 * which stores that car-def record in base driver slot slotIndex. */
void setPlayerDriverSlot(void *carDefId, int slotIndex) {
    setupPlayerDriver(carDefId, slotIndex);
}

/* RealName: resetPlayerDriver. Tail-calls resetPlayerDriver (-> initDriverRecord), passing `index`
 * through in r3, to reset base-table driver slot `index` to a fresh default
 * "Player-(index+1)" record: zeroed, id cleared to -1000, name/bounds set, and the
 * two lookup bytes cleared. Callers reset each player slot before binding a real driver. */
void resetDriverSlot(int index) {
    resetPlayerDriver();
}

/* Initialize one entry of the per-context league map to the identity: context 'leagueId' maps to league 'leagueId'. */ void initLeagueEntry(int unusedCtx, int leagueId) {
    /* Initialize one entry of the per-context league map to the identity: context 'context' maps to league 'context'. */
    sContextLeagueMap[leagueId] = leagueId;
}

/* Searches the first getRecordEntryCount() entries of sContextLeagueMap for value and returns its index, or -1 if not found. */
/* Return the index of value in the first entryCount entries of sContextLeagueMap, or -1 if absent. */ int findContextLeagueIndex(int value) {
    int entryCount = getRecordEntryCount();
    int index;
    for (index = 0; index < entryCount; index++) {
        if (value == sContextLeagueMap[index])
            return index;
    }
    return -1;
}

int __AXGetStackHead_80137CFC(int slot) {
    /* Return the per-context league mapping stored at sContextLeagueMap[slot]. */
    return sContextLeagueMap[slot];
}

void initContextLeagueMap(void) {
    /* Initialize the 4-entry table by setting each slot's mapping to its own index (via initLeagueEntry). */
    int index = 0;
    do {
        initLeagueEntry(index, index);
        index++;
    } while (index < 4);
}

