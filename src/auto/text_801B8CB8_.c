// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E758[4];
extern void fn_8000D838(void *queue);
void registerDtor_8055E758(void) {
    /* Register the global object lbl_8055E758 as a static-destructor record on the global chain. */
    fn_8000D838(lbl_8055E758);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B8CB8_0)(void) = registerDtor_8055E758;
#pragma force_active reset
