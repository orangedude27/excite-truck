// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char gCameraPitchDtorRecord;
extern unsigned char cameraPitchCurveTable[];
extern void zeroVec4(void);
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern float cameraPitchBlendBase, cameraPitchLimit, cameraPitchAngleB, cameraPitchAngleA;
extern float cameraPitchBlendBaseDefault, cameraPitchLimitDefault, cameraPitchAngleBDefault, cameraPitchAngleADefault;
#define pushStaticDtorRecord fn_8000D838
#define constructArrayElements fn_8002F53C
#pragma scheduling invalid_target
/* .ctors initializer for the camera-pitch module: register the module's static
   dtor record, load the default pitch angles/limit, and zero-fill the 4-entry
   cameraPitchCurveTable (0x10-byte entries) with zeroVec4. */
void initCameraPitchStatics(void) {
    pushStaticDtorRecord(&gCameraPitchDtorRecord);
    cameraPitchBlendBase = cameraPitchBlendBaseDefault;
    cameraPitchLimit = cameraPitchLimitDefault;
    cameraPitchAngleB = cameraPitchAngleBDefault;
    cameraPitchAngleA = cameraPitchAngleADefault;
    constructArrayElements(cameraPitchCurveTable, zeroVec4, 0, 0x10, 4);
}
#pragma scheduling on
#include <types.h>
DECL_SECTION(".ctors") funcptr_t D_802ED498 = initCameraPitchStatics;
