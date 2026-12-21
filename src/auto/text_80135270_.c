// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sModuleDtorRecord_8055E098[4];
extern void fn_8000D838(void *);

void registerDtor_8055E098(void) {
    /* Constructor: register this unit's 0x31-tagged static-destructor record on the global chain. */
    fn_8000D838(sModuleDtorRecord_8055E098);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80135270_0)(void) = registerDtor_8055E098;
#pragma force_active reset
