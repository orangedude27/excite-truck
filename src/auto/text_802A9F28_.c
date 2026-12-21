// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sStaticDtorRecord55F910[4];
extern void fn_8000D838(void *queue);
/* Static initializer: register this unit's static-destructor record (sStaticDtorRecord55F910) on the gStaticDtorListHead chain. */
void registerStaticDtorRecord55F910(void) {
#define gStaticDtorRecord sStaticDtorRecord55F910
    fn_8000D838(gStaticDtorRecord);
#undef gStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802A9F28_0)(void) = registerStaticDtorRecord55F910;
#pragma force_active reset
