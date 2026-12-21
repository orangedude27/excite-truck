// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitDtorRecord8055E658[4];
extern void fn_8000D838(void *queue);
void chainUnitDtorRecord(void) {
#define gStaticObject sUnitDtorRecord8055E658
    /* Static initializer: register this unit's tagged global object with the runtime's static-destructor list. */
    fn_8000D838(gStaticObject);
#undef gStaticObject
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_chainUnitDtorRecord_0)(void) = chainUnitDtorRecord;
#pragma force_active reset
