// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern int gChallengeMenuHeader[];
extern int sDtorRecord_8055F360;
__declspec(section ".sdata") extern int gSavedMenuIndex;
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Module constructor: registers the static-destructor node sDtorRecord_8055F360, then initializes the challenge menu header (id 0x7B) and the saved-menu-index sentinel pair to -1. */ void initChallengeMenuModule(void) {
    /* Initialize this module's BSS state and small-data sentinel pair. */
    int *menuHeader;
    int *sentinelPair;
    fn_8000D838(&sDtorRecord_8055F360);
    menuHeader = gChallengeMenuHeader;
    gChallengeMenuHeader[0] = 0;
    menuHeader[1] = 0x7B;
    menuHeader[2] = 0;
    menuHeader[3] = 0;
    menuHeader[4] = 0;
    gSavedMenuIndex = -1;
    sentinelPair = &gSavedMenuIndex;
    sentinelPair[1] = -1;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802582FC_0)(void) = initChallengeMenuModule;
#pragma force_active reset
