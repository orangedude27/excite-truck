// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_801D0CE8[4];
extern void fn_8000D838(void *queue);
void registerDtor_8055E8D0(void) {
    /* Register the global object sDtorRecord_801D0CE8 as a static-destructor record on the global chain. */
    fn_8000D838(sDtorRecord_801D0CE8);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D0CE8_0)(void) = registerDtor_8055E8D0;
#pragma force_active reset
