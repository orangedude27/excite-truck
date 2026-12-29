// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_801D21B8[4];
extern void fn_8000D838(void *queue);
/* .ctors entry for this unit: chain its static-destructor record (sDtorRecord_801D21B8)
 * onto the global destructor list so the unit's static objects are torn down at exit. */
void registerDtorRecord_801D21B8(void) {
    fn_8000D838(sDtorRecord_801D21B8);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D21B8_0)(void) = registerDtorRecord_801D21B8;
#pragma force_active reset
