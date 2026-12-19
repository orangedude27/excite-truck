// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed long s32;
extern void *gGlobalDtorRecord;
extern s32 gGlobalDtorState;
void fn_8000D838(void *);
void ctorInitGlobalDtorRecord(void) {
    // Initialize a global object: register its static-destructor record (tag 0x31)
    // on the global destructor chain via fn_8000D838, then set its state word to
    // the 0xFFFF0000 sentinel (gGlobalDtorState is the object's field at +8).
    fn_8000D838(&gGlobalDtorRecord);
    gGlobalDtorState = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801A6344_0)(void) = ctorInitGlobalDtorRecord;
#pragma force_active reset
