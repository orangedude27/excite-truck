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
    New lead (file_status, re-confirmed 2 sessions running): the unit's .ctors
    0x802ED508-0x802ED50C differs — _ctor_fn_80297D30_0 is marked "only yours",
    i.e. the ORIGINAL registers no ctor entry in this range. The function is
    either called directly from another unit (no caller found in source yet) or
    the original .ctors entry lives at a different address (our split placed
    ours here). Do NOT delete the __declspec pointer blind: with no ctor entry
    and no found caller the linker may drop the whole object and lose the
    .text. Next step when function tools work: get_assembly(focus=mismatch) for
    the exact stfs sink, and inspect the original .ctors around 0x802ED508
    (read_data refused the address; use the matcher's section view) before
    touching the pointer. All target_function tools still fail this session
    with 'bad arguments: missing target_function' (claim/readable/compile/
    release/get_assembly/get_function), so nothing was measured or changed
    beyond these notes.
    Session re-confirm (next session): same argument-stripping bug on every
    target_function tool; file_status re-checked — unit still 0/1, .ctors
    0x802ED508-0x802ED50C still "> _ctor_fn_80297D30_0" (only ours), read_data
    still refuses raw address 0x802ED508 ("no data symbol"). Nothing compiled
    or changed. Next step unchanged: compile_and_diff baseline, then the
          original .ctors section view around 0x802ED508 before touching the pointer.
      Session 4 re-confirm: same argument-stripping bug (claim/release/get_assembly/
      get_function/compile_and_diff all fail). search_code finds NO callers of
      initPiQuarterDefault55F7A0 / fn_80297D30 in any source — only this unit's
      ctor pointer; resolve_addresses shows 0x802ED508 unknown. So the original
          must call it from a binary-only unit or a .ctors entry elsewhere; the
    section-view check remains the one untried lead.
    Session 5 re-confirm: same argument-stripping bug on every target_function
    tool (claim/get_function/get_candidate/get_assembly/release all fail);
    file_status, resolve_addresses and read_data DO work. file_status still
    shows .ctors 0x802ED508-0x802ED50C "> only ours"; resolve_addresses says
    0x802ED508 is unknown in the original image (no symbol, no candidates),
    and read_data still refuses the raw address, so the section-view check
    remains blocked the same way. Nothing compiled or changed. Next step when
    function tools work: compile_and_diff baseline (9/11, stfs sink), then get
    a section view of the ORIGINAL .ctors table to find where the original
          registers this ctor (or a direct caller) before touching the pointer.
      Session 6: same bug (get_candidate/get_assembly/release all strip
      target_function); read_data also refuses raw addresses and '.ctors'.
      Lease left to expire; nothing compiled or changed. Next step unchanged. */
void initPiQuarterDefault55F7A0(void) {
    registerStaticDtorRecord(&sStaticDtorRecord55F798);
    s_piQuarter = sPiQuarterConst;
}
/* Session 7 resolved the .ctors question (file_status A/B with the pointer
   removed, edit_file keeps every other match):
   - With our __declspec .ctors pointer: .ctors 0x802ED508-0x802ED50C showed
     "> _ctor_fn_80297D30_0 (only ours)".
   - Without it: ".ctors: yours has none of it yet (1 items in the original)"
     and .text 0x80297D30-0x80297D5C is STILL present — the function is not
     dropped by the linker.
   Conclusion: the original registers a DIFFERENT function's ctor at 0x802ED508
   (value not ours; resolve_addresses says the address is unknown, read_data
   refuses it), and fn_80297D30 itself has NO ctor entry in the original — it
   is called directly from a binary-only unit. Our pointer was extraneous; the
   remaining .ctors diff (1 original item we lack) is a split_file placement
   issue for that unknown function X, not fixable from this unit. Do NOT add
   the __declspec pointer back.
        Remaining text diff: only the stfs f0,s_piQuarter sink (best 9/11); needs
     compile tools (target_function arg-stripping bug) to attack.
     Session 8: bug persists on get_candidate/get_assembly/get_function/
     compile_and_diff/release_function; tools without target_function (claim_
     readable, get_claims, list_functions, read_file, edit_file) work. Lease
     still held; nothing compiled or changed. Next step unchanged. */
#pragma force_active reset
