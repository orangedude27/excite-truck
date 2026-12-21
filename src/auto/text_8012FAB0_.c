// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8012FAB0[4];
extern void fn_8000D838(void *queue);
/* Static initializer (.ctors entry): register this unit's static-destructor record (sDtorRecord_8012FAB0) for shutdown. */ void registerDtorRecord_8012FAB0(void) {
#define sStaticDtorRecord sDtorRecord_8012FAB0
    /* Static constructor (.ctors entry): register this unit's static-destructor record for shutdown. */
    fn_8000D838(sStaticDtorRecord);
#undef sStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012FAB0_0)(void) = registerDtorRecord_8012FAB0;
#pragma force_active reset
