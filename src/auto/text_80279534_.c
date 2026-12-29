// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055F600[4];
extern void fn_8000D838(void *queue);
/* .ctors static initializer: registers this unit's destructor record at sDtorRecord_8055F600 on the gStaticDtorListHead chain via fn_8000D838 (tags the record and pushes it on the global list). */
void registerStaticDtorRecord8055F600(void) {
#define gStaticObject sDtorRecord_8055F600
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80279534_0)(void) = registerStaticDtorRecord8055F600;
#pragma force_active reset
