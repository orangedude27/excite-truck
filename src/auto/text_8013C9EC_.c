// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char gUnitCleanupRecord[4];
extern void fn_8000D838(void *queue);
/* Register the static cleanup record gUnitCleanupRecord on the global static-destructor chain. */
void registerUnitCleanupRecord(void) {
    /* Register this unit's cleanup record on the global static-destructor chain. */
    fn_8000D838(gUnitCleanupRecord);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8013C9EC_0)(void) = registerUnitCleanupRecord;
#pragma force_active reset
