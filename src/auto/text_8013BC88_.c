// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord8055E168[4];
extern void fn_8000D838(void *queue);
/* Static ctor wrapper: register the cleanup record sDtorRecord8055E168 on the global static-destructor chain. */
void registerStaticCleanupRecord(void) {
    fn_8000D838(sDtorRecord8055E168);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8013BC88_0)(void) = registerStaticCleanupRecord;
#pragma force_active reset
