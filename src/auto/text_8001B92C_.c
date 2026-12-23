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
struct Vec3Elem_8001B92C { unsigned int a, b, c; };
struct MapMarkerDtor_8001B92C { unsigned int a, b, c; };
struct MapMarker_8001B92C { unsigned int a, b, c, d, e; };
struct UnsetVal_8001B92C { unsigned int data[0x12]; };
struct Vec3WithDtor_8001B92C {
    struct Vec3Elem_8001B92C vec3Array[0x15];
    struct MapMarkerDtor_8001B92C mapMarkerDtor;
};
static struct Vec3WithDtor_8001B92C sVec3AndDtor;
static struct MapMarker_8001B92C sMapMarkerArray[0x10];
static struct UnsetVal_8001B92C sUnsetValueArray[4];
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
void fn_8001B92C(void) {
    fn_8000D838(lbl_8055D5A8);
    lbl_8055D5B0 = 0x7f000000;
    fn_8002F53C(sVec3AndDtor.vec3Array, noopVec3ElementInit, 0, 0xc, 0x15);
    fn_8002F53C(sMapMarkerArray, initMapMarkerRecord, freeMapMarkerRecordIfAllocated, 0x14, 0x10);
    __register_global_object(0, freeMapMarkerRecordArray, &sVec3AndDtor.mapMarkerDtor);
    fn_8002F53C(sUnsetValueArray, initUnsetValues, 0, 0x48, 4);
}
#pragma pop
