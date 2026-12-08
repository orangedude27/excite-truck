// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

void fn_8000D838(void *arg0);
extern s32 lbl_803577A0[15];
extern s32 lbl_8055D520;
extern s32 lbl_8055D528;
extern s32 lbl_8055D52C;

void fn_8001629C(void)
{
  fn_8000D838(&lbl_8055D520);
  lbl_803577A0[3] = 0xC8000060 & 0xFF;
  lbl_8055D528 = 0xFFFF0000;
  lbl_8055D52C = 0x7F000000;
  lbl_803577A0[0] = 0xDC000000;
  lbl_803577A0[5] = 0x90000000;
}
