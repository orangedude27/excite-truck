// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_80144F38[4];
extern void fn_8000D838(void *queue);
/* Register this unit's static-destructor record (sDtorRecord_80144F38) on the global destructor chain. */
/* Startup (.ctors) thunk: register this unit's static-destructor record on the global chain. */ void linkStaticDtorRecord(void) {
    fn_8000D838(sDtorRecord_80144F38);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80144F38_0)(void) = linkStaticDtorRecord;
#pragma force_active reset
