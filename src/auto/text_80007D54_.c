// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern int lbl_8055D330;
extern int lbl_8055D338;
extern int lbl_8055D33C;
extern void *sRaceState;
extern char lbl_8034EE84[];
#pragma push
#pragma processor 750
#pragma scheduling on
void fn_80007D54(void) {
    fn_8000D838(&lbl_8055D330);
    sRaceState = lbl_8034EE84;
    lbl_8055D33C = 0x7F000000;
    lbl_8055D338 = 0xFFFF0000;
}
#pragma pop
