// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E778[4];
extern void fn_8000D838(void *queue);
/* .ctors startup thunk: register this unit's static-destructor record lbl_8055E778 on the global dtor chain. */ void registerStaticDtorRecord55E778(void) {
    /* Register the global object lbl_8055E778 as a static-destructor record on the global chain. */
    fn_8000D838(lbl_8055E778);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801BD620_0)(void) = registerStaticDtorRecord55E778;
#pragma force_active reset
