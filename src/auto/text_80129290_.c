// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern int gHeapRingDtorRecord;
extern char gHeapRingVtable[];
extern void *gHeapRingPrimary[];
extern void *gHeapRingSecondary[];
#pragma scheduling 603
void initHeapRingAllocators(void) {
    fn_8000D838(&gHeapRingDtorRecord);
    gHeapRingPrimary[0] = gHeapRingVtable;
    gHeapRingSecondary[0] = gHeapRingVtable;
}
