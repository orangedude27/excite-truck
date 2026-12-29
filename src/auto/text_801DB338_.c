// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055E978[4];
extern void fn_8000D838(void *queue);
/* .ctors startup thunk: register this unit's static-dtor record sDtorRecord_8055E978 on the global dtor chain. */
void registerStaticDtorRecord55E978(void) {
#define gThisUnitDtorRecord sDtorRecord_8055E978
    fn_8000D838(gThisUnitDtorRecord);
#undef gThisUnitDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801DB338_0)(void) = registerStaticDtorRecord55E978;
#pragma force_active reset
