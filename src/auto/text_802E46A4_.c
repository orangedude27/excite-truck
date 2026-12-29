// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055FF30[4];
extern void fn_8000D838(void *queue);
/* Static initializer: register record sDtorRecord_8055FF30 on the gStaticDtorListHead chain. */ void registerStaticDtorRecord8055FF30(void) {
#define gStaticObject sDtorRecord_8055FF30
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802E46A4_0)(void) = registerStaticDtorRecord8055FF30;
#pragma force_active reset
