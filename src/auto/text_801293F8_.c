// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sAXDspDtorRecord[4]; /* static-destructor record: tag at +0, link pointer at +4 */
extern void fn_8000D838(void *record); /* push a static-destructor record onto the global chain */
/* Static initializer: push this unit's static-destructor record (sAXDspDtorRecord) onto the global chain. */ void registerAXDspDtorRecord(void) {
    /* Static initializer: register this unit's static-destructor record (sAXDspDtorRecord) on the global chain. */
    fn_8000D838(sAXDspDtorRecord);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801293F8_0)(void) = registerAXDspDtorRecord;
#pragma force_active reset
