// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(int*);
extern int lbl_8055E4C0;
extern int lbl_8055E4C8;
extern int lbl_8055E4CC;
#pragma scheduling on
void initColorDefaults55E4C0(void) {
    fn_8000D838(&lbl_8055E4C0);
    ((int *)&lbl_8055E4C8)[1] = 0xFFFF0000;
    lbl_8055E4C8 = 0x7F000000;
}
