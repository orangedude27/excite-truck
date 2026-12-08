// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E1E0[4];
extern void fn_8000D838(void *queue);
/* Register this unit's static-destructor record (lbl_8055E1E0) on the global destructor chain. */
void fn_80144F38(void) {
    fn_8000D838(lbl_8055E1E0);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80144F38_0)(void) = fn_80144F38;
#pragma force_active reset
