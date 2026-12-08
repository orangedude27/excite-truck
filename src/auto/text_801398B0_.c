// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(void *);
extern unsigned char lbl_8055E118;
extern unsigned int lbl_8042F7A8[5];
extern unsigned int lbl_8055E120, lbl_8055E124, lbl_8055E128;

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
void fn_801398B0(void) {
    register unsigned int v;
    register unsigned int *p;
    fn_8000D838(&lbl_8055E118);
    p = lbl_8042F7A8;
    lbl_8042F7A8[0] = 0;
    v = 0x7B;
    p[1] = v;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    lbl_8055E124 = 0x7F000000;
    p = &lbl_8055E120;
    *p = 0xFFFF0000;
    p = &lbl_8055E128;
    *p = 0xFFFF0000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
