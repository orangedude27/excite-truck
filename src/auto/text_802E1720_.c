// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055FEE0[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: registers record sDtorRecord_8055FEE0 (zeros at boot) with the shared static-destructor registrar, which tags it and pushes it on the chain head gDtorChainHead. */ void registerStaticDtorRecord8055FEE0(void) {
#define gStaticObject sDtorRecord_8055FEE0
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802E1720_0)(void) = registerStaticDtorRecord8055FEE0;
#pragma force_active reset
