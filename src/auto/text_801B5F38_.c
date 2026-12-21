// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitDtorRecord8055E6E0[4];
extern void fn_8000D838(void *queue);
void fn_801B5F38(void) {
#define gStaticDtorRecord sUnitDtorRecord8055E6E0
    /* Push the static-destructor record onto the global destructor list. */
    fn_8000D838(gStaticDtorRecord);
#undef gStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B5F38_0)(void) = fn_801B5F38;
#pragma force_active reset
