// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void memCardPreReadHook(void);
void memCardSyncHook(int);
int loadMemCardSaveData(void);

void beginSaveGameFlow(void);
void InitMenuSelectionState(void);
void PrepareMenuSelectionLookup(void);
#pragma dont_inline on
/* Kick off the memory-card save flow: invoke the two card hooks (the second
   with argument 1), then load and validate the chunked MCSH save file. */
void beginSaveGameFlow(void) {
    memCardPreReadHook();
    memCardSyncHook(1);
    loadMemCardSaveData();
}
#pragma dont_inline reset

/* Run the memory-card save flow, then set up the per-slot control schemes
   and menu option defaults. */
/* Run the memory-card save flow, then set up the per-slot control schemes and menu option defaults. */ void prepareMenuSelection(void) {
    beginSaveGameFlow();
    InitMenuSelectionState();
    PrepareMenuSelectionLookup();
}

extern int Abend_Log(const char *, ...);
extern void runAttractMenu(void);
extern void unloadModeResources(void);
extern void loadKioskDemoResources(void);
extern void runKioskDemoSelection(void);
extern void loadMainMenuResources(void);
extern void setActiveController(int);
extern void ClearKeyHistory(void);
extern void pumpAndResetPointerEvents(void);
extern void initPlayerGroupEventEntries(void);
extern int getGamePadState(void);
extern void clearModeExitRequest(void);
extern int isBootOption400Set(void);
extern void clearEventPathGroups(void);
extern void retireSingleMovie(void);
extern char sDemoModeLogMessage[];
extern char e3DemoModeMsg[];
#pragma dont_inline on
#pragma scheduling 603
/* Demo main mode: log entry, then run the demo/attract loop (runAttractMenu).
 * Abend_Log prints "mmain: demo mode!". */
void enterDemoMode(void) { Abend_Log(sDemoModeLogMessage); runAttractMenu(); }
#pragma scheduling on
#pragma push
#pragma scheduling on
/* E3 demo main mode: log entry, clear the model list, load setup 0x132,
   run the attract/demo selection flow, clear again, then load setup 0x12F.
   (Abend_Log prints "mmain: e3 demo mode!"; unloadModeResources flushes models;
   loadKioskDemoResources / loadMainMenuResources load modes 0x132 / 0x12F.) */
void enterE3DemoMode(void) {
    Abend_Log(e3DemoModeMsg);
    unloadModeResources();
    loadKioskDemoResources();
    runKioskDemoSelection();
    unloadModeResources();
    loadMainMenuResources();
}
#pragma pop
/* Main-mode dispatcher: reset the controller/key state, pump pending tasks and
   reload the memcard save, set up menu selections, then run either the E3 demo
   (boot option 0x400 set) or the regular demo/attract menu, and tear down. */
/* Main-mode dispatcher: reset controller/key state, reload memcard save and menu selections, run E3 demo (boot option 0x400) or regular attract demo, then tear down. */ void runMenuLoopFrame(void) {
    setActiveController(0);
    ClearKeyHistory();
    pumpAndResetPointerEvents();
    prepareMenuSelection();
    initPlayerGroupEventEntries();
    if (getGamePadState() != 0) {
        clearModeExitRequest();
    }
    if (isBootOption400Set() != 0) {
        enterE3DemoMode();
    } else {
        enterDemoMode();
    }
    clearEventPathGroups();
    retireSingleMovie();
}
#pragma dont_inline off
