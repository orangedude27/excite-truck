// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void*);
extern int lbl_8055EA70;
extern int lbl_8055EA78;
extern short lbl_8055EA7C;
extern short lbl_8055EA7E;
extern short lbl_8055EA80;
extern int lbl_8055EA84;
#pragma push
#pragma scheduling off
#pragma opt_propagation off
void fn_801E49E0(void) {
    fn_8000D838(&lbl_8055EA70);
    *(volatile short *)&lbl_8055EA7C = 0x100;
    *(volatile int *)&lbl_8055EA84 = 0x7F000000;
    *(volatile short *)&lbl_8055EA7E = 0x405;
    *(int *)&lbl_8055EA78 = 0xFFFF0000;
    *(volatile short *)&lbl_8055EA80 = 0x401;
}
#pragma opt_propagation reset
#pragma scheduling on
#pragma pop
