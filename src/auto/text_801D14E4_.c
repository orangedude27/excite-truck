// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055E900[4];
extern void fn_8000D838(void *queue);
/* .ctors startup thunk: register this unit's static-destructor record sDtorRecord_8055E900 on the global dtor chain. */ void registerStaticDtorRecord55E900(void) {
#define gStaticObject sDtorRecord_8055E900
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D14E4_0)(void) = registerStaticDtorRecord55E900;
#pragma force_active reset
