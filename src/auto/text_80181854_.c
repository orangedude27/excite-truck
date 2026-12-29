// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055E4B0[4];
extern void fn_8000D838(void *queue);
/* .ctors thunk: chain this unit's static-destructor record onto the global list via registerStaticDtor. */
void registerDtorRecord_8055E4B0(void) {
    fn_8000D838(sDtorRecord_8055E4B0);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80181854_0)(void) = registerDtorRecord_8055E4B0;
#pragma force_active reset
