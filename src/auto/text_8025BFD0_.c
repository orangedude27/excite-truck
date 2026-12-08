// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *lbl_8055F388;
extern int lbl_8055F390;
extern float lbl_8055F39C;
extern float lbl_80563B38;
extern int lbl_80498E98[];
extern void fn_8000D838(void *);
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
extern void *lbl_8055F388;
extern int lbl_8055F390;
extern float lbl_8055F39C;
extern float lbl_80563B38;
extern int lbl_80498E98[];
extern void fn_8000D838(void *);
#pragma scheduling 603
void fn_8025BFD0(void) {
    int v;
    int *p;
    float *fp;
    fn_8000D838(&lbl_8055F388);
    p = lbl_80498E98 + 1;
    lbl_80498E98[0] = 0;
    v = 0x7B;
    lbl_80498E98[1] = v;
    lbl_80498E98[2] = 0;
    lbl_80498E98[3] = 0;
    lbl_80498E98[4] = 0;
    lbl_8055F390 = 0x7F000000;
    fp = &lbl_8055F39C;
    *fp = lbl_80563B38;
}
