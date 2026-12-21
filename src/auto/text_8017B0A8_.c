// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E478[4];
extern void fn_8000D838(void *queue);
/* .ctors thunk: chain this unit's static-destructor record (lbl_8055E478) onto the global dtor list. */
void registerUnitStaticDtorRecord(void) {
    fn_8000D838(lbl_8055E478);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8017B0A8_0)(void) = registerUnitStaticDtorRecord;
#pragma force_active reset
