// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitStaticDtorRecord_801EF188_[4];
extern void fn_8000D838(void *queue);
void registerUnitDtorRecord_801EF188_(void) {
    /* .ctors startup thunk: register this unit's static-destructor record sUnitStaticDtorRecord_801EF188_ (tagged 0x31) on the global dtor chain. */
    fn_8000D838(sUnitStaticDtorRecord_801EF188_);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801EF188_0)(void) = registerUnitDtorRecord_801EF188_;
#pragma force_active reset
