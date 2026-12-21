// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sModuleDtorRecord_8055E088[4];
extern void fn_8000D838(void *record);
void registerDtor_8055E088(void) {
    /* .ctors thunk: chain this module's static-destructor record onto the global list so it runs at program exit. */
    fn_8000D838(sModuleDtorRecord_8055E088);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801345D0_0)(void) = registerDtor_8055E088;
#pragma force_active reset
