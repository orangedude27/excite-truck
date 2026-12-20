// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* This module's static-destructor record, in .sbss. */
extern char lbl_8055D590[4];
#define sStaticDtorRecord lbl_8055D590

/* Push a static-destructor record onto the global chain so it runs at program exit. */
extern void fn_8000D838(void *record);
#define registerStaticDtor fn_8000D838

/* Startup (.ctors) thunk: chain this translation unit's static-destructor record for exit-time cleanup. */
void linkTranslationUnitDtorRecord(void) {
    fn_8000D838(lbl_8055D590);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80019890_0)(void) = linkTranslationUnitDtorRecord;
#pragma force_active reset
