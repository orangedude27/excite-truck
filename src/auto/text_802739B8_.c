// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma push
#pragma scheduling 603
extern char gRegionGroups[];
extern float lbl_8055F538;
extern float gEffectAngleMinRad, gEffectAngleMaxRad, lbl_8055F560;
extern float lbl_80563FA0, lbl_80563FA4, lbl_80563F9C;
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, int, int);
extern void __register_global_object(int, void *, void *);
extern void initCameraDefRecord(void);
extern void safeDeleteObject17(void);
extern void deleteCameraDefs(void);
extern void newCameraTypeRecord(void);
extern void initCameraSlotRecord(void);
extern void safeDeleteObject16(void);
extern void destroyCameraSlotTable(void);
#pragma push
#pragma scheduling generic
#pragma opt_propagation off
void fn_802739B8(void) {
    char *base = gRegionGroups;
    fn_8000D838(&lbl_8055F538);
    gEffectAngleMinRad = lbl_80563FA0;
    gEffectAngleMaxRad = lbl_80563FA4;
    fn_8002F53C(base + 0x70, initCameraDefRecord, safeDeleteObject17, 0x60, 0xC8);
    __register_global_object(0, deleteCameraDefs, base + 0x64);
    fn_8002F53C(base + 0x4B70, newCameraTypeRecord, 0, 0x60, 0x20);
    fn_8002F53C(base + 0x5780, initCameraSlotRecord, safeDeleteObject16, 0x1C, 0x20);
    __register_global_object(0, destroyCameraSlotTable, base + 0x5770);
    lbl_8055F560 = lbl_80563F9C;
}
