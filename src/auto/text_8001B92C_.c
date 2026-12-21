// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

__declspec(section ".sdata") extern char lbl_8055D5A8[];
extern unsigned int lbl_8055D5B0;
extern char lbl_803582C0[];
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, int, int);
extern void __register_global_object(void *, void *, void *);
extern void noopVec3ElementInit(void);
extern void initMapMarkerRecord(void);
extern void freeMapMarkerRecordIfAllocated(void);
extern void freeMapMarkerRecordArray(void);
extern void initUnsetValues(void);
#pragma opt_propagation off
void fn_8001B92C(void) {
    #pragma scheduling off
    register char *base asm("r31") = lbl_803582C0;
    #pragma scheduling 603
    fn_8000D838(lbl_8055D5A8);
    lbl_8055D5B0 = 0x7f000000;
    fn_8002F53C(base + 0, noopVec3ElementInit, 0, 0xc, 0x15);
    fn_8002F53C(base + 0x108, initMapMarkerRecord, freeMapMarkerRecordIfAllocated, 0x14, 0x10);
    __register_global_object(0, freeMapMarkerRecordArray, base + 0xfc);
    fn_8002F53C(base + 0x248, initUnsetValues, 0, 0x48, 4);
}
