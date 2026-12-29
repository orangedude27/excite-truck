// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sStaticDtorRecord_801CEC78[4];
extern void fn_8000D838(void *queue);
/* .ctors entry for this unit: chain its static-destructor record (sStaticDtorRecord_801CEC78)
 * onto the global destructor list so the unit's static objects are torn down at exit. */
void registerUnitDtorRecord_801CEC78(void) {
    fn_8000D838(sStaticDtorRecord_801CEC78);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801CEC78_0)(void) = registerUnitDtorRecord_801CEC78;
#pragma force_active reset
