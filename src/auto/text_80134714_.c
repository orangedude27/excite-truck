// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char gUnitStaticObject[4];
extern void fn_8000D838(void *);

void registerUnitStaticObject(void) {
    /* Startup ctor: add this unit's tagged global object to the runtime's static-destructor chain. */
    fn_8000D838(gUnitStaticObject);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80134714_0)(void) = registerUnitStaticObject;
#pragma force_active reset
