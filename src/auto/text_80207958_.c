// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055ED78[4];
extern void fn_8000D838(void *queue);
/* .ctors static initializer: registers this unit's static-destructor record sDtorRecord_8055ED78 on the global dtor chain (head gDtorChainHead) via registerStaticDtor (fn_8000D838). */ void registerStaticDtorRecord55ED78(void) {
#define gStaticObject sDtorRecord_8055ED78
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80207958_0)(void) = registerStaticDtorRecord55ED78;
#pragma force_active reset
