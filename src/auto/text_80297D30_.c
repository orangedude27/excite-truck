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
   pushes the 4-byte record at sStaticDtorRecord55F798 onto the static
   destructor chain (fn_8000D838 tags it 0x31 and links it behind the list
   head), then sets s_piQuarter to the .sdata2 constant pi/4.

   Status: unmatched, best 200 (9/11 rows). The only text diff is stfs
   placement: the target sinks "stfs f0,s_piQuarter" between the epilogue
   lwz r0,0x14(r1) and mtlr r0; this build keeps lfs/stfs adjacent.
   Tried without success: scheduling/opt_propagation pragma toggles, const
   extern vs float literal, load-before-call temporary, do{}while(0) around
   call/store/both, plain float copy, post-call pointer, volatile store,
   opt level 2/3/none. Data note: the unit's .sdata/.sdata2/.sbss are empty
   in the original (only .ctors), so record/global/constant stay extern.
       Blocked on: argument-stripping bug (all target_function tools fail), so
    blind edit_file variants cannot be judged and release_function cannot
    run; the lease self-expires. Next step when unblocked: compile_and_diff
    to confirm the 9/11 baseline, then attack the stfs sink.
    New lead (file_status, unverified): the unit's .ctors 0x802ED508-0x802ED50C
    differs with the _ctor_fn_80297D30_0 pointer marked "only yours" — the
    original may not register a ctor entry here (function possibly called
    directly). Check the original's .ctors before keeping the __declspec
    pointer; a missing/extra ctor entry could also explain layout residuals. */
void initPiQuarterDefault55F7A0(void) {
    registerStaticDtorRecord(&sStaticDtorRecord55F798);
    s_piQuarter = sPiQuarterConst;
}
__declspec(section ".ctors") void (* const _ctor_fn_80297D30_0)(void) = initPiQuarterDefault55F7A0;
#pragma force_active reset
