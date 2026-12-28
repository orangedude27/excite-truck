// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E0E8[8];
extern int fn_8000D838(void*);
extern unsigned int lbl_8055E0F0;
extern unsigned int lbl_8055E0F4;
#pragma scheduling 603
/* .ctors initializer: registers the object at lbl_8055E0E8 with fn_8000D838,
     then stores its two 32-bit fields (0x7F000000 at E0F4, 0xFFFF0000 at E0F0). */
unsigned int initColorDefaults55E0E8(void) {
    unsigned int *p = &lbl_8055E0F0;
    fn_8000D838(&lbl_8055E0E8);
    p[1] = 0x7F000000;
    p[0] = 0xFFFF0000;
    return 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") unsigned int (* const _ctor_fn_80138BB0_0)(void) = initColorDefaults55E0E8;
#pragma force_active reset
