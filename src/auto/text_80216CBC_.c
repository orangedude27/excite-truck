// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>

void fn_8000D838(void *arg0);
extern char lbl_8055EF60[4];
extern int lbl_804908B0[];
extern u32 lbl_8055EF68;
extern u32 lbl_8055EF6C;

#pragma cplusplus on
void fn_80216CBC(void)
{
  int *p;
  fn_8000D838(lbl_8055EF60);
  p = lbl_804908B0;
  p[1] = 0x7B;
  lbl_804908B0[0] = 0;
  lbl_8055EF68 = 0xFFFF0000 & 0xFFFFu;
  p[2] = 0;
  p[3] = 0;
  p[4] = 0;
  lbl_8055EF6C = 0x7F000000;
}
#pragma cplusplus reset
