// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055EC08[4];
extern void fn_8000D838(void *queue);
/* .ctors static initializer: registers the destructor record sDtorRecord_8055EC08 with the runtime's static-destructor chain (head gDtorChainHead) via fn_8000D838. */ void registerStaticDtorRecord55EC08(void) {
#define gStaticObject sDtorRecord_8055EC08
    /* Static initializer (.ctors): registers this unit's destructor record sDtorRecord_8055EC08
     * with the runtime's static-destructor chain (head gDtorChainHead) via fn_8000D838. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801F7A04_0)(void) = registerStaticDtorRecord55EC08;
#pragma force_active reset
