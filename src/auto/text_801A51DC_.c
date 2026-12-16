#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int fn_8000D838(void *);
extern s32 sShapeDebugDtorRecord;
extern s32 gShapeBeamColor;
extern s32 gShapeBeamColor2;
/* Register this subsystem's static-destructor node (sShapeDebugDtorRecord) and reset its two state words to the 0xFFFF0000 sentinel. */
void initShapeDebugBeam(void) {
    fn_8000D838(&sShapeDebugDtorRecord);
    gShapeBeamColor = 0xFFFF0000;
    gShapeBeamColor2 = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801A51DC_0)(void) = initShapeDebugBeam;
#pragma force_active reset
