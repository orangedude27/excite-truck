// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern int sRaceStateDtorRecord;
extern int lbl_8055D338;
extern int lbl_8055D33C;
extern void *sRaceState;
extern char sSessionModeBlock[];
#pragma push
#pragma scheduling off
void initRaceStateDefaults(void) {
    fn_8000D838(&sRaceStateDtorRecord);
    sRaceState = sSessionModeBlock;
    lbl_8055D33C = 0x7F000000;
    lbl_8055D338 = 0xFFFF0000;
}
#pragma pop
