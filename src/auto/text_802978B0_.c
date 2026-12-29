// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055F790[4];
extern void fn_8000D838(void *queue);
/* Static ctor entry: register the record at sDtorRecord_8055F790 on the static-destructor chain head via the shared registrar. */ void registerStaticDtorRecord8055F790(void) {
#define gStaticObject sDtorRecord_8055F790
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802978B0_0)(void) = registerStaticDtorRecord8055F790;
#pragma force_active reset
