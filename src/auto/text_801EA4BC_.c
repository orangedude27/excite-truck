// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_801EA4BC_[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: register this unit's static-destructor record (sUnitStaticDtorRecord_801EA4BC_, .sbss)
 * on the global destructor list headed by gStaticDtorListHead (see fn_8000D838). */
/* .ctors entry: pushes this unit's static-destructor record onto the global destructor list. */ void registerUnitDtorRecord_801EA4BC_(void) {
#define gStaticDtorRecord sUnitStaticDtorRecord_801EA4BC_
    fn_8000D838(gStaticDtorRecord);
#undef gStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801EA4BC_0)(void) = registerUnitDtorRecord_801EA4BC_;
#pragma force_active reset
