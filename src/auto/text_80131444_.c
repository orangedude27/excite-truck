// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void initLocalizedMessage(void *, void *);
extern unsigned char lbl_80423040[];
extern unsigned char messageStrings[];
extern unsigned char lbl_8055E038;
extern unsigned int lbl_8055E040;
extern void *gLocaleInfo;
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
static inline void copy29(struct Copy29 *d, const struct Copy29 *s)
{
  *d = *s;
}
static inline void initHeaderTail(struct Header *h)
{
  h->b = 0x7B;
  h->c = 0;
  h->d = 0;
  h->e = 0;
}
#pragma push
#pragma opt_propagation off
#pragma scheduling 603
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
  unsigned char *upper;
  unsigned char *base = lbl_80423040;
  unsigned char *strings = messageStrings;
  struct Header *h;
  struct Copy29 *dst;
  struct Copy29 *src;
  upper = base + 0x10000;
  fn_8000D838(&lbl_8055E038);
  gLocaleInfo = base + 0x14;
  *(unsigned int *)base = 0;
  h = (struct Header *)(base + 0);
  h->b = 0x7B;
  h->c = 0;
  h->d = 0;
  h->e = 0;
  lbl_8055E040 = 0x7F000000;
  initLocalizedMessage(upper - 0x3C18, strings + 0x340);
  initLocalizedMessage(upper - 0x3C0C, strings + 0x35C);
  initLocalizedMessage(upper - 0x3C00, strings + 0x37C);
  initLocalizedMessage(upper - 0x3BF4, strings + 0x3A0);
  initLocalizedMessage(upper - 0x3BE8, strings + 0x3BC);
  initLocalizedMessage(upper - 0x3BDC, strings + 0x3E0);
  initLocalizedMessage(upper - 0x3BD0, strings + 0x3FC);
  initLocalizedMessage(upper - 0x3BC4, strings + 0x418);
  initLocalizedMessage(upper - 0x3BB8, strings + 0x430);
  initLocalizedMessage(upper - 0x3BAC, strings + 0x450);
  initLocalizedMessage(upper - 0x3BA0, strings + 0x46C);
  initLocalizedMessage(upper - 0x3B94, strings + 0x48C);
  dst = (struct Copy29 *)(upper - 0x3B88);
  src = (struct Copy29 *)(strings + 0x124);
  *dst = *src;
}
#pragma pop
