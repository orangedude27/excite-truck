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
/* Unit .ctors initializer for the race-state block: chains this unit's
   static-destructor record (sRaceStateDtorRecord) onto the global dtor list,
   points sRaceState at the session-mode block, and writes the two 32-bit
   defaults the race state reads (lbl_8055D33C = 0x7F000000, lbl_8055D338 =
   0xFFFF0000; no other C code references them). */ void initRaceStateDefaults(void) {
    fn_8000D838(&sRaceStateDtorRecord);
    sRaceState = sSessionModeBlock;
    lbl_8055D33C = 0x7F000000;
    lbl_8055D338 = 0xFFFF0000;
}
#pragma pop
