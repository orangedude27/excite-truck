// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void fn_801312EC(void *, void *);
extern unsigned char lbl_80423040[];
extern unsigned char messageStrings[];
extern unsigned char lbl_8055E038;
extern unsigned int lbl_8055E040;
extern void *lbl_8055E050;
#pragma scheduling invalid_target
void fn_80131444(void)
{
  struct Copy29
  {
    unsigned int w[29];
  };
  struct Header
  {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
    unsigned int e;
  };
  unsigned char *base = lbl_80423040;
  unsigned char *strings = messageStrings;
  unsigned char *upper;
  struct Header *h = (struct Header *) base;
  upper = base + 0x10000;
  fn_8000D838(&lbl_8055E038);
  lbl_8055E050 = base + 0x14;
  h->a = 0;
  lbl_8055E040 = 0x7F000000;
  h->c = 0;
  h->b = 0x7B;
  h->d = 0;
h->b = 0x7B;
  h->e = 0;
h->b = 0x7B;
  fn_801312EC(upper - 0x3C18, strings + 0x340);
  fn_801312EC(upper - 0x3C0C, strings + 0x35C);
  fn_801312EC(upper - 0x3C00, strings + 0x37C);
  fn_801312EC(upper - 0x3BF4, strings + 0x3A0);
  fn_801312EC(upper - 0x3BE8, strings + 0x3BC);
  fn_801312EC(upper - 0x3BDC, strings + 0x3E0);
  fn_801312EC(upper - 0x3BD0, strings + 0x3FC);
  fn_801312EC(upper - 0x3BC4, strings + 0x418);
  fn_801312EC(upper - 0x3BB8, strings + 0x430);
  fn_801312EC(upper - 0x3BAC, strings + 0x450);
  fn_801312EC(upper - 0x3BA0, strings + 0x46C);
  fn_801312EC(upper - 0x3B94, strings + 0x48C);
  *((struct Copy29 *) ((base + 0x10000) - 0x3B88)) = *((struct Copy29 *) (strings + 0x124));
}
