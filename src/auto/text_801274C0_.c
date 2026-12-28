// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitDtorRecord8055DF00[4];
extern void fn_8000D838(void *queue);
extern void fn_8000D838(void *record);
extern char sUnitDtorRecord8055DF00[4]; /* static-destructor record: tag at +0, link pointer at +4 */
extern void fn_8000D838(void *record); /* push a static-destructor record onto the global chain */
/* .ctors static initializer: register this unit's static-destructor record
 * (sUnitDtorRecord8055DF00) on the global chain via fn_8000D838 so it runs at shutdown. */
void registerDtor_8055DF00(void) {
    fn_8000D838(sUnitDtorRecord8055DF00);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801274C0_0)(void) = registerDtor_8055DF00;
#pragma force_active reset
