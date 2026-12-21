// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E6C8[4];
extern void fn_8000D838(void *queue);
/* .ctors entry for this unit: push its static-destructor record lbl_8055E6C8 onto the global destructor chain. */ void registerDtor_8055E6C8(void) {
    /* Register the global object lbl_8055E6C8 as a static-destructor record on the global chain. */
    fn_8000D838(lbl_8055E6C8);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B53DC_0)(void) = registerDtor_8055E6C8;
#pragma force_active reset
