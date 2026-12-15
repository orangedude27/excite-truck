// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern unsigned char sTrackedDtorNode;
extern float gEmptyHelper[3];
extern float lbl_8056305C;
/* Register the tracked static node and clear the global direction vector to zero. */
void ctorInitEmptyHelper(void) {
#define trackedNode     sTrackedDtorNode
#define globalDirection gEmptyHelper
#define zeroFloat       lbl_8056305C
#define RegisterNode    fn_8000D838

    RegisterNode(&trackedNode);
    globalDirection[0] = zeroFloat;
    globalDirection[1] = zeroFloat;
    globalDirection[2] = zeroFloat;

#undef trackedNode
#undef globalDirection
#undef zeroFloat
#undef RegisterNode
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802021DC_0)(void) = ctorInitEmptyHelper;
#pragma force_active reset
