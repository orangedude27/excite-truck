// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

void fn_8000C774(void) {
    extern void fn_8000D838(void *);
    extern unsigned char lbl_8055D3C0;
    extern unsigned int lbl_8034F5A0[];
    extern int lbl_8055D3C8;
    extern int lbl_8055D3CC;
    int initialValue;
    fn_8000D838(&lbl_8055D3C0);
    lbl_8034F5A0[0] = 0;
    initialValue = 0x7B;
    lbl_8034F5A0[1] = initialValue;
    lbl_8055D3C8 = 0xFFFF0000;
    lbl_8034F5A0[2] = 0;
    lbl_8034F5A0[3] = 0;
    lbl_8034F5A0[4] = 0;
    lbl_8055D3CC = 0x7F000000;
}
