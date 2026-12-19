// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *s_dtorNode;
extern int s_ctorStateWord;
extern void fn_8000D838(void *);
void initStaticSentinelState(void) {
    // Initialize a global object: register its static-destructor record (tag 0x31)
    // on the global destructor chain via fn_8000D838, then set its state word to
    // the 0xFFFF0000 sentinel (s_ctorStateWord is the object's field at +8).
    fn_8000D838(&s_dtorNode);
    s_ctorStateWord = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802AC0BC_0)(void) = initStaticSentinelState;
#pragma force_active reset
