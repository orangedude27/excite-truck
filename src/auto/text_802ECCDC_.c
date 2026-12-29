// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_805600D8[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: push this unit's static-destructor record sDtorRecord_805600D8 onto the gStaticDtorListHead chain (head gDtorChainHead) via registerStaticDtorRecord (fn_8000D838). */ void registerStaticDtorRecord805600D8(void) {
#define gStaticObject sDtorRecord_805600D8
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802ECCDC_0)(void) = registerStaticDtorRecord805600D8;
#pragma force_active reset
