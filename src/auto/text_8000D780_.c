// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern void fn_8000D838(void *);
extern s32 lbl_8034F610[];
extern s32 lbl_8055D3F0;
extern u32 lbl_8055D3F8;
extern u32 lbl_8055D3FC;

/* Unit .ctors initializer, same shape as initRaceStateDefaults: chains this
   unit's destructor record (lbl_8055D3F0) onto the global dtor list, clears the
   lbl_8034F610 table (word 1 = 0x7B header) and writes the 0xFFFF0000 /
   0x7F000000 defaults into lbl_8055D3F8 / lbl_8055D3FC. */ void initUnitStateDefaultsD780(void) {
    int v;
    fn_8000D838(&lbl_8055D3F0);
    ((volatile u32 *)lbl_8034F610)[0] = 0;
    v = 0x7B;
    ((volatile u32 *)lbl_8034F610)[1] = v;
    *(volatile u32 *)&lbl_8055D3F8 = 0xFFFF0000;
    ((volatile u32 *)lbl_8034F610)[2] = 0;
    ((volatile u32 *)lbl_8034F610)[3] = 0;
    ((volatile u32 *)lbl_8034F610)[4] = 0;
    *(volatile u32 *)&lbl_8055D3FC = 0x7F000000;
}
