// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055D598[4];
extern void fn_8000D838(void *record);
/* Register this module's static-destructor record so its destructor runs at program exit. */
/* .ctors thunk: chain this module's static-destructor record onto the global list so it runs at program exit. */ void registerModuleStaticDtor(void) {
#define sDtorRecord lbl_8055D598
    fn_8000D838(sDtorRecord);
#undef sDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80019BB4_0)(void) = registerModuleStaticDtor;
#pragma force_active reset
