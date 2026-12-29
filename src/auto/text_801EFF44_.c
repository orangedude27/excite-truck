// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055EBD8[4];
extern void fn_8000D838(void *queue);
void registerStaticDtorRecord55EBD8(void) {
    /* Static initializer: register this unit's tagged global object sDtorRecord_8055EBD8 on the runtime's static-destructor list. */
    fn_8000D838(sDtorRecord_8055EBD8);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801EFF44_0)(void) = registerStaticDtorRecord55EBD8;
#pragma force_active reset
