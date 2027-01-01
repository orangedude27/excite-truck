// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern int gHeapRingDtorRecord;
extern char gHeapRingVtable[];
extern void *gHeapRingPrimary[];
extern void *gHeapRingSecondary[];
#pragma scheduling 603
/* Static initializer for the debug heap rings: registers the shutdown destructor
   record gHeapRingDtorRecord with the static-dtor registrar (fn_8000D838), then
   installs the ring-allocator vtable (gHeapRingVtable: MemRingInit/MemDumpRing/
   MemRingAlloc/freeRingHeapBlock/...) into both HeapRingControl blocks so the
   primary and secondary rings allocate through the tagged ring heap. */
void initHeapRingAllocators(void) {
    fn_8000D838(&gHeapRingDtorRecord);
    gHeapRingPrimary[0] = gHeapRingVtable;
    gHeapRingSecondary[0] = gHeapRingVtable;
}
