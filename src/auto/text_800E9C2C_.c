// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *lbl_8055DE20;
/* Static constructor (.ctors): zeroes the nw4r sound library's shared dummy value
 * lbl_8055DE20 (s_sndDummy), the default target of several sound pointers. */
void initSndDummy(void) {
    lbl_8055DE20 = 0;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800E9C2C_0)(void) = initSndDummy;
#pragma force_active reset
