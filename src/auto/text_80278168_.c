// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(const char *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern void noopBlendRec0Ctor(void);
extern void noopBlendRecordCtor(void);
extern void initCameraObject(void);
extern void noopMatrixElementInit(void);
extern char cameraBlendRecords[];
__declspec(section ".sdata") extern char sUnitStaticDtorRecord_80278168_[];
static char sBlendArr0[0x188];
static char sBlendArr1[0xD80];
static char sBlendArr2[0x8A0];
static char sBlendArr3[0xC0];

#pragma push
#pragma pool_data on
void constructCameraBlendGlobalArrays(void) {
    /* Global-constructor (.ctors) entry: register a static-destructor record, then build the
     * camera-blend (x4), camera-object (x4) and matrix-element (x4) record arrays via the
     * array-initializer helper. */
    registerStaticDtorRecord(sUnitStaticDtorRecord_80278168_);
    constructArrayElements(sBlendArr0, noopBlendRec0Ctor, 0, 0x50, 4);
    constructArrayElements(sBlendArr1, noopBlendRecordCtor, 0, 0x48, 0x30);
    constructArrayElements(sBlendArr2, initCameraObject, 0, 0x228, 4);
    constructArrayElements(sBlendArr3, noopMatrixElementInit, 0, 0x30, 4);
}
#pragma pop
