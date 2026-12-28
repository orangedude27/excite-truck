// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sSoundManagerShutdownRecord[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: register the SoundManager shutdown record sSoundManagerShutdownRecord on the global dtor chain head gDtorChainHead. */ void registerStaticDtorRecord55ED98(void) {
#define gStaticObject sSoundManagerShutdownRecord
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80208A10_0)(void) = registerStaticDtorRecord55ED98;
#pragma force_active reset
