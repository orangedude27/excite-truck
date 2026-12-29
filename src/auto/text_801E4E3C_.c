// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055EA98[4];
extern void fn_8000D838(void *queue);
/* .ctors startup thunk: tag this unit's static-destructor record (0x31) and chain it onto the global destructor list so it runs at program exit. */
void registerModuleShutdownRecord(void) {
    fn_8000D838(sDtorRecord_8055EA98);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801E4E3C_0)(void) = registerModuleShutdownRecord;
#pragma force_active reset
