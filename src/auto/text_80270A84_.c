// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char gCameraPitchState;
extern unsigned char lbl_8049A218[];
extern void zeroVec4(void);
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern float cameraPitchBlendBase, cameraPitchLimit, cameraPitchAngleB, cameraPitchAngleA;
extern float cameraPitchBlendBaseDefault, cameraPitchLimitDefault, cameraPitchAngleBDefault, cameraPitchAngleADefault;
#pragma scheduling invalid_target
/* Static initializer: resets gCameraPitchState state, copies default float
   parameters into cameraPitchBlendBase..cameraPitchAngleA, and constructs the 4-entry
   lbl_8049A218 array (0x10 bytes each) using zeroVec4. */
void initCameraPitchStatics(void) {
    fn_8000D838(&gCameraPitchState);
    cameraPitchBlendBase = cameraPitchBlendBaseDefault;
    cameraPitchLimit = cameraPitchLimitDefault;
    cameraPitchAngleB = cameraPitchAngleBDefault;
    cameraPitchAngleA = cameraPitchAngleADefault;
    fn_8002F53C(lbl_8049A218, zeroVec4, 0, 0x10, 4);
}
#pragma scheduling on
#include <types.h>
DECL_SECTION(".ctors") funcptr_t D_802ED498 = initCameraPitchStatics;
