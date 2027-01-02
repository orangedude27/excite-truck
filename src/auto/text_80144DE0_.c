// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern void *lbl_8055E1D0;
extern s32 lbl_8055E1D8;
extern s32 lbl_8055E1DC;
extern s32 lbl_8042FB88[];
void fn_8000D838(void *);

void initUnitStateDefaults4DE0(void) {
    fn_8000D838(&lbl_8055E1D0);
    lbl_8042FB88[0] = 0;
    lbl_8042FB88[1] = 0x7B;
    lbl_8055E1D8 = 0xFFFF0000;
    lbl_8042FB88[2] = 0;
    lbl_8042FB88[3] = 0;
    lbl_8042FB88[4] = 0;
    lbl_8055E1DC = 0x7F000000;
}
