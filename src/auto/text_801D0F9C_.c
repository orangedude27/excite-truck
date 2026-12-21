// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sTextUnitDtorRecord[8]; /* tag byte + next link */
extern void fn_8000D838(void *queue);
void registerTextUnitDtorRecord(void) {
#define gStaticObject sTextUnitDtorRecord
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D0F9C_0)(void) = registerTextUnitDtorRecord;
#pragma force_active reset
