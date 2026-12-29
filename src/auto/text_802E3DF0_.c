// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055FF10[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: registers this unit's record sDtorRecord_8055FF10 (zeros at boot) with the
 * shared static-destructor registrar, which tags it and pushes it on the chain head
 * gDtorChainHead. */
void registerStaticDtorRecord8055FF10(void) {
#define record55FF10 sDtorRecord_8055FF10
    fn_8000D838(record55FF10);
#undef record55FF10
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802E3DF0_0)(void) = registerStaticDtorRecord8055FF10;
#pragma force_active reset
