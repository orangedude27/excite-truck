// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *lbl_8055E738;
extern int lbl_8055E740;
extern void fn_8000D838(void*);
/* Register the static-destructor record at lbl_8055E738 and set its trailing word to 0xffff0000. */
void fn_801B8B58(void)
{
    fn_8000D838(&lbl_8055E738);
    lbl_8055E740 = 0xffff0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801B8B58_0)(void) = fn_801B8B58;
#pragma force_active reset
