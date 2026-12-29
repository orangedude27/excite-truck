// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055FF48[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: registers this unit's record sDtorRecord_8055FF48 (zeros at boot) with the
 * shared static-destructor registrar, which tags it and pushes it on the chain head
 * gDtorChainHead. */
void registerStaticDtorRecord8055FF48(void) {
#define record55FF48 sDtorRecord_8055FF48
    fn_8000D838(record55FF48);
#undef record55FF48
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802E4C0C_0)(void) = registerStaticDtorRecord8055FF48;
#pragma force_active reset
