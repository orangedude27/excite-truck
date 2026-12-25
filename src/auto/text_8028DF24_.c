// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern double mslLog2(double);
extern int lbl_8055F708;
extern double lbl_80564418;
extern float lbl_8055F710;

#pragma push
#pragma scheduling off
void fn_8028DF24(void) {
#pragma scheduling off
    fn_8000D838(&lbl_8055F708);
    lbl_8055F710 = (float)mslLog2(lbl_80564418);
#pragma scheduling reset
}
#pragma pop
