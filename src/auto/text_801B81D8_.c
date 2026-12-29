// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055E730[4];
extern void fn_8000D838(void *queue);
/* Register the static-destructor record sDtorRecord_8055E730 on the global destructor list (via registerStaticDtorRecord, fn_8000D838). */ void registerStaticDtorRecord55E730(void) {
    fn_8000D838(sDtorRecord_8055E730);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B81D8_0)(void) = registerStaticDtorRecord55E730;
#pragma force_active reset
