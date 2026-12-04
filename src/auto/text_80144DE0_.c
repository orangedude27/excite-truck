// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern void *lbl_8055E1D0;
extern s32 lbl_8055E1D8;
extern s32 lbl_8055E1DC;
extern s32 lbl_8042FB88[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
void fn_80144DE0(void) {
    s32 v;
    s32 *p;
    fn_8000D838(&lbl_8055E1D0);
    p = lbl_8042FB88 + 1;
    lbl_8042FB88[0] = 0;
    v = 0x7B;
    lbl_8042FB88[1] = v;
    lbl_8055E1D8 = 0xFFFF0000;
    lbl_8042FB88[2] = 0;
    lbl_8042FB88[3] = 0;
    lbl_8042FB88[4] = 0;
    lbl_8055E1DC = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
