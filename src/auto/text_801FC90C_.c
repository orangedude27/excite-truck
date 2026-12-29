// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_801FC90C_[4];
extern void fn_8000D838(void *queue);
/* .ctors static initializer: registers the destructor record sUnitStaticDtorRecord_801FC90C_ with the runtime's static-destructor chain (head gDtorChainHead) via fn_8000D838. */ void registerUnitDtorRecord_801FC90C_(void) {
#define gStaticObject sUnitStaticDtorRecord_801FC90C_
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801FC90C_0)(void) = registerUnitDtorRecord_801FC90C_;
#pragma force_active reset
