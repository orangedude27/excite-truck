// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055F798[4];
extern float lbl_8055F7A0;
extern float lbl_8056458C;
void fn_8000D838(void *);
#pragma push
#pragma scheduling 750
#pragma opt_propagation off
void initPiQuarterDefault55F7A0(void) {
    fn_8000D838(&lbl_8055F798);
    *(volatile float *)&lbl_8055F7A0 = 0.785398185253143310546875f;
}
#pragma pop
