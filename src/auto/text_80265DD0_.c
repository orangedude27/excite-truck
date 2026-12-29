// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_80265DD0_[4];
extern void fn_8000D838(void *queue);
/* Register this unit's static-destructor record sUnitStaticDtorRecord_80265DD0_ with the runtime registrar, pushing it onto the gStaticDtorListHead chain. */ void registerStaticDtorRecord55F468(void) {
#define gStaticObject sUnitStaticDtorRecord_80265DD0_
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80265DD0_0)(void) = registerStaticDtorRecord55F468;
#pragma force_active reset
