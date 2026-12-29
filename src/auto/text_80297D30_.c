// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

__declspec(section ".sdata") extern char sStaticDtorRecord55F798[4];
__declspec(section ".sdata") extern float s_piQuarter;
__declspec(section ".sdata2") extern const float sPiQuarterConst; /* .sdata2 float pi/4 = 0.785398 */
extern void fn_8000D838(void *record);
#define registerStaticDtorRecord fn_8000D838 /* tag the record 0x31 and push it on gStaticDtorListHead */
#pragma push
#pragma scheduling on
#pragma opt_propagation off
/* Startup constructor of this auto unit (entry _ctor_fn_80297D30_0 in .ctors):
   pushes the 4-byte block at sStaticDtorRecord55F798 onto a static registration list
   (the registrar links the block in behind the gStaticDtorListHead chain head), then
   sets the shared s_piQuarter global to pi/4 (0.785398), a .sdata2 float constant. */
void initPiQuarterDefault55F7A0(void) {
    registerStaticDtorRecord(&sStaticDtorRecord55F798);
    s_piQuarter = sPiQuarterConst; /* pi/4 from .sdata2 */
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80297D30_0)(void) = initPiQuarterDefault55F7A0;
#pragma force_active reset
