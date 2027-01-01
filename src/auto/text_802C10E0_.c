// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int lbl_8055FB08;
extern float minSunElevationRadians;
extern const float lbl_80564E4C;
int fn_8000D838(int *);
#pragma opt_propagation on
#pragma opt_dead_assignments on
#pragma scheduling 750
void initSunElevation55FB08(void) {
    fn_8000D838(&lbl_8055FB08);
    minSunElevationRadians = 0.7853981852531433f;
}
