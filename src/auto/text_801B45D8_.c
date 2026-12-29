// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055E6B8[4];
extern void fn_8000D838(void *queue);
/* Register the static-destructor record sDtorRecord_8055E6B8 on the global destructor list (via registerStaticDtorRecord, fn_8000D838). */ void registerStaticDtorRecord55E6B8(void) {
#define gStaticDtorRecord sDtorRecord_8055E6B8
    /* Push the static-destructor record onto the global destructor list. */
    fn_8000D838(gStaticDtorRecord);
#undef gStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B45D8_0)(void) = registerStaticDtorRecord55E6B8;
#pragma force_active reset
