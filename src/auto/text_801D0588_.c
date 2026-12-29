// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_801D0588_[4];
extern void fn_8000D838(void *queue);
/* .ctors startup thunk: register this unit's static-destructor record sUnitStaticDtorRecord_801D0588_ on the global dtor chain. */ void registerUnitDtorRecord_801D0588_(void) {
#define gStaticObject sUnitStaticDtorRecord_801D0588_
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D0588_0)(void) = registerUnitDtorRecord_801D0588_;
#pragma force_active reset
