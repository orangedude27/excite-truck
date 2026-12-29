// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(void *);
extern unsigned char sDtorRecord_8055F6D0;
extern float sStaticVec3_804B3220[3];
extern float sStaticVec3_804B322C[3];
extern float f_0_0;

/* Static constructor (.ctors): register the destructor record for sDtorRecord_8055F6D0 and reset two static 3-float vectors to zero. */
void initStaticVecGlobals(void) {
    fn_8000D838(&sDtorRecord_8055F6D0);
    sStaticVec3_804B3220[0] = f_0_0;
    sStaticVec3_804B3220[1] = f_0_0;
    sStaticVec3_804B3220[2] = f_0_0;
    sStaticVec3_804B322C[0] = f_0_0;
    sStaticVec3_804B322C[1] = f_0_0;
    sStaticVec3_804B322C[2] = f_0_0;
}
#include <types.h>
DECL_SECTION(".ctors") funcptr_t D_802ED4E0 = initStaticVecGlobals;
