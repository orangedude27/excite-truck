// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_801A75AC[4];
extern void fn_8000D838(void *queue);
/* Register the static-destructor record sDtorRecord_801A75AC on the global destructor list (via registerStaticDtorRecord, fn_8000D838). */ void registerStaticDtorRecord55E5B8(void) {
#define gStaticDtorRecord sDtorRecord_801A75AC
    /* Push the static-destructor record onto the global destructor list. */
    fn_8000D838(gStaticDtorRecord);
#undef gStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801A75AC_0)(void) = registerStaticDtorRecord55E5B8;
#pragma force_active reset
