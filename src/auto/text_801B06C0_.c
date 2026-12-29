// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sStaticDtorRecord8055E648[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: register this unit's static-destructor record (sStaticDtorRecord8055E648) on the global destructor list via fn_8000D838. */ void registerDtorRecord_8055E648(void) {
#define gStaticDtorRecord sStaticDtorRecord8055E648
    /* Push the static-destructor record onto the global destructor list. */
    fn_8000D838(gStaticDtorRecord);
#undef gStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B06C0_0)(void) = registerDtorRecord_8055E648;
#pragma force_active reset
