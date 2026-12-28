// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

__declspec(section ".sdata") extern char sMapMarkerUnitDtorRecord[];
extern unsigned int sMapMarkerDtorRecordDefaultWord;
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, int, int);
#define registerStaticDtorRecord fn_8000D838 /* tag the record 0x31 and push it on the global dtor chain */
#define constructGlobalObjectArray fn_8002F53C /* run the element ctor over a global array and register its destructor */
extern void __register_global_object(void *, void *, void *);
extern void noopVec3ElementInit(void);
extern void initMapMarkerRecord(void);
extern void freeMapMarkerRecordIfAllocated(void);
extern void freeMapMarkerRecordArray(void);
extern void initUnsetValues(void);
unsigned int sVec3Array[0x15 * 3] = { 0 };
unsigned int sMapMarkerDtor[3] = { 0 };
unsigned int sMapMarkerArray[0x10 * 5] = { 0 };
unsigned int sUnsetValueArray[4 * 0x12] = { 0 };
#pragma push
#pragma pool_data on
#pragma pool_strings off
#pragma readonly_strings off
/** Boot-time .ctors static initializer for the map-marker/stat-data unit: chains the unit's
 * destructor record, writes its default word, then constructs the global Vec3 (21), map-marker
 * (16 x 0x14) and unset-value (4 x 0x48) arrays with their element constructors (map markers also
 * get an element destructor) and registers the array's global destructor. The records are consumed
 * by the stats subsystem in the adjacent unit (text_8001B9D4_). */
void initMapMarkerAndStatStatics(void) {
    #pragma scheduling invalid_target
    registerStaticDtorRecord(sMapMarkerUnitDtorRecord);
    sMapMarkerDtorRecordDefaultWord = 0x7f000000;
    constructGlobalObjectArray(sVec3Array, noopVec3ElementInit, 0, 0xc, 0x15);
    constructGlobalObjectArray(sMapMarkerArray, initMapMarkerRecord, freeMapMarkerRecordIfAllocated, 0x14, 0x10);
    __register_global_object(0, freeMapMarkerRecordArray, sMapMarkerDtor);
    constructGlobalObjectArray(sUnsetValueArray, initUnsetValues, 0, 0x48, 4);
}
#pragma pop

#pragma force_active on
/* .ctors entry: run this unit's static initializer at boot. */
__declspec(section ".ctors") void (* const _ctor_fn_8001B92C_0)(void) = initMapMarkerAndStatStatics;
#pragma force_active reset
