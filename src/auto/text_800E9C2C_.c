// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sndDummyValue;
/* Static constructor (.ctors): zeroes the nw4r sound library's shared dummy value
 * sndDummyValue (s_sndDummy), the default target of several sound pointers. */
void initSndDummy(void) {
    sndDummyValue = 0;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800E9C2C_0)(void) = initSndDummy;
#pragma force_active reset
