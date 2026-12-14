// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern int gChallengeMenuHeader[];
extern int lbl_8055F360;
__declspec(section ".sdata") extern int gSavedMenuIndex;
extern void fn_8000D838(void *);
extern int lbl_8055F360;
extern int gChallengeMenuHeader[];
__declspec(section ".sdata") extern int gSavedMenuIndex;
#pragma scheduling invalid_target
#pragma opt_propagation off
void initChallengeMenuModule(void) {
    /* Initialize this module's BSS state and small-data sentinel pair. */
    int *state;
    int *sentinels;
    fn_8000D838(&lbl_8055F360);
    state = gChallengeMenuHeader;
    gChallengeMenuHeader[0] = 0;
    state[1] = 0x7B;
    state[2] = 0;
    state[3] = 0;
    state[4] = 0;
    gSavedMenuIndex = -1;
    sentinels = &gSavedMenuIndex;
    sentinels[1] = -1;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802582FC_0)(void) = initChallengeMenuModule;
#pragma force_active reset
