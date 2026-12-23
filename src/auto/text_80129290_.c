// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern int lbl_8055DF78;
extern char lbl_8032A4B8[];
extern void *gHeapRingPrimary[];
extern void *gHeapRingSecondary[];
#pragma scheduling 603
void fn_80129290(void) {
    void *v;
    fn_8000D838(&lbl_8055DF78);
    v = lbl_8032A4B8;
    gHeapRingSecondary[0] = v;
    gHeapRingPrimary[0] = v;
}
