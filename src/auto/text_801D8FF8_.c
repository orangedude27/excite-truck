// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct Obj801D8FF8 {
    void *link;
    int unk_04;
    int unk_08;
} Obj801D8FF8;

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void destroyGlobalObject(void);
unsigned int lbl_804422D8[5] = {0};
static unsigned int sPad_804422EC[9] = {0};
static float sValues_80442310[34] = {0};
static unsigned int sDtorLink_80442398[3] = {0};
static unsigned int sGlobalObj_804423A4[3 + 0x40] = {0};
extern int lbl_8055E948;
extern int lbl_8055E950;
extern float lbl_80562B24;
extern float f32Zero;
void fn_801D8FF8(void)
{
  unsigned int *const base = (unsigned int *)lbl_804422D8;
  Obj801D8FF8 *obj;
  float *values;
  fn_8000D838(&lbl_8055E948);
  obj = (Obj801D8FF8 *)((unsigned char *)base + 0xCC);
  values = (float *)((unsigned char *)base + 0x38);
  base[0] = 0;
  base[1] = 0x7B;
  base[2] = 0;
  base[3] = 0;
  base[4] = 0;
  lbl_8055E950 = 0x7F000000;
  values[0] = lbl_80562B24;
  values[1] = f32Zero;
  obj->link = (unsigned char *)obj + 0x0C;
  obj->unk_08 = 0x40;
  obj->unk_04 = 0;
  __register_global_object(obj, destroyGlobalObject, (unsigned char *)base + 0xC0);
}
