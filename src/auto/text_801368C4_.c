#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern s32 lbl_8055E0B8;
extern s32 lbl_8055E0C0;
extern s32 lbl_8055E0C4;
void initColorDefaults55E0B8(void) {
    fn_8000D838(&lbl_8055E0B8);
    *(u64 *)&lbl_8055E0C0 = 0xFFFF00007F000000ULL;
}
