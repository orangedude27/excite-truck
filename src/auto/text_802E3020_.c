// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055FEF0[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: registers this unit's record sDtorRecord_8055FEF0 (zeros at boot) with the
 * shared static-destructor registrar, which tags it and pushes it on the chain head
 * gDtorChainHead. */
void registerStaticDtorRecord8055FEF0(void) {
#define record55FEF0 sDtorRecord_8055FEF0
    fn_8000D838(record55FEF0);
#undef record55FEF0
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802E3020_0)(void) = registerStaticDtorRecord8055FEF0;
#pragma force_active reset
