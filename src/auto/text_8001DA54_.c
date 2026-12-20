// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* This module's static-destructor record, in .sbss. */
extern char lbl_8055D5E0[4];
#define sStaticDtorRecord lbl_8055D5E0

/* Push a static-destructor record onto the global chain (see fn_8000D838). */
extern void fn_8000D838(void *record);

/* Startup (.ctors) thunk: chain this module's static-destructor record so its object is destroyed at exit. */
void linkObjectDtorRecord(void) {
    fn_8000D838(lbl_8055D5E0);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8001DA54_0)(void) = linkObjectDtorRecord;
#pragma force_active reset
