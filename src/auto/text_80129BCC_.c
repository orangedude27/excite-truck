// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitDtorRecord8055DFC8[4]; /* static-destructor record: tag at +0, link pointer at +4 */
extern void fn_8000D838(void *record); /* push a static-destructor record onto the global chain */
/* .ctors thunk: chain this unit's static-destructor record (sUnitDtorRecord8055DFC8) onto the global list. */
void linkDtor_8055DFC8(void) {
    fn_8000D838(sUnitDtorRecord8055DFC8);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80129BCC_0)(void) = linkDtor_8055DFC8;
#pragma force_active reset
