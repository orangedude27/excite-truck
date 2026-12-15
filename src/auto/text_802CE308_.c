// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern double __ieee754_tan(double);
extern unsigned char gDtorRecord;
extern int gRedConfigColor;
extern float lbl_8055FCD4;
extern double lbl_80564F68;
/* Static initializer: register the tracked node, set a config color, and cache
 * the tangent of a fixed angle as a float. */
void initRedColorAndTanCache(void) {
#define trackedNode  gDtorRecord
#define configColor  gRedConfigColor
#define tangentValue lbl_8055FCD4
#define tan          __ieee754_tan
#define angleRad     lbl_80564F68
#define RegisterNode fn_8000D838

    RegisterNode(&trackedNode);
    configColor = 0xFFFF0000;
    tangentValue = (float)tan(angleRad);

#undef trackedNode
#undef configColor
#undef tangentValue
#undef tan
#undef angleRad
#undef RegisterNode
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802CE308_0)(void) = initRedColorAndTanCache;
#pragma force_active reset
