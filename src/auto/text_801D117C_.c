// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055E8F0[4];
extern void fn_8000D838(void *queue);
/* .ctors startup thunk: register this unit's static-destructor record sDtorRecord_8055E8F0 on the global dtor chain. */ void registerStaticDtorRecord55E8F0(void) {
    /* Register the global object sDtorRecord_8055E8F0 as a static-destructor record on the global chain. */
    fn_8000D838(sDtorRecord_8055E8F0);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D117C_0)(void) = registerStaticDtorRecord55E8F0;
#pragma force_active reset
