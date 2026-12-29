// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_801D0F9C_[8]; /* tag byte + next link */
extern void fn_8000D838(void *queue);
void registerUnitDtorRecord_801D0F9C_(void) {
    /* .ctors startup thunk: tag this unit's destructor record and push it on the global static-destructor chain. */
    fn_8000D838(sUnitStaticDtorRecord_801D0F9C_);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D0F9C_0)(void) = registerUnitDtorRecord_801D0F9C_;
#pragma force_active reset
