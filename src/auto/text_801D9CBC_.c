// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055E958[4];
extern void fn_8000D838(void *queue);
/* Ctor: register this unit's static record (sDtorRecord_8055E958) on the runtime's static-destructor list. */ void registerDtorRecord_801D9CBC(void) {
#define gStaticObject sDtorRecord_8055E958
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D9CBC_0)(void) = registerDtorRecord_801D9CBC;
#pragma force_active reset
