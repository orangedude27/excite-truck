// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055EB50[4];
extern void fn_8000D838(void *queue);
void registerStaticDtorRecord55EB50(void) {
    /* .ctors startup thunk: register this unit's static-destructor record sDtorRecord_8055EB50 (tagged 0x31) on the global dtor chain. */
    fn_8000D838(sDtorRecord_8055EB50);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801EA4AC_0)(void) = registerStaticDtorRecord55EB50;
#pragma force_active reset
