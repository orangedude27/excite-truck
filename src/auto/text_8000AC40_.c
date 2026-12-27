// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *sTrackEffectDtorRecord;
extern s32 lbl_8055D3A8;
extern s32 lbl_8055D3AC;
extern s32 gTrackEffectNames[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Unit .ctors initializer for the track-effect state block: chains the
   sTrackEffectDtorRecord onto the global dtor list, clears the gTrackEffectNames
   table (word 1 keeps the 0x7B header) and writes the 0xFFFF0000 / 0x7F000000
   defaults into lbl_8055D3A8 / lbl_8055D3AC. */ void initTrackEffectState(void)
{
  register char c asm("r0");
  s32 v;
  s32 *p;
  fn_8000D838(&sTrackEffectDtorRecord);
  p = gTrackEffectNames + 1;
  gTrackEffectNames[0] = 0;
  v = 0x7B;
  gTrackEffectNames[1] = v;
  c = 0xFFFF0000;
  *((volatile int *) (&lbl_8055D3A8)) = c;
  gTrackEffectNames[2] = 0;
  gTrackEffectNames[3] = 0;
  gTrackEffectNames[4] = 0;
  lbl_8055D3AC = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on
