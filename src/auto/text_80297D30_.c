// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sStaticDtorRecord55F798[4]; /* static-dtor registration record (4 bytes, defined in another unit) */
extern float s_piQuarter;
extern float sPiQuarterConst; /* .sdata2 float pi/4 = 0.785398 */
extern void fn_8000D838(void *record);
#define registerStaticDtorRecord fn_8000D838 /* tag the record 0x31 and push it on gStaticDtorListHead */
#pragma push
#pragma scheduling on
#pragma opt_propagation off
/* Startup constructor of this auto unit (entry _ctor_fn_80297D30_0 in .ctors):
   pushes the 4-byte block at sStaticDtorRecord55F798 onto a static registration list
   (the registrar links the block in behind the gStaticDtorListHead chain head), then
   sets the shared s_piQuarter global to pi/4 (0.785398), a .sdata2 float constant.

   Residual (best score 200, scheduling only): the original is 11 instructions, which
   only fits if all three objects are small-data (R13) accesses:
     stwu/mflr/stw | addi r3,r13,rec@sda21 | bl | lfs f0,c@sda21 |
     lwz r0,12(r1) | mtlr r0 | stfs f0,q@sda21 | addi r1 | blr
   i.e. the quarter store is sunk *after* the LR restore; our build keeps
   "lfs; stfs" adjacent. Tried: pragma scheduling/opt_propagation on-off,
   const/volatile globals, pointer temporaries - all stay at 200. */
void initPiQuarterDefault55F7A0(void) {
    do {
        registerStaticDtorRecord(&sStaticDtorRecord55F798);
        s_piQuarter = sPiQuarterConst;
    } while (0);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80297D30_0)(void) = initPiQuarterDefault55F7A0;
#pragma force_active reset
