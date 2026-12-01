// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern void fn_8000D838(void *);

/* Small-data sentinel halfwords and word slots initialized by this sinit. */
extern s16 lbl_8055F320;
extern s16 lbl_8055F322;
extern s16 lbl_8055F324;
extern s32 lbl_8055F328;
extern s32 lbl_8055F32C;
extern s32 lbl_80498DF0[];
extern void *lbl_8055F318;

#pragma opt_propagation off
#pragma opt_dead_assignments off
void fn_80257214(void) {
    s32 v;
    s32 *p;
    fn_8000D838(&lbl_8055F318);
    p = lbl_80498DF0 + 1;
    lbl_8055F322 = 0x405;
    lbl_8055F320 = 0x100;
    v = 0x7B;
    p[0] = v;
    lbl_80498DF0[0] = 0;
    lbl_80498DF0[2] = 0;
    lbl_80498DF0[3] = 0;
    lbl_80498DF0[4] = 0;
    lbl_8055F324 = 0x401;
    lbl_8055F328 = 0xFFFF0000;
    lbl_8055F32C = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
