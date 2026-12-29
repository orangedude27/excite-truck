// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_80560000[4];
extern void fn_8000D838(void *queue);
/* Register this unit's static-destructor record sDtorRecord_80560000 on the gStaticDtorListHead chain via the shared registrar. */ void registerStaticDtorRecord80560000(void) {
#define gStaticObject sDtorRecord_80560000
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802E86CC_0)(void) = registerStaticDtorRecord80560000;
#pragma force_active reset
