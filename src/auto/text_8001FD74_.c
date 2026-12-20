// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055D608[4];
extern void fn_8000D838(void *record);
/* Registers this translation unit's static-destructor record by pushing it onto the global destructor chain. */
/* .ctors thunk: push this TU's static-destructor record onto the global destructor chain. */ void registerGlobalDtorRecord(void) {
#define sDtorRecord lbl_8055D608
    fn_8000D838(sDtorRecord);
#undef sDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8001FD74_0)(void) = registerGlobalDtorRecord;
#pragma force_active reset
