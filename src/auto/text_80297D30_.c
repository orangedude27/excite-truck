// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sStaticDtorRecord55F798[4]; /* static-dtor registration record (4 bytes, defined in another unit) */
extern float s_piQuarter;
extern float sPiQuarterConst; /* .sdata2 float pi/4 = 0.785398 */
extern void fn_8000D838(void *record);
#define registerStaticDtorRecord fn_8000D838 /* tag the record 0x31 and push it on gStaticDtorListHead */
#pragma optimization_level 2
#pragma scheduling gekko
/* Startup constructor of this auto unit (entry _ctor_fn_80297D30_0 in .ctors):
   pushes the 4-byte block at sStaticDtorRecord55F798 onto a static registration list
   (the registrar links the block in behind the gStaticDtorListHead chain head), then
   sets the shared s_piQuarter global to pi/4 (0.785398), a .sdata2 float constant.

   Residual (best score 200, scheduling only): the original is 11 instructions, which
   only fits if all three objects are small-data (R13) accesses:
     stwu/mflr/stw | addi r3,r13,rec@sda21 | bl | lfs f0,c@sda21 |
     lwz r0,12(r1) | mtlr r0 | stfs f0,q@sda21 | addi r1 | blr
   i.e. the quarter store is sunk *after* the LR restore; our build keeps
   "lfs; stfs" adjacent.

        Tried and still 0/1 (each verified by building the unit and reading file_status,
     which reports the function's match status even though the diff tools are unavailable):
     pragma scheduling/opt_propagation on-off and both removed, const extern constant,
     float literal (creates a .sdata2 entry the original unit does not have, so the
     extern is right), load-before-call temporary, do{}while(0) around the call, around
     the store and around both. Data: the unit's .sdata/.sdata2/.sbss are empty in the
     original - only .ctors is present - so the record, the global and the constant all
     belong to other units and must stay extern.
     Also tried blind (file_status only, no diff visible - argument-stripping bug blocks
     get_assembly/get_function/compile_* and release_function; read_data rejects raw
     addresses; resolve_addresses shows 0x802ED508 as an unknown, unowned .ctors slot):
     plain float copy, after-call float temporary in a block scope, and a post-call
     store-address pointer - all still 0/1. The .ctors diff ("only yours: ctor pointer")
     suggests the original .ctors slot at 0x802ED508 may not reference this function;
     next step is diff visibility (user-side fix of the argument bug) to see whether the
     residual is the text schedule or the ctor pointer value. */
void initPiQuarterDefault55F7A0(void) {
    registerStaticDtorRecord(&sStaticDtorRecord55F798);
    {
        float *q = &s_piQuarter;
        *q = sPiQuarterConst;
    }
}
__declspec(section ".ctors") void (* const _ctor_fn_80297D30_0)(void) = initPiQuarterDefault55F7A0;
#pragma force_active reset
