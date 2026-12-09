// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void fn_8000D838(void *arg0);
extern u8 lbl_8055FCA0;
extern s16 lbl_8055FCA8;
extern s16 renderTargetTextureId;
extern s16 lbl_8055FCAC;

#pragma push
#pragma scheduling 603
s32 fn_802CCB84(void) {
    fn_8000D838(&lbl_8055FCA0);
    lbl_8055FCA8 = 0x100;
    return renderTargetTextureId = 0x405, lbl_8055FCAC = 0x401, 0x405;
}
#pragma pop
