// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_801E1F84_[4];
extern void fn_8000D838(void *queue);
void registerUnitDtorRecord_801E1F84_(void) {
#define gStaticObject sUnitStaticDtorRecord_801E1F84_
    /* .ctors static initializer: push this unit's tagged global at 0x55EA18 onto the static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801E1F84_0)(void) = registerUnitDtorRecord_801E1F84_;
#pragma force_active reset
