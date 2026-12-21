// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char lbl_8055FB20;
extern char gTreeHitRecords[];
extern void noOpTreeHitRecordCtor(void);
extern char lbl_8032CEB4[];
extern char lbl_8032DB08[];
extern char lbl_8034AF48[];
extern int gTreeHitListener;
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
void fn_802C1BB4(void) {
  volatile int *p;
  int ceb4;
  unsigned short db08;
  int af48;
  fn_8000D838(&lbl_8055FB20);
  fn_8002F53C(gTreeHitRecords, noOpTreeHitRecordCtor, 0, 0x48, 8);
  db08 = (int) lbl_8032DB08;
  af48 = (int) lbl_8034AF48;
  p = (volatile int *) (&gTreeHitListener);
  p[0] = (ceb4 = (int) lbl_8032CEB4);
  p[1] = db08;
  p[1] = af48 + 0x14;
  p[0] = (int) lbl_8034AF48;
}
