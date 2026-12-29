// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055E938[4];
extern void fn_8000D838(void *queue);
/* .ctors entry for this unit: chain its static-destructor record (sDtorRecord_8055E938)
 * onto the global destructor list so the unit's static objects are torn down at exit. */
void registerDtorRecord_801D472C(void) {
    fn_8000D838(sDtorRecord_8055E938);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D472C_0)(void) = registerDtorRecord_801D472C;
#pragma force_active reset
