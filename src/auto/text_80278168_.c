// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(const char *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern void noopBlendRec0Ctor(void);
extern void noopBlendRecordCtor(void);
extern void initCameraObject(void);
extern void noopMatrixElementInit(void);
extern char cameraBlendRecords[];
__declspec(section ".sdata") extern char lbl_8055F590[];
static char sBlendArr0[0x188];
static char sBlendArr1[0xD80];
static char sBlendArr2[0x8A0];
static char sBlendArr3[0xC0];

#pragma push
#pragma pool_data on
void constructCameraBlendGlobalArrays(void) {
    fn_8000D838(lbl_8055F590);
    fn_8002F53C(sBlendArr0, noopBlendRec0Ctor, 0, 0x50, 4);
    fn_8002F53C(sBlendArr1, noopBlendRecordCtor, 0, 0x48, 0x30);
    fn_8002F53C(sBlendArr2, initCameraObject, 0, 0x228, 4);
    fn_8002F53C(sBlendArr3, noopMatrixElementInit, 0, 0x30, 4);
}
#pragma pop
