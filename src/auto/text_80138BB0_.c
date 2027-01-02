// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E0E8[8];          /* this unit's 8-byte static-destructor record (.sbss) */
extern void fn_8000D838(void *record);
#define registerStaticDtorRecord fn_8000D838 /* tag the record 0x31 and push it on the global dtor chain */
extern unsigned int staticDtorListEnd;
extern unsigned int lbl_8055E0F4;
#pragma scheduling 603
#define STATIC_DTOR_LIST_END  0xFFFF0000 /* "not on the dtor list" marker / ctor return value */
#define END_OF_TABLE_SENTINEL 0x7F000000 /* list/table terminator (float 1.7e38) */
/* NOTE (next agent): unit is NonMatching; two open issues.
   1) .text: post-RA scheduling wall. Target shares one r3=0xffff between
      `stw r3,8055E0F0` and the return, with `lwz r0,0x14(r1)` slotted between;
      MWCC materializes 0xffff twice. Best score 101 is the pointer form, which is
      SEMANTICALLY WRONG (MWCC DCEs the p[1] store; the object never writes
      lbl_8055E0F4). Valid two-store forms score 405-406; remaining local-repair
      families on 5f9002a9fd86b6678c63: 0 — do not retry unchanged families.
      Untested lead: force store order with
      `*(volatile unsigned int *)&staticDtorListEnd = STATIC_DTOR_LIST_END;`
      written BEFORE `lbl_8055E0F4 = END_OF_TABLE_SENTINEL;` (target wants the F4
      store first), or `#pragma scheduling off` around the two stores.
      Exact target schedule (m2c-screen/functions/2148764592/comparison.json):
      bl fn_8000D838 / lis r0,0x7f00 / stw r0,lbl_8055E0F4 / lwz r0,0x14(r1) /
      lis r3,0xffff / stw r3,lbl_8055E0F0 / mtlr r0 / blr -- r3 (0xffff) is the
      return value too, one materialization; F4 store comes BEFORE the LR restore.
      Untested: `unsigned int v = STATIC_DTOR_LIST_END;
      staticDtorListEnd = v; return v;` to force the single materialization.
   2) .ctors: file_status says ".ctors differs (< the original's, missing from
      yours; > only yours: _ctor_fn_80138BB0_0; | different)" — the original HAS a
      word at 0x802ED188 whose value differs from this function pointer. Siblings
      D_802ED184 (text_80137D50_) and D_802ED18C (text_8013903C_) are matched; only
      this slot is unverified. resolve_addresses (kind=unknown) and read_data ("no
      data symbol") cannot see the raw address — a working get_assembly is required
      to read it before keeping or dropping _ctor_fn_80138BB0_0.
   Harness bug (re-verified again this session, proposal #4294968178): every
   function-scoped tool strips required target_function (get_candidate,
   try_local_repairs re-verified live), so release_function cannot release this
   lease and no compile is possible; claim/claim_readable are refused by the
   lease.    lease (expires_at moved 1798824731 -> 1798825144 after a claim_function call), so
   do NOT call claim_function/claim_readable while holding it — polling may renew the
   lease; only time releases it. After the harness fix: compile_and_diff from the 406
   baseline (77fb4735b25b) and settle the .ctors word. */
/* TOOL STATE (re-verified again, later session): get_candidate, release_function
   (move_on + token) and claim_readable all still fail/refuse; lease on
   registerDtor_8055E0E8 (expires_at 1798875543) held the session's only claim,
   claim_readable and claim_mod confirmed nothing else claimable; docs/facts all
   current. No compile possible; next session: retry release once the lease has
   expired, then claim_readable.
   Older TOOL STATE (re-verified next session): release_function(move_on) still fails
   with "bad arguments: missing target_function"; claim_readable is refused while
   the lease is held and does NOT renew it (expires_at unchanged across polls), so
   only waiting for expires_at releases the lease. The target_function-stripping bug still stands
   (release_function/get_assembly/claim_readable all fail), so the lease expired
   on its own and claim_readable was refused while held. edit_file works on this
   unit (not linked). Docs page unit-ctors-initializers-and-the-static-destructor-chain
   fact 26 is the same pattern as issue 2 below: an original .ctors slot can hold a
   DIFFERENT function's ctor pointer (unmapped); there the fix was to drop the
   extraneous local __declspec .ctors entry. Check the original word at 0x802ED188
   (needs working get_assembly) before keeping _ctor_fn_80138BB0_0. */
/* .ctors initializer for this translation unit: registers its static-destructor
   record (lbl_8055E0E8) on the global dtor chain, then seeds the module's two
   state sentinels - STATIC_DTOR_LIST_END at staticDtorListEnd and END_OF_TABLE_SENTINEL
   at lbl_8055E0F4 - and returns 0xFFFF0000, the value the caller set. */
unsigned int registerDtor_8055E0E8(void) {
    registerStaticDtorRecord(&lbl_8055E0E8);
    lbl_8055E0F4 = END_OF_TABLE_SENTINEL;
    staticDtorListEnd = STATIC_DTOR_LIST_END;
    return STATIC_DTOR_LIST_END;
}
#undef registerStaticDtorRecord

#pragma force_active on
__declspec(section ".ctors") unsigned int (* const _ctor_fn_80138BB0_0)(void) = registerDtor_8055E0E8;
#pragma force_active reset
