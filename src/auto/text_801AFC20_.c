// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_801AFC20[4];
extern void fn_8000D838(void *queue);
/* Register this unit's static-destructor record (sUnitStaticDtorRecord_801AFC20) on the global destructor chain. */
/* .ctors entry for this unit: push its static-destructor record sUnitStaticDtorRecord_801AFC20 onto the global destructor chain. */ void registerDtor_8055E638(void) {
    fn_8000D838(sUnitStaticDtorRecord_801AFC20);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801AFC20_0)(void) = registerDtor_8055E638;
#pragma force_active reset
