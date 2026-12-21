// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E638[4];
extern void fn_8000D838(void *queue);
/* Register this unit's static-destructor record (lbl_8055E638) on the global destructor chain. */
/* .ctors entry for this unit: push its static-destructor record lbl_8055E638 onto the global destructor chain. */ void registerDtor_8055E638(void) {
    fn_8000D838(lbl_8055E638);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801AFC20_0)(void) = registerDtor_8055E638;
#pragma force_active reset
