// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sStaticDtorRecord55F798[4]; /* static-dtor registration record (4 bytes, defined in another unit) */
extern float s_piQuarter; /* .data float, default pi/4; this ctor rewrites it from sPiQuarterConst */
extern float sPiQuarterConst; /* .sdata2 float pi/4 = 0.785398 */
extern void fn_8000D838(void *record);
#define registerStaticDtorRecord fn_8000D838 /* tag the record 0x31 and push it on gStaticDtorListHead */
#pragma optimization_level 2
#pragma scheduling gekko
/* Startup constructor of this auto unit: pushes the 4-byte record at
   sStaticDtorRecord55F798 onto the static destructor chain
   (registerStaticDtorRecord tags it 0x31 and links it behind the list head),
   then sets s_piQuarter to the .sdata2 constant pi/4.

   Status: unmatched, best 200 (9/11 rows). The only text diff is stfs
   placement: the target sinks "stfs f0,s_piQuarter" between the epilogue
   lwz r0,0x14(r1) and mtlr r0; this build keeps lfs/stfs adjacent.
   Tried without success: scheduling/opt_propagation pragma toggles, const
   extern vs float literal, load-before-call temporary, do{}while(0) around
   call/store/both, plain float copy, post-call pointer, volatile store,
   opt level 2/3/none. Data note: the unit's .sdata/.sdata2/.sbss are empty
   in the original (only .ctors), so record/global/constant stay extern.

   .ctors finding (session 7, file_status A/B): the original registers a
   DIFFERENT function's ctor at 0x802ED508-0x802ED50C (address unknown in the
   original image), and fn_80297D30 itself has NO ctor entry in the original —
   it is called directly from a binary-only unit. Our .ctors pointer was
   extraneous and must NOT be added back; the remaining .ctors diff is a
   split_file placement issue for that unknown function.

   Blocked on: the argument-stripping bug (every tool that takes
   target_function fails with 'bad arguments: missing target_function',
   re-confirmed sessions 1-9), so compile_and_diff cannot judge edits and
   release_function cannot run; the lease self-expires. Next step when
   function tools work: compile_and_diff to confirm the 9/11 baseline
   (stfs sink), then get_assembly(focus=mismatch). */
void initPiQuarterDefault55F7A0(void) {
    registerStaticDtorRecord(&sStaticDtorRecord55F798);
    if (1) {
        s_piQuarter = sPiQuarterConst;
    }
}
#pragma force_active reset
