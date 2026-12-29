// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055FE88[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: registers this unit's record sDtorRecord_8055FE88 (zeros at boot) with the
 * shared static-destructor registrar, which tags it and pushes it on the chain head
 * gDtorChainHead. */
void registerStaticDtorRecord55FE88(void) {
#define record55FE88 sDtorRecord_8055FE88
    fn_8000D838(record55FE88);
#undef record55FE88
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802DB2CC_0)(void) = registerStaticDtorRecord55FE88;
#pragma force_active reset
