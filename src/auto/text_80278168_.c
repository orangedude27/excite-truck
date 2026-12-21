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

void fn_80278168(void) {
    char *const base = cameraBlendRecords;
    fn_8000D838(lbl_8055F590);
    fn_8002F53C(base, noopBlendRec0Ctor, 0, 0x50, 4);
    fn_8002F53C(base + 0x188, noopBlendRecordCtor, 0, 0x48, 0x30);
    fn_8002F53C(base + 0xF08, initCameraObject, 0, 0x228, 4);
    fn_8002F53C(base + 0x17A8, noopMatrixElementInit, 0, 0x30, 4);
}
