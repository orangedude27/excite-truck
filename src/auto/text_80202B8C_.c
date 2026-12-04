// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(void *);
extern int lbl_804888B8[5];
extern int lbl_8055ECB0;
extern int lbl_8055ECB8;
extern int lbl_8055ECBC;

void fn_80202B8C(void) {
    int *p;
    int v;
    fn_8000D838(&lbl_8055ECB0);
    p = lbl_804888B8;
    p[0] = 0;
    p[1] = 0x7B;
    v = 0xFFFF0000;
    lbl_8055ECB8 = v;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    v = 0x7F000000;
    lbl_8055ECBC = v;
}
