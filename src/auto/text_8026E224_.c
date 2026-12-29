// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_8026E224_[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: registers this unit's tagged global object (sUnitStaticDtorRecord_8026E224_) on the static-destructor chain via fn_8000D838. */ void registerStaticDtorRecord8055F4D8(void) {
#define gStaticObject sUnitStaticDtorRecord_8026E224_
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8026E224_0)(void) = registerStaticDtorRecord8055F4D8;
#pragma force_active reset
