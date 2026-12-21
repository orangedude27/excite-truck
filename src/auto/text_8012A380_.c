// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8012A380[4];
extern void fn_8000D838(void *queue);
/* Register this file-scope object's static destructor into the global chain. */
/* Static initializer: push this unit's static-destructor record (sDtorRecord_8012A380) onto the global chain. */ void registerDtorRecord_8012A380(void) {
    fn_8000D838(sDtorRecord_8012A380);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012A380_0)(void) = registerDtorRecord_8012A380;
#pragma force_active reset
