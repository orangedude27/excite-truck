// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055FA98[4];
extern void fn_8000D838(void *queue);
void registerStaticDtorRecord8055FA98(void) {
#define sStaticDtorRecord lbl_8055FA98
    /* .ctors thunk: chain this unit's static-destructor record (tag 0x31) onto the global list headed by gStaticDtorListHead. */
    fn_8000D838(sStaticDtorRecord);
#undef sStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802BC32C_0)(void) = registerStaticDtorRecord8055FA98;
#pragma force_active reset
