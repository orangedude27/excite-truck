// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(const char *);                     /* tag the record and push it on the global static-destructor chain */
extern void fn_8002F53C(void *, void (*)(void), int, int, int); /* call ctor once per element over an array block */
#define registerStaticDtorRecord fn_8000D838
#define constructArrayElements   fn_8002F53C
extern void noopBlendRec0Ctor(void);      /* no-op ctor for the four 0x50-byte camera-blend records */
extern void noopBlendRecordCtor(void);    /* no-op ctor for the 0x48-byte records */
extern void initCameraObject(void);       /* initializes one 0x228-byte camera object */
extern void noopMatrixElementInit(void);  /* no-op ctor for the 0x30-byte matrix elements */
__declspec(section ".sdata") extern char sUnitStaticDtorRecord_80278168_[];
/* The four arrays below are the original's .bss camera-blend region, kept file-local so the
 * linker keeps packing them at 0x8049FD58 (they are the original's cameraBlendRecords 0x140 +
 * lbl_8049FE98 0x48 + cameraEntryTable 0xD80 + lbl_804A0C60 0x960; renaming them to those
 * globals shifts the placement and breaks the match until a .bss data unit defines the whole
 * region, which text_80276068_.c's externs refer to). */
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

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80278168_0)(void) = constructCameraBlendGlobalArrays;
#pragma force_active reset
