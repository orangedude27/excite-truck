// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_801E68CC_[4];
extern void fn_8000D838(void *queue);
/* Ctor-section initializer: register this unit's tagged static object with the runtime's static-destructor list (tag 0x31). */
void registerUnitDtorRecord_801E68CC_(void) {
#define gStaticObject sUnitStaticDtorRecord_801E68CC_
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801E68CC_0)(void) = registerUnitDtorRecord_801E68CC_;
#pragma force_active reset
