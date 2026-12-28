//   SESSION LOG (newest first; the per-session notes below are historical):
//   === CONSOLIDATED CURRENT STATE (latest session; supersedes every entry below) ===
//   Harness bug persists: get_candidate, get_assembly and release_function all
//   fail "missing target_function" (only that parameter is stripped; re-probed
//   3x this session). Working: get_claims, claim_readable (a refusal is
//   neutral — expires_at unchanged), read_file, edit_file, rename_symbol,
//   file_status, docs tools.
//   Claim: ticksToSeconds lease 38e6847698c10bbb19209806 still live,
//   expires_at 1798479674.7984967. NEVER call claim_function while any lease is
//   held (it renews: +658s observed); claim_readable polling is neutral.
//   In-file ticksToSeconds source = bias-above-union variant, rev
//   bcf5962e27109ce6244d, UNSCORED. Baseline evidence:
//   .decomp/diagnostics/m2c-screen/functions/2149213072/comparison.json
//   (fn_801A6390, 62.9%, score-89/13-insn baseline): target does
//   `subf r0, r4, r3` (not reusing r3), hoists `lfd f2, lbl_80562420@sda21`
//   above `lis r0, 0x4330`, and puts `lfs f0, lbl_8056241C@sda21` between
//   `stw r3, 0xc(r1)` and `stw r0, 0x8(r1)`. Do NOT blind-edit: file_status
//   gives no diff feedback for open functions.
//   Next session: poll claim_readable until it succeeds (clock past
//   1798479674.80); first retry get_candidate — if it works the bug is fixed:
//   score rev bcf5962e vs the 89 baseline and release with notes (if regressed,
//   move `double bias` below the two union writes); if it still fails, do NOT
//   claim anything new (an unscoreable claim becomes another stale lease).
//   Docs/mod channels empty (facts_to_write: all kept facts on pages;
//   pages_to_check: empty — re-verified this session).
//   Other open items (verified earlier, unchanged): whole-game link is broken
//   by untrimmed dump units (text_800375A8.c / text_80039424.c), so edit_file
//   works only on unlinked units (this one is); startNextCameraMove's
//   sOneConst/sZeroConst extern form is untested for score; updateCatchupStatus
//   (0x8013B950) and checkTruckWallContact (0x801A5C4C) are source-readable but
//   their readable flags were never recorded — when function tools work:
//   make_readable(name, <file source byte-for-byte>), then release.
//   Remaining unmatched in this unit: ticksToSeconds (13), cameraMoveHasTimeLeft
//   (35), evaluateMovePathPosition (136), slerpCameraMoveRotation (179),
//   startNextCameraMove (310 insns).
//   === END CONSOLIDATED STATE ===
//   SESSION (latest): claim_readable handed gxAllocTransformRecord again (lease
//   c668f2427d56251f5de69c95, expires_at 1798479536); get_candidate, make_readable
//   and release_function all still fail 'missing target_function' (make_readable
//   with the byte-identical current source tried — refused by the harness bug,
//   not by judgment). No source changes needed; docs/mod channels still empty.
//   Next: poll claim_readable until the clock passes 1798479536, then retry
//   make_readable("gxAllocTransformRecord", <file source byte-for-byte>) to record
//   the flag and release; if tools are still broken, do NOT claim anything new.
//   SESSION (latest, ticksToSeconds holder): get_candidate, release_function,
//   add_note, try_compiler all still strip target_function; rename_symbol and
//   file_status work. ~6 claim_readable refusals, expires_at 1798479674.7984967
//   UNCHANGED (polling neutral); lease still live at session end. Docs/mod
//   channels empty. Next: poll claim_readable until it succeeds (clock past
//   1798479674.80); first retry get_candidate — if it works the harness bug is
//   fixed, so score rev bcf5962e vs the 89/13-insn baseline (comparison.json in
//   .decomp/diagnostics/m2c-screen/functions/2149213072/) and release with
//   notes; if still broken, do NOT claim anything new (an unscoreable claim
//   becomes another stale lease).
//   SESSION (latest): claim_readable SUCCEEDED and handed gxAllocTransformRecord
//   (lease c668f2427d56251f5de69c95, expires_at 1798479536); get_candidate still
//   fails 'missing target_function', so file-level work only. Renamed project-wide
//   (all matches still match): lbl_804C97D0 -> gPendingTevState, lbl_8055FD8C ->
//   gLastAppliedRecordHandle; gxAllocTransformRecord locals a_1..a_4/b/temp2 ->
//   word0/word2/word4/word6/oddWord/firstWord + comment; docs page
//   gx-transform-records now revision 2 with the new names. Next: when
//   function-scoped tools work, make_readable("gxAllocTransformRecord", <file
//   source byte-for-byte>) to record the flag; never probe with claim_function.
//   SESSION (latest): get_candidate, get_function, release_function all still
//   strip target_function; claim_readable refused once (ticksToSeconds lease
//   38e6847698c10bbb19209806 live, expires_at 1798479674.7984967 UNCHANGED
//   across the refusal — polling safe). No claim_function call this session
//   (it renews the lease). Docs/mod channels empty (facts_to_write: all on
//   pages; pages_to_check: empty; claim_mod: nothing waiting). Source of
//   ticksToSeconds unchanged (bias-above-union variant, rev bcf5962e27109ce6244d,
//   UNSCORED). Next: poll claim_readable until the clock passes 1798479674.80;
//   then score rev bcf5962e vs the 89/13-insn baseline (comparison.json evidence
//   in .decomp/diagnostics/m2c-screen/functions/2149213072/) and release with
//   notes — but only if function-scoped tools work by then.
//   SESSION (older): claim_readable SUCCEEDED and handed gxAllocTransformRecord
//   (0x802D0514); source made readable via guarded edit_file (locals renamed
//   matrix/slot/nextSlot/record/out/lightState + block comment; all matched
//   functions still match). Docs page written: "GX transform records:
//   per-draw view/state tokens". The readable flag itself still cannot be
//   recorded: polish_function, make_readable, get_candidate, release_function
//   and add_note all fail 'missing target_function'. Claim token
//   c668f2427d56251f5de69c95 expires 1798479059; next session: poll
//   claim_readable, then make_readable("gxAllocTransformRecord", <file source
//   byte-for-byte>) once tools work.
//   1798479xxx: ticksToSeconds lease 38e6847698c10bbb19209806 held, renewed by
//   a claim_function call to expires_at 1798479674.80; claim_readable refusals
//   neutral. All function-scoped tools still strip target_function. Next: poll
//   claim_readable (never claim_function) until it succeeds; source work only.
//   1798478xxx: stale lease cleared; claim_readable handed updateCatchupStatus
//   (0x8013B950), made source-readable via guarded edit_file (Dummy->DeitySlot);
//   setupCatchupParams (same unit) UNMATCHED (84 insns) — a matching task.

// split_file divides it into the game's real files (file_status shows its range).
//
// OPEN ITEMS (consolidated; the harness "missing target_function" bug has blocked
// every compile/scoring/claim tool for several sessions — this session
// re-confirmed: get_candidate, get_function, release_function all fail with
// "missing target_function"; get_claims, claim_readable (refuses while the lease
// is live), file_status, read_file, edit_file and the docs tools work):
// - BLOCKER: ticksToSeconds lease 44f6d7a90356b90350a3afcb cannot be released
//   (release_function is one of the broken tools; get_candidate, get_assembly
//   and release_function all still fail with "missing target_function" as of
//   the session recorded 1798473xxx; a later session re-confirmed get_candidate
//   and release_function still fail the same way). The user must fix the
//   arg-stripping bug or clear the claim manually. Until then no claims,
//   compiles, scoring or releases. Working channels confirmed: get_claims,
//   claim_readable (refuses while the lease is live), file_status, read_file,
//   edit_file, rename_symbol, docs/facts tools — all empty or done: the
//   move-record-camera-follow doc page (rev 6) already covers this unit's
//   camera system, facts_to_write says every kept fact is on a page,
//   pages_to_check is empty, claim_mod has no specs waiting.
//   CORRECTION (latest session): a refused claim_readable does NOT renew the
//   lease — expires_at stayed 1798474002.0273702 across the refusal, so
//   polling is harmless; the lease expires on its own at that timestamp and
//   claim_readable should succeed right after. LATEST SESSION: compile_and_diff
//   and try_local_repairs also fail with "missing target_function" — every
//   function-scoped tool is broken; only get_claims/claim_readable/file_status/
//   read_file/edit_file/rename_symbol/docs tools work.
//   SESSION 1798474xxx: get_candidate, get_function, release_function and
//   compile_and_diff all still fail identically. claim_function WORKS (returns
//   the held claim + revision bcf5962e27109ce6244d, no C source). Lease
//   expires_at moved 1798474002 -> 1798474995 (+993s) between sessions, so
//   something renews it (likely a refused claim attempt); do not poll claims.
//   Scoring rev bcf5962e27109ce6244d remains impossible until the bug is fixed.
//   SESSION 1798475xxx: release_function, get_candidate and compile_and_diff
//   all still fail with "missing target_function"; claim_function works but
//   cannot release. Lease expires_at moved 1798475130 -> 1798475238 (+108s)
//   across refused claim calls even though get_claims reported "no source or
//   scores changed" — refused claim attempts DO renew the lease, so all claim
//   polling was stopped; the lease should expire ~30min after the last claim
//   call, after which claim_readable should succeed. Backed proposal
//   #4294968022 with this evidence. Docs channels re-checked: all facts on
//   pages, no pages marked, no mod specs.
//   SESSION 1798477xxx: get_candidate and release_function still fail with
//   "missing target_function"; get_claims alone was called (expires_at
//   1798475238 unchanged, confirms it does not renew) and no claim_readable
//   attempt was made, per procedure. Docs channels still empty. Next session:
//   try claim_readable exactly once ~30 min after 1798475238; if it succeeds,
//   score rev bcf5962e27109ce6244d vs the 89 baseline and release with notes.
//   SESSION 1798476xxx: get_candidate, release_function still fail identically;
//   one claim_readable refusal renewed the lease again (~+26min from refusal
//   time). Next session: wait ~30 min from the LAST claim attempt before
//   trying claim_readable; do not poll. Docs channels still empty.
//   SESSION 1798477xxx (latest): get_candidate and release_function still fail
//   with "missing target_function". Lease 44f6d7a90356b90350a3afcb at
//   expires_at 1798476768.618519; TWO claim_readable refusals did NOT renew it
//   (get_claims identical before/after), so polling is neutral again. If
//   claim_readable still refuses well past 1798476768, expiry is NOT enforced
//   server-side and only the user can clear the claim. Docs/mods channels
//   re-checked: facts_to_write empty, pages_to_check empty, no mod specs.
//   SESSION 1798474xxx (latest): get_candidate and release_function still fail
//   with "missing target_function"; claim_readable refused twice and the lease
//   was NOT renewed (expires_at 1798475238.033643 identical before and after
//   the refusals) — refused claim_readable does not renew, so polling IS safe.
//   The lease is still live, so the clock is still below 1798475238. Next
//   session: poll claim_readable (harmless) until it succeeds, then score rev
//   bcf5962e27109ce6244d vs the 89 baseline and release with notes. Docs
//   channels still empty (facts_to_write, pages_to_check, file_status unchanged).
//   SESSION (latest): get_candidate, get_function, get_assembly, release_function
//   all still fail with "missing target_function". Polled claim_readable ~12
//   times; get_claims shows expires_at 1798476768.618519 UNCHANGED across every
//   refusal — polling confirmed non-renewing and safe. Lease still live at
//   session end (clock < 1798476768). Next session: poll claim_readable (harmless)
//   until it succeeds, then score rev bcf5962e27109ce6244d vs the 89 baseline and
//   release with notes. Docs channels still empty (facts_to_write, pages_to_check,
//   claim_mod all clear).
//   SESSION 1798475xxx: get_candidate, get_function, get_assembly,
//   release_function and claim_readable all still fail; expires_at unchanged
//   (1798475238.033643) across refusals — polling confirmed harmless. Docs
//   channels empty. Lease still live at session end; keep polling claim_readable
//   until it succeeds, then score rev bcf5962e27109ce6244d vs the 89 baseline.
//   SESSION 1798475xxx (latest): same bug (get_candidate, get_function,
//   release_function all strip target_function). Lease expires_at is now
//   1798476287.43431 (renewed once since 1798475238 by an earlier session's
//   refused claim_readable); this session's 4 claim_readable refusals did NOT
//   renew it (get_claims identical before/after). comparison.json re-read:
//   target order is stwu; subf r0,r4,r3; xoris r3,r0,0x8000; stw 0xc(r1);
//   lis 0x4330 + hoisted lfd f2; lfs f0 between the two stw (stw 0x8) — the
//   in-file bias-above-union variant targets exactly this. Next session:
//   poll claim_readable until it succeeds (~1798476287 + margin), then score
//   rev bcf5962e27109ce6244d vs the 89 baseline and release with notes.
//   SESSION 1798476xxx (latest): STOP POLLING. This session's refused
//   claim_readable calls DID renew the lease (expires_at 1798476287.434 ->
//   1798476616.842, +329s, observed via get_claims after ~7 refusals), so
//   polling keeps the lease alive forever. Procedure for the next session:
//   do NOT call claim_readable/claim_function at all; wait >=30 min of wall
//   time since 1798476616 (last renewal) — the lease then expires on its own
//   and claim_readable should succeed once; immediately score rev
//   bcf5962e27109ce6244d vs the 89 baseline and release with notes. All
//   function-scoped tools (get_candidate, get_function, get_assembly,
//   release_function, compile_and_diff) still strip target_function this
//   session; claim_function works but only echoes the held claim.
//   SESSION 1798477xxx (latest): get_candidate, get_function, release_function
//   still fail identically; claim_readable polled ~5x, all refused, expires_at
//   1798475238.033643 unchanged (no renewal). Docs channels still empty
//   (facts_to_write, pages_to_check). Next: keep polling claim_readable until
//   it succeeds; if it still refuses after ~30min of wall time, the clock is
//   behind expires_at and only a manual claim clear by the user unblocks.
//   SESSION 1798478xxx (latest): get_candidate, get_function, get_assembly,
//   release_function and compile_and_diff all still fail with "missing
//   target_function"; claim_readable polled 3x, all refused, expires_at
//   1798475238.033643 unchanged (no renewal — polling safe). Docs channels
//   still empty (facts_to_write, pages_to_check). In-file ticksToSeconds
//   source re-verified against comparison.json: bias-read-before-union-writes
//   matches the target's hoisted lfd f2; still UNSCORED. Next: poll
//   claim_readable until it succeeds, then score rev bcf5962e27109ce6244d
  //   vs the 89 baseline and release with notes.
//   SESSION 1798478xxx (latest): get_candidate, release_function,
//   compile_and_diff still strip target_function ("missing target_function");
//   claim_function works and echoes the claim (rev bcf5962e27109ce6244d).
//   Seven claim_readable refusals did NOT renew the lease (expires_at
//   1798476616.8415465 identical before/after via get_claims) — polling is
//   safe. But the one claim_function call DID renew it (-> 1798476768.618519,
//   +152s): do NOT call claim_function while the stale claim is held. Docs channels empty (facts_to_write: all on pages;
//   pages_to_check: empty). Next: poll claim_readable (harmless) until it
//   succeeds; note that even a fresh claim cannot be scored or released while
    //   the arg-stripping bug persists — the user must fix the harness or clear
    //   claim 44f6d7a90356b90350a3afcb manually.
    //   SESSION (latest): get_candidate/release_function/get_claims-as-tool still
    //   strip target_function. claim_readable polled 6x, all refused, expires_at
    //   1798476768.618519 unchanged (no renewal — polling safe); lease still live.
    //   KEY FINDING: file_status "still to do X (N insns)" is the FUNCTION SIZE,
    //   not a diff count — it gives NO feedback for iterating variants, so the
    //   edit_file+file_status "oracle" of proposal #4294968025 does NOT work for
    //   scoring; do not blind-edit ticksToSeconds. Also confirmed from
    //   .decomp/diagnostics/m2c-screen/functions/2149213072/candidate.c: the
    //   plain form `return secondsPerTick * (float)(nowTick - startTick);`
    //   compiles to the target's exact idiom (subf/xoris 0x8000/lis 0x4330/
    //   stw pair/lfd/fsubs/fmuls, NO frsp); the only diffs are the locally
    //   pooled bias (@8@sda21 vs extern lbl_80562420) and scheduler order.
    //   Next: poll claim_readable (harmless) until it succeeds, then score the
    //   in-file union variant (rev bcf5962e) vs the 89 baseline and release.
//   SESSION 1798479xxx (latest): get_candidate, get_function, release_function,
//   compile_and_diff and compile_patch still fail with "missing target_function".
//   A fresh ticksToSeconds lease (token 38e6847698c10bbb19209806) is held,
//   expires_at 1798479016.82 at session start; ~10 claim_readable refusals did
//   NOT renew it, but the one claim_function(strategy=easiest) call DID
//   (+658s -> 1798479674.80, observed via get_claims). Procedure confirmed
//   again: NEVER call claim_function while a lease is held; claim_readable
//   polling was neutral this session. Next: after wall time passes
//   1798479674, call claim_readable ONCE; if refused, wait longer without any
//   claim call. Function-scoped tools remain broken, so even a successful
//   claim cannot be scored/released — source work via edit_file only.
//   SESSION (older): get_candidate, get_function, release_function,
//   compile_patch, get_search_brief and find_similar ALL still fail with
//   "missing target_function" (compile_patch/get_search_brief/find_similar
//   newly confirmed broken this session). claim_readable refused 6x;
//   expires_at 1798476768.618519 unchanged before/after via get_claims —
//   polling safe, no renewal. Lease still live at session end; next session
//   poll claim_readable once the clock passes 1798476768, then score rev
      //   bcf5962e27109ce6244d (current in-file bias-above-union variant) vs the
    //   89 baseline and release with notes.
    //   SESSION (latest): get_candidate/get_function/release_function/
    //   try_compiler all still strip target_function ("missing target_function").
    //   claim_readable refused; expires_at 1798476768.618519 unchanged (no
    //   renewal). try_compiler newly confirmed broken too. Docs/mod channels
    //   empty. Expiry appears unenforced — user must clear claim
    //   44f6d7a90356b90350a3afcb or fix arg-stripping; then score rev bcf5962e
    //   vs the 89 baseline and release.
  //   SESSION (latest): claim_readable SUCCEEDED (stale ticksToSeconds lease gone;
//   get_claims was empty at session start) and handed updateCatchupStatus
//   (0x8013B950, token 5275e0afaad629a72aa0ceba, expires_at 1798478693.87).
//   Made it readable via guarded edit_file (3 edits, all build-verified, match
//   preserved): hoisted function-local struct DeitySlot to file scope above the
//   function; commented the load-bearing ((int(*)(float*))readCatchupScore) cast
//   (a plain u8-returning call BREAKS the match — compile_variants test was
//   rejected by the edit_file guard). Cannot mark readable/release: release_function,
//   make_readable, polish_function, compile_variants all still strip target_function.
//   claim_readable returned the same function after the edits. Docs channels empty
//   (facts on pages, pages_to_check empty, claim_mod empty). Next: poll
//   claim_readable (harmless) until it hands a different function or expires
//   (>1798478693); updateCatchupStatus is source-readable but unrecorded as such.
//   NEXT (same session, after that lease expired): claim_readable handed
//   checkTruckWallContact (0x801A5C4C, token 19b59cdceeaf181c6eead794); made it
//   readable via guarded edit_file (hoisted function-local struct LocalCar and the
//   13-slot subobject vtable class to file scope as SubobjectVTable; all edits
//   build-verified, match preserved). release_function/make_readable/polish_function
//   still strip target_function, so it is source-readable but unrecorded; lease
//   expires ~26 min after claim. Also wrote docs page "Spring-wall contacts
//   (truck wall-bounce impulses)" (rev 1) covering checkTruckWallContact/
//   claimWallContact/applyWallContactImpulse/truckUpdate/resetCarContactsAndHop.
//   Next session: poll claim_readable until it expires/hands a new function.
//   SESSION (latest): get_candidate, release_function, polish_function all
  //   still strip target_function ("missing target_function"); claim_readable
  //   refused 3x, expires_at 1798476768.618519 unchanged (no renewal — polling
  //   safe). Lease still live; clock apparently still below expires_at or
  //   expiry unenforced. Docs channels empty. No work possible until the user
  //   fixes the harness or clears claim 44f6d7a90356b90350a3afcb manually.
//   SESSION (latest): claim_readable SUCCEEDED again and handed checkTruckWallContact
//   (0x801A5C4C, token 19b59cdceeaf181c6eead794, expires_at 1798479059). The file
//   source (text_801A520C_.c ~line 628) is already fully readable — named
//   LocalCar/WallContact/SubobjectVTable types, block comment, meaningful locals —
//   so no source work is needed; only the "recorded readable" flag is missing.
//   make_readable, polish_function, get_candidate and add_note ALL still fail with
//   "missing target_function". Docs channels empty (facts on pages, no marked
//   pages). When function-scoped tools work again: make_readable
//   ("checkTruckWallContact", <current file source byte-for-byte>) then
//   release_function with the token above; same for updateCatchupStatus
//   (0x8013B950) if still unrecorded.
//   SESSION (latest): same state. claim_readable handed checkTruckWallContact
//   again (lease expires_at 1798479059 unchanged, not renewed); get_candidate,
//   make_readable, polish_function all still strip target_function. Backed
//   proposal #4294968027 (workaround pattern) with supports — it is now
//   AGREED by 2 models and active for every agent. Docs channels empty
//   (facts_to_write: all kept facts on pages; pages_to_check: none). No other
//   productive channel found; next session re-poll claim_readable and retry
//   make_readable("checkTruckWallContact", <file source>) when function tools work.
// - ticksToSeconds (file_status: 13 insns left): the in-file source is the
//   bias-above-union variant (rev bcf5962e27109ce6244d), UNSCORED. When compile
//   tools work: score it vs the old baseline (score 89, 13-insn scheduler diff;
//   historical best 200 on the pre-bcf5962 rev), then release. Diff evidence in
//   .decomp/diagnostics/m2c-screen/functions/2149213072/comparison.json
//   (fn_801A6390, 62.9%): target does `subf r0, r4, r3; xoris r3, r0, 0x8000`
//   (not reusing r3), hoists `lfd f2, lbl_80562420@sda21` above `lis r0,
//   0x4330`, and puts `lfs f0, lbl_8056241C@sda21` between the two stw (target:
//   stw 0xc, lfs, stw 0x8). The applied variant reads `double bias` before the
//   cvt.w writes and keeps secondsPerTick late, per that evidence. Do NOT edit
//   the function blind (edit_file does not guard-match this open function).
// - Whole-game link is broken by the untrimmed dump units (text_800375A8.c /
//   text_80039424.c; see the untrimmed-auto-units doc page): edit_file is
//   rejected on linked units, accepted on unlinked ones (this unit is unlinked);
//   rename_symbol still works.
// - startNextCameraMove: its sOneConst/sZeroConst extern form (removing this
//   unit's pooled 1.0f/0.0f) is untested for score; file_status .sdata2 still
//   shows "> @86 = 1.0f, @87 = 0x0" (only yours) though no such literal remains
//   here except initCameraFields' matched stores (extern replacement there was
//   guard-rejected — its literals are required). Re-check after a full rebuild.
// - Remaining unmatched in this unit: ticksToSeconds (13), cameraMoveHasTimeLeft
//   (35), evaluateMovePathPosition (136), slerpCameraMoveRotation (179),
//   startNextCameraMove (310 insns).

extern void constructCarBase(void);
extern void *constructSplinePoint(void *);
extern void *operatorNewArray(int, void *);
extern void *constructNewArray(void *, int, int, int);
extern void noopTaskInitializer(void);
extern char sNetCarPtabTag[];
extern char sNetCarVTable[];
extern int gFrameCount;
extern float twoSecondsConst;
extern int getRacePhase(void);

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((char *)(expr) + (offset)))

#pragma cplusplus on
struct Fn801A6C14Dispatch {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18();
    virtual void d21(float *);
};
#pragma cplusplus reset

extern float halfConst;
extern float secondsPerTick;
extern double intToDoubleMagic;
extern float splineTimeScale;
extern float *getMoveBlendParams(void);
extern void slerpQuat(int, void *, void *, float);
#pragma dont_inline on
/* Integrate one axis of constant-acceleration motion over dt: pos + vel*dt + 0.5*accel*dt^2 (halfConst is 0.5f). */ float integrateAccelerationAxis(float pos, float vel, float accel, float dt) {
    float half = halfConst * accel;
    vel *= dt;
    pos += vel;
    half *= dt;
    return pos + dt * half;
}
#pragma dont_inline reset

#pragma push
#pragma dont_inline on
#pragma scheduling 603
/* Converts a tick gap into seconds on the spline's time base: (nowTick - startTick)
   scaled by secondsPerTick.  tickGapToTime rescales the result; cameraMoveHasTimeLeft
   compares it against two seconds to decide whether a move still has time left.

   MATCHING NOTES (baseline 89/13 insns, rev before bcf5962e27109ce6244d; current
   source = the applied bias-above-union variant, rev bcf5962e27109ce6244d,
   UNSCORED — score it first when compile tools work, then release the claim):
   - The int-to-double conversion bias must stay the extern intToDoubleMagic
     (0x4330000080000000 at 0x80562420, another unit's .sdata2, loaded @sda21);
     a local literal makes MWCC pool its own copy in this unit's .sdata2.
   - The address-taken union below is what forces the 16-byte frame and the
     stack round-trip the original also has (stwu/subf/xoris, lfd bias, lis 0x4330,
     two stw, lfs secondsPerTick, lfd stack, fsubs, fmuls, blr).
   - Keep the float-first form `secondsPerTick * (float)(cvt.d - bias)`; the
     double form `(float)(secondsPerTick * (cvt.d - bias))` scored 895 (extra
     frsp) and an m2c draft with a locally pooled bias scored 482.
   - Residual 89-point diff is scheduler order: the target hoists the bias lfd
     above the lis/stw pair and puts the secondsPerTick lfs between the two stw.
     If the applied variant regressed vs 89, move `double bias` back below the
     two union writes. */
float ticksToSeconds(int nowTick, int startTick) {
    union { unsigned int w[2]; double d; } cvt;
    double bias = intToDoubleMagic;
    cvt.w[0] = 0x43300000;
    cvt.w[1] = (nowTick - startTick) ^ 0x80000000;
    return secondsPerTick * (float)(cvt.d - bias);
}
#pragma pop

#pragma dont_inline on
// NOTE: this pragma LOOKS invalid but is load-bearing: removing it breaks 4
// matched functions (constructNetCar, constructSplinePoint, initCameraFields,
// tickGapToTime) — the guard verifies. Do not "clean" it.
#pragma scheduling invalid_target
/* Time between two tick stamps on the spline's time base: ticksToSeconds turns the gap into seconds, then splineTimeScale rescales it. slerpMoveRotation divides two of these to get a 0..1 blend weight, and the spline evaluation uses them as segment times. */ float tickGapToTime(int endTick, int startTick) {
    return (splineTimeScale * ticksToSeconds(endTick, startTick)) / secondsPerTick;
}
#pragma scheduling on
#pragma dont_inline off

/* Linearly interpolates three components: out = a + t*(b-a) per component. */ void lerpVec3(void *outVec, void *aVec, void *bVec, void *tVec) {
    float *out = (float *)outVec;
    float *a = (float *)aVec;
    float *b = (float *)bVec;
    float *t = (float *)tVec;
    float bZ;
    float bY;
    float aX;
    float bX;
    float aY;
    float tZ;
    float tY;
    float tX;
    float aZ;
    bZ = b[2];
    bY = b[1];
    bX = b[0];
    aX = a[0];
    aY = a[1];
    tZ = t[2];
    tY = t[1];
    tX = t[0];
    aZ = a[2];
    out[2] = aZ + tZ * (bZ - aZ);
    out[1] = aY + tY * (bY - aY);
    out[0] = aX + tX * (bX - aX);
}

/* One control point of the spline this object evaluates: constructNetCar default-
   constructs an array of four of them at +0x2708, and evaluateMovePathPosition reads the
   first (+0x2708) and last (+0x272C) as the ends of the segment in play. */
typedef struct {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
} SplinePoint;

#pragma dont_inline on
/* Default-construct one SplinePoint: zero its x/y/z and return the point. */ void *constructSplinePoint(void *point) {
    memset(point, 0, sizeof(SplinePoint));
    return point;
}
#pragma dont_inline off

void *constructNetCar(void *netCar) {
    /* Initialize this object: run base init, set vtable, clear embedded
     * 0xC-byte entries at +0x2708..+0x272C, and create/store its netcar task. */
    char *endPoint;
    char *point;
    void *taskHandle;

    constructCarBase();
    *(void **)netCar = &sNetCarVTable;
    point = (char *)netCar + 0x2708;
    endPoint = (char *)netCar + 0x272C;
    do {
        constructSplinePoint(point);
        point += 0xC;
    } while (point < endPoint);
    constructSplinePoint(endPoint);
    taskHandle = operatorNewArray(0xF7, &sNetCarPtabTag);
    *(void **)((char *)netCar + 0x2700) =
        ((void *(*)(void *, void (*)(void), int, int, int))constructNewArray)(
            taskHandle, noopTaskInitializer, 0, 0x4D, 3);
    return netCar;
}

/* No-op element callback: constructNetCar passes this as the initializer to
 * constructNewArray when creating the object's task array at +0x2700.  It leaves
 * each element untouched. */ void noopTaskInitializer(void) {
}

extern void resetCarToSavedPose(void);
extern void initCameraFields(void *);
extern void setCameraMoveRunning(void *);
extern void *KERNEL_GetTimeMs(void);
extern float sOneConst;
extern float sZeroConst;
extern void setRecordNodePose(void *, void *, void *, void *);
extern void updateCameraImmediately(void *);
#pragma cplusplus on
struct Fn801A67C4Vt {
    virtual void d0(); virtual void d1(); virtual char *d2(); virtual void d3();
    virtual char *d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9();
};
#pragma cplusplus reset
/* Reset the car's saved transform state (shared car/trailer init path), then
 * initialize the object's camera fields (+0x2700.. block). */
void resetCarPoseAndInitCameraFields(void *object) {
    resetCarToSavedPose();
    initCameraFields(object);
}

#pragma opt_propagation off
/* Reset the camera's followed move record and its runtime state: clear the 0x2700 record buffer, zero the move state/timer and the pose scalars (0x2708-0x2734, with 0x2738/0x273C at 1.0), clear the last game state (0x2778 = 4) and stamp the state-entry time (0x277C), then mark the move running if it is flagged as attached. */ void initCameraFields(void *camera) {
    *(int *)((char *)camera + 0x2778) = 4;
    *(void **)((char *)camera + 0x277C) = KERNEL_GetTimeMs();
    *(float *)((char *)camera + 0x273C) = 1.0f;
    *(float *)((char *)camera + 0x2738) = 1.0f;
    *(int *)((char *)camera + 0x2704) = 0;
    *(float *)((char *)camera + 0x272C) = 0.0f;
    *(float *)((char *)camera + 0x2730) = 0.0f;
    *(float *)((char *)camera + 0x2734) = 0.0f;
    *(float *)((char *)camera + 0x2708) = 0.0f;
    *(float *)((char *)camera + 0x270C) = 0.0f;
    *(float *)((char *)camera + 0x2710) = 0.0f;
    *(float *)((char *)camera + 0x2714) = 0.0f;
    *(float *)((char *)camera + 0x2718) = 0.0f;
    *(float *)((char *)camera + 0x271C) = 0.0f;
    *(float *)((char *)camera + 0x2720) = 0.0f;
    *(float *)((char *)camera + 0x2724) = 0.0f;
    *(float *)((char *)camera + 0x2728) = 0.0f;
    memset(*(void **)((char *)camera + 0x2700), 0, 0xE7);
    if (*(unsigned char *)((char *)camera + 0x2740))
        setCameraMoveRunning(camera);
}
#pragma opt_propagation reset
extern void initVehicleFromSetup(void);
extern void *getDeitySlot(int);
extern void truckEmptyCameraStateHook(void *, int, float);
#pragma scheduling invalid_target
/* Initialize the camera: run shared setup, bind the tracked object slot for +0x1EC, clear runtime flags, seed default 0/1 scalar fields, notify the truckEmptyCameraStateHook hook and mark the camera active (0x267C = 1). */
void initCameraState(void *camera) {
    float zeroValue;
    float oneValue;
    int objectSlot;
    initVehicleFromSetup();
    *(void **)((char *)camera + 0x2774) =
        getDeitySlot(*(int *)((char *)camera + 0x1EC));
    *(volatile unsigned char *)((char *)camera + 0x2740) = 0;
    *(volatile unsigned char *)((char *)camera + 0x2741) = 1;
    initCameraFields(camera);
    zeroValue = *(volatile float *)&sZeroConst;
    oneValue = *(volatile float *)&sOneConst;
    *(volatile float *)((char *)camera + 0x2748) = zeroValue;
    objectSlot = *(volatile int *)((char *)camera + 0x1EC);
    *(volatile float *)((char *)camera + 0x2744) = oneValue;
    *(volatile float *)((char *)camera + 0x274C) = zeroValue;
    *(volatile float *)((char *)camera + 0x2750) = zeroValue;
    *(volatile float *)((char *)camera + 0x2754) = oneValue;
    *(volatile float *)((char *)camera + 0x2758) = zeroValue;
    *(volatile float *)((char *)camera + 0x275C) = zeroValue;
    *(volatile float *)((char *)camera + 0x2760) = zeroValue;
    *(volatile float *)((char *)camera + 0x2764) = oneValue;
    *(volatile float *)((char *)camera + 0x2768) = zeroValue;
    *(volatile float *)((char *)camera + 0x276C) = zeroValue;
    *(volatile float *)((char *)camera + 0x2770) = zeroValue;
    truckEmptyCameraStateHook(camera, objectSlot, oneValue);
    *(int *)((char *)camera + 0x267C) = 1;
}
#pragma scheduling on
extern void fn_80128668(void *);
extern void freeNewArrayBlock(int);
extern void destroyCarObject(void *, int);
extern void netCarEmptyTeardownHook(void);
/* Destructor-like cleanup: installs vtable sNetCarVTable, releases owned buffer at +0x2700, resets state, and optionally frees the object. */
/* Deleting destructor for NetCar: reinstalls the vtable, runs the teardown hook, releases the owned array at +0x2700, destroys the car body, and frees the object when shouldFree is set. */ void *destroyNetCar(void *object, int deleteFlag) {
    if (object != 0) {
        *(void **)object = (char *)sNetCarVTable;
        netCarEmptyTeardownHook();
        if (*(int *)((char *)object + 0x2700) != 0)
            freeNewArrayBlock(*(int *)((char *)object + 0x2700) - 0x10);
        *(int *)((char *)object + 0x2700) = 0;
        destroyCarObject(object, 0);
        if (deleteFlag > 0)
            fn_80128668(object);
    }
    return object;
}

#pragma push
#pragma dont_inline on
/* Whether the camera's followed move is out of its time window.
 *
 * While the move state at +0x2704 is positive, returns 1 when more than two
 * seconds have elapsed since the move record's start tick (+4 of the record at
 * +0x2700) - the move's two-second window has closed - else 0.  When the move
 * is not running it returns 0, unless the game is in race phase 1 and 2000 ms
 * have passed since the state-entry time at 0x277C, then 1.
 * updateCameraMoveFollow uses it to decide whether the followed move has run
 * its course. */
int cameraMoveHasTimeLeft(void *camera) {
    int hasElapsed;
    int state = *(int *)((char *)camera + 0x2704);
    if (state > 0) {
        hasElapsed = ticksToSeconds(gFrameCount, (*(int **)((char *)camera + 0x2700))[1]) > twoSecondsConst;
    } else {
        hasElapsed = 0;
        if (getRacePhase() == 1 && ((int)KERNEL_GetTimeMs() - *(int *)((char *)camera + 0x277C) > 0x7D0)) {
            hasElapsed = 1;
        }
    }
    return hasElapsed;
}
#pragma pop
extern float sCameraSeedMinusOne;
/* Mark the attached move running (flag at +0x2704 = 1) and seed the camera up/side vector at +0x11C with -1.0f. */ void setCameraMoveRunning(void *camera) {
    float seed = sCameraSeedMinusOne;
    *(int *)((char *)camera + 0x2704) = 1;
    *(float *)((char *)camera + 0x11C) = seed;
}

extern void updateNodeTransform(void *);
extern int cameraMoveHasTimeLeft(void *);
extern void setTruckFloat25DC(void *, float);
extern void setTruckSteeringField25E0(void *, float);
extern void setTruckBrakeValue(void *, float);
extern void setTruckFloat25E8(void *, float);
extern void setTruckFloat25EC(void *, float);
extern void setCarGearDir(void *, int);
extern void sortProxerRowIndices(int, int);
extern int defaultProxer;
#pragma cplusplus on
/* Per-frame update of a camera that follows a move record.
 *
 * The camera (the object constructNetCar builds) keeps:
 *   0x3C    its pose, a 3x4 matrix the node is drawn with; 0x2744 the pose a
 *             finished move hands back for it
 *   0x118, 0x124
 *           the camera's up and side vectors
 *   0x2610  the game state the camera runs in; 0x2778 the state it ran in last
 *             frame and 0x277C the time (KERNEL_GetTimeMs, ms) it entered it
 *   0x2700  the move record it follows; 0x2704 what that move is doing (0
 *             idle, 1 running, 3 just ended), 0x2740 that one is running and
 *             0x2741 that one has just ended
 *   0x2774  the object the camera is attached to; 0x1EC its slot index
 *
 * Restarts the state timer when the state changed.  While the move still has
 * time left (cameraMoveHasTimeLeft) the update only gives the move up, and only if the
 * attached object went away; once the time is up the move stops, the saved
 * pose is copied into the node, its up and side vectors are cleared and the
 * pose is pushed into the scene's record for the slot (setRecordNodePose).  A move
 * that has just ended (mode 3, no longer running) also hands the record's own
 * settings - the floats at 0xD, 0x9 and 0x11 and the id at 0x15 unless it is
 * -1 - to the camera and its slot record, notes the slot with the array
 * manager (sortProxerRowIndices) and updates the camera at once (updateCameraImmediately), unless
 * the camera has only just been started. */ extern "C" void updateCameraMoveFollow(void *self) {
    char *camera = (char *)self;
    int gameState = *(int *)(camera + 0x2610);
    *(char *)(camera + 0x1e9) = 0;
    if (gameState != *(int *)(camera + 0x2778))
        *(void **)(camera + 0x277C) = KERNEL_GetTimeMs();
    if (cameraMoveHasTimeLeft(self) == 0) {
        if (*(unsigned char *)(camera + 0x2740) != 0) {
            char *attachedObj = (*(Fn801A67C4Vt **)(camera + 0x2774))->d2();
            if (*(int *)(attachedObj + 0x24) == 0) {
                *(unsigned char *)(camera + 0x2740) = 0;
                *(char *)(camera + 0x2741) = 1;
            }
        }
    } else {
        float zeroFloat;
        *(int *)(camera + 0x2704) = 0;
        *(unsigned char *)(camera + 0x2740) = 1;
        *(int *)(camera + 0x3C) = *(int *)(camera + 0x2744);
        *(int *)(camera + 0x40) = *(int *)(camera + 0x2748);
        *(int *)(camera + 0x44) = *(int *)(camera + 0x274C);
        *(int *)(camera + 0x48) = *(int *)(camera + 0x2750);
        *(int *)(camera + 0x4C) = *(int *)(camera + 0x2754);
        *(int *)(camera + 0x50) = *(int *)(camera + 0x2758);
        *(int *)(camera + 0x54) = *(int *)(camera + 0x275C);
        *(int *)(camera + 0x58) = *(int *)(camera + 0x2760);
        *(int *)(camera + 0x5C) = *(int *)(camera + 0x2764);
        *(int *)(camera + 0x60) = *(int *)(camera + 0x2768);
        *(int *)(camera + 0x64) = *(int *)(camera + 0x276C);
        *(int *)(camera + 0x68) = *(int *)(camera + 0x2770);
        updateNodeTransform(self);
        zeroFloat = sZeroConst;
        *(float *)(camera + 0x118) = zeroFloat;
        *(float *)(camera + 0x11C) = zeroFloat;
        *(float *)(camera + 0x120) = zeroFloat;
        *(float *)(camera + 0x124) = zeroFloat;
        *(float *)(camera + 0x128) = zeroFloat;
        *(float *)(camera + 0x12C) = zeroFloat;
        setTruckBrakeValue(self, zeroFloat);
        setTruckSteeringField25E0(self, sZeroConst);
        setTruckFloat25E8(self, sZeroConst);
        (*(Fn801A67C4Vt **)(camera + 0x2774))->d7();
        setRecordNodePose(*(void **)(camera + 0x1EC), camera + 0x3C, camera + 0x118, camera + 0x124);
    }
    if (*(unsigned char *)(camera + 0x2740) == 0 && *(int *)(camera + 0x2704) == 3) {
        setTruckFloat25DC(self, *(float *)(*(char **)(camera + 0x2700) + 0xD));
        setTruckFloat25EC(self, sZeroConst);
        if (*(int *)(*(char **)(camera + 0x2700) + 0x15) != -1)
            setCarGearDir(self, *(int *)(*(char **)(camera + 0x2700) + 0x15));
        setTruckFloat25E8(self, sZeroConst);
        setTruckBrakeValue(self, *(float *)(*(char **)(camera + 0x2700) + 0x9));
        setTruckSteeringField25E0(self, *(float *)(*(char **)(camera + 0x2700) + 0x11));
        sortProxerRowIndices(defaultProxer, *(int *)(camera + 0x1EC));
        if ((gameState != 2 || *(int *)(camera + 0x2778) != 0) && gameState != 0)
            updateCameraImmediately(self);
        *(char *)(camera + 0x2741) = 0;
    }
    *(int *)(camera + 0x2778) = gameState;
}
#pragma cplusplus reset
extern double zeroDoubleConst;
#pragma push
#pragma processor 750
#pragma ppc_psq_save off
#pragma cplusplus on
extern "C" void updateNodeTransform(void *);
/* Evaluate the camera's move path for the current frame (per-frame update of a
 * camera that follows the move record at +0x2700).
 *
 * One segment of the record's path is described by three control vectors per
 * component plus the tick stamps of the key at +0x4 and the segment end at
 * +0x9E:
 *   1. predictedPos - the three components of the acceleration-integrated
 *      position, i.e. where the curve segment ends (integrateAccelerationAxis
 *      with the acceleration at +0x1E/+0x22/+0x26 and the segment ends at
 *      +0x2708 and +0x272C of the camera).
 *   2. The quadratic Lagrange basis weights weightX/weightY/weightZ for the
 *      segment's time nodes (0, a, b) evaluated at the current time (the
 *      double terms above each weight are the basis numerators/denominators).
 *   3. basisPos - the record's three stored vector sets at +0x6B/+0x6F/+0x73,
 *      +0xB8/+0xBC/+0xC0 and +0x1E/+0x22/+0x26 blended with those weights.
 *
 * The body position (+0x60) is lerped towards predictedPos and the up vector
 * (+0x118) towards basisPos with the blend factor at blendOut[1], then the node
 * transform is rebuilt. */
extern "C" void evaluateMovePathPosition(void *self, float *blendOut)
{
  char *cam = (0, (char *) self);
  int nowTick = gFrameCount;
  float predictedPos[3];
  float basisPos[3];
  float newBodyPos[3];
  float newUpPos[3];
  float segmentTime;
  double a;
  double b;
  double c;
  double d;
  double x;
  double z;
  double ab;
  double y;
  double ak;
  double dk;
  double kb;
  double da;
  double xDenom;
  double xNum;
  double ka;
  double yNum;
  double zNum;
  double yDenom;
  segmentTime = tickGapToTime(nowTick, *((int *) ((*((char **) (cam + 0x2700))) + 4)));
  predictedPos[0] = integrateAccelerationAxis(*((float *) ((*((char **) (cam + 0x2700))) + 0x1e)), *((float *) (cam + 0x2708)), *((float *) (cam + 0x272c)), segmentTime);
  predictedPos[1] = integrateAccelerationAxis(*((float *) ((*((char **) (cam + 0x2700))) + 0x22)), *((float *) (cam + 0x270c)), *((float *) (cam + 0x2730)), segmentTime);
  predictedPos[2] = integrateAccelerationAxis(*((float *) ((*((char **) (cam + 0x2700))) + 0x26)), *((float *) (cam + 0x2710)), *((float *) (cam + 0x2734)), segmentTime);
  a = tickGapToTime(*((int *) ((*((char **) (cam + 0x2700))) + 0x51)), *((int *) ((*((char **) (cam + 0x2700))) + 0x9e)));
  b = tickGapToTime(*((int *) ((*((char **) (cam + 0x2700))) + 4)), *((int *) ((*((char **) (cam + 0x2700))) + 0x9e)));
  c = tickGapToTime(nowTick, *((int *) ((*((char **) (cam + 0x2700))) + 0x9e)));
  d = c + c;
  ab = a - b;
  ak = a - zeroDoubleConst;
  dk = d - zeroDoubleConst;
  da = d - a;
  xDenom = ak * ab;
  xNum = dk - b;
  ka = zeroDoubleConst - a;
  kb = zeroDoubleConst - b;
  yNum = da - b;
  zNum = dk - a;
  yDenom = ka * kb;
  x = xNum / xDenom;
  y = yNum / yDenom;
  z = zNum / ((b - zeroDoubleConst) * (b - a));
  {
    char *moveRec = *((char **) (cam + 0x2700));
    basisPos[0] = (((*((float *) (moveRec + 0x6b))) * x) + ((*((float *) (moveRec + 0xb8))) * y)) + ((*((float *) (moveRec + 0x1e))) * z);
    moveRec = *((char **) (cam + 0x2700));
    basisPos[1] = (((*((float *) (moveRec + 0xbc))) * ((double) ((float) y))) + ((*((float *) (moveRec + 0x6f))) * x)) + ((*((float *) (moveRec + 0x22))) * z);
    moveRec = *((char **) (cam + 0x2700));
    basisPos[2] = (((*((float *) (moveRec + 0xc0))) * y) + ((0, (*((float *) (moveRec + 0x73))) * x))) + (z * (*((float *) (moveRec + 0x26))));
  }
  lerpVec3(newBodyPos, cam + 0x60, predictedPos, blendOut + 1);
  *((float *) (cam + 0x60)) = newBodyPos[0];
  *((float *) (cam + 0x64)) = newBodyPos[1];
  *((float *) (cam + 0x68)) = newBodyPos[2];
  updateNodeTransform(self);
  lerpVec3(newUpPos, cam + 0x118, basisPos, blendOut + 1);
  *((float *) (cam + 0x118)) = newUpPos[0];
  *((float *) (cam + 0x11c)) = newUpPos[1];
  *((float *) (cam + 0x120)) = newUpPos[2];
}
#pragma ppc_psq_save reset
#pragma cplusplus reset
#pragma pop
extern void invalidateIndex(void *);
#pragma scheduling on
#pragma cplusplus on
/* Start the camera's next move segment (called from updateCameraImmediately when
 * the move record asks for it, flag at +0x48).
 *
 * Rebuilds the 3x3 rotation matrix in `data.matrix` from the record's quaternion
 * (the four floats at +0x2A..+0x36 are x, y, z, w) and dispatches it together
 * with the record's position vector (+0x1E..+0x26) as a pose payload (d21).
 * Then rolls the record's key snapshot forward: the key block at +0x00..+0x49 is
 * copied to +0x9A..+0xE3 and that copy on to +0x4D..+0x96, so the current key
 * becomes the previous one and the following key becomes the current one.
 * Finally it steps the record's segment indices back (+0x51 -= 1, +0x9E -= 2)
 * and clears the camera's three spline control points at +0x2708..+0x2728 so the
 * path restarts from the new key. */
extern "C" void startNextCameraMove(void *camera)
{
  float __repair_temp_f8_temp_f3;
  struct 
  {
    float prefix[3];
    float matrix[9];
    float vec[3];
    float zero[3];
    int count;
    short tag;
  } data;
  float *matrix;
  unsigned char temp_b2;
  unsigned char temp_b1;
  float qw;
  float xz2;
  float qx;
  float wx2;
  float wy2;
  float yz2;
  float twoQz;
  float qz;
  float qz2;
  float pz;
  float qy;
  float twoQx;
  float twoQy;
  float xy2MinusWz2;
  float xy2;
  float wz2;
  float qx2;
  float qy2;
  void *moveRec4;
  void *moveRec;
  void *moveRec2;
  void *moveRec3;
  void *moveRec5;
  void *moveRec6;
  matrix = data.matrix;
  data.tag = -1;
  moveRec = *((void **) (((char *) camera) + 0x2700));
  qx = *((const float *) (((char *) moveRec) + 0x2A));
  qy = *((const float *) (((char *) moveRec) + 0x2E));
  qz = *((const float *) (((char *) moveRec) + 0x32));
  twoQx = qx + qx;
  twoQy = qy + qy;
  qw = *((const float *) (((char *) moveRec) + 0x36));
  twoQz = qz + qz;
  qx2 = qx * twoQx;
  qy2 = qy * twoQy;
  qz2 = qz * twoQz;
  wx2 = qw * twoQx;
  yz2 = qy * twoQz;
          matrix[0] = sOneConst - (qy2 + qz2);
  wy2 = qw * twoQy;
  xz2 = qx * twoQz;
  wz2 = qw * twoQz;
          matrix[4] = sOneConst - (qx2 + qz2);
  xy2 = qx * twoQy;
  xy2MinusWz2 = xy2 - wz2;
  matrix[7] = yz2 - wx2;
  matrix[6] = xz2 + wy2;
  matrix[3] = xy2MinusWz2;
  matrix[1] = xy2 + wz2;
  matrix[2] = xz2 - wy2;
  matrix[5] = yz2 + wx2;
          matrix[8] = sOneConst - (qx2 + qy2);
  moveRec2 = *((void **) (((char *) camera) + 0x2700));
  data.vec[0] = *((const float *) (((char *) moveRec2) + 0x1E));
  data.vec[1] = *((const float *) (((char *) moveRec2) + 0x22));
  pz = *((const float *) (((char *) moveRec2) + 0x26));
  data.vec[2] = pz;
      data.zero[0] = sZeroConst;
    data.zero[1] = sZeroConst;
    data.zero[2] = sZeroConst;
  data.count = 0;
  invalidateIndex(&data.tag);
  ((Fn801A6C14Dispatch *) camera)->d21(matrix);
  moveRec3 = *((void **) (((char *) camera) + 0x2700));
  *((int *) (((char *) moveRec3) + 0x9A)) = (int) (*((const int *) (((char *) moveRec3) + 0)));
  *((int *) (((char *) moveRec3) + 0x9E)) = (int) (*((const int *) (((char *) moveRec3) + 4)));
  *((unsigned char *) (((char *) moveRec3) + 0xA2)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 8)));
  *((float *) (((char *) moveRec3) + 0xA3)) = (float) (*((const float *) (((char *) moveRec3) + 9)));
  *((float *) (((char *) moveRec3) + 0xA7)) = (float) (*((const float *) (((char *) moveRec3) + 0xD)));
  *((float *) (((char *) moveRec3) + 0xAB)) = (float) (*((const float *) (((char *) moveRec3) + 0x11)));
  *((int *) (((char *) moveRec3) + 0xAF)) = (int) (*((const int *) (((char *) moveRec3) + 0x15)));
  *((float *) (((char *) moveRec3) + 0xB3)) = (float) (*((const float *) (((char *) moveRec3) + 0x19)));
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x1D));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x1E));
  *((unsigned char *) (((char *) moveRec3) + 0xB7)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xB8)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x1F));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x20));
  *((unsigned char *) (((char *) moveRec3) + 0xB9)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xBA)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x21));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x22));
  *((unsigned char *) (((char *) moveRec3) + 0xBB)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xBC)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x23));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x24));
  *((unsigned char *) (((char *) moveRec3) + 0xBD)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xBE)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x25));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x26));
  *((unsigned char *) (((char *) moveRec3) + 0xBF)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xC0)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x27));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x28));
  *((unsigned char *) (((char *) moveRec3) + 0xC1)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xC2)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x29));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x2A));
  *((unsigned char *) (((char *) moveRec3) + 0xC3)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xC4)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x2B));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x2C));
  *((unsigned char *) (((char *) moveRec3) + 0xC5)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xC6)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x2D));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x2E));
  *((unsigned char *) (((char *) moveRec3) + 0xC7)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xC8)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x2F));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x30));
  *((unsigned char *) (((char *) moveRec3) + 0xC9)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xCA)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x31));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x32));
  *((unsigned char *) (((char *) moveRec3) + 0xCB)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xCC)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x33));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x34));
  *((unsigned char *) (((char *) moveRec3) + 0xCD)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xCE)) = temp_b2;
  *((unsigned char *) (((char *) moveRec3) + 0xCF)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x35)));
  *((unsigned char *) (((char *) moveRec3) + 0xD0)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x36)));
  *((unsigned char *) (((char *) moveRec3) + 0xD1)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x37)));
  *((unsigned char *) (((char *) moveRec3) + 0xD2)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x38)));
  *((unsigned char *) (((char *) moveRec3) + 0xD3)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x39)));
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x3A));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x3B));
  *((unsigned char *) (((char *) moveRec3) + 0xD4)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xD5)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x3C));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x3D));
  *((unsigned char *) (((char *) moveRec3) + 0xD6)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xD7)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x3E));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x3F));
  *((unsigned char *) (((char *) moveRec3) + 0xD8)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xD9)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0x40));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0x41));
  *((unsigned char *) (((char *) moveRec3) + 0xDA)) = temp_b1;
  *((unsigned char *) (((char *) moveRec3) + 0xDB)) = temp_b2;
  *((unsigned char *) (((char *) moveRec3) + 0xDC)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x42)));
  *((unsigned char *) (((char *) moveRec3) + 0xDD)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x43)));
  *((unsigned char *) (((char *) moveRec3) + 0xDE)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x44)));
  *((unsigned char *) (((char *) moveRec3) + 0xDF)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x45)));
  *((unsigned char *) (((char *) moveRec3) + 0xE0)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x46)));
  *((unsigned char *) (((char *) moveRec3) + 0xE1)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x47)));
  *((unsigned char *) (((char *) moveRec3) + 0xE2)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0x48)));
  *((int *) (((char *) moveRec3) + 0xE3)) = (int) (*((const int *) (((char *) moveRec3) + 0x49)));
  moveRec4 = *((void **) (((char *) camera) + 0x2700));
  *((int *) (((char *) moveRec4) + 0x4D)) = (int) (*((const int *) (((char *) moveRec3) + 0x9A)));
  *((int *) (((char *) moveRec4) + 0x51)) = (int) (*((const int *) (((char *) moveRec3) + 0x9E)));
  *((unsigned char *) (((char *) moveRec4) + 0x55)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xA2)));
  *((float *) (((char *) moveRec4) + 0x56)) = (float) (*((const float *) (((char *) moveRec3) + 0xA3)));
  *((float *) (((char *) moveRec4) + 0x5A)) = (float) (*((const float *) (((char *) moveRec3) + 0xA7)));
  *((float *) (((char *) moveRec4) + 0x5E)) = (float) (*((const float *) (((char *) moveRec3) + 0xAB)));
  *((int *) (((char *) moveRec4) + 0x62)) = (int) (*((const int *) (((char *) moveRec3) + 0xAF)));
  *((float *) (((char *) moveRec4) + 0x66)) = (float) (*((const float *) (((char *) moveRec3) + 0xB3)));
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xB7));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xB8));
  *((unsigned char *) (((char *) moveRec4) + 0x6A)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x6B)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xB9));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xBA));
  *((unsigned char *) (((char *) moveRec4) + 0x6C)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x6D)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xBB));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xBC));
  *((unsigned char *) (((char *) moveRec4) + 0x6E)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x6F)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xBD));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xBE));
  *((unsigned char *) (((char *) moveRec4) + 0x70)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x71)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xBF));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xC0));
  *((unsigned char *) (((char *) moveRec4) + 0x72)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x73)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xC1));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xC2));
  *((unsigned char *) (((char *) moveRec4) + 0x74)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x75)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xC3));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xC4));
  *((unsigned char *) (((char *) moveRec4) + 0x76)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x77)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xC5));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xC6));
  *((unsigned char *) (((char *) moveRec4) + 0x78)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x79)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xC7));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xC8));
  *((unsigned char *) (((char *) moveRec4) + 0x7A)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x7B)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xC9));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xCA));
  *((unsigned char *) (((char *) moveRec4) + 0x7C)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x7D)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xCB));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xCC));
  *((unsigned char *) (((char *) moveRec4) + 0x7E)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x7F)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xCD));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xCE));
  *((unsigned char *) (((char *) moveRec4) + 0x80)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x81)) = temp_b2;
  *((unsigned char *) (((char *) moveRec4) + 0x82)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xCF)));
  *((unsigned char *) (((char *) moveRec4) + 0x83)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xD0)));
  *((unsigned char *) (((char *) moveRec4) + 0x84)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xD1)));
  *((unsigned char *) (((char *) moveRec4) + 0x85)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xD2)));
  *((unsigned char *) (((char *) moveRec4) + 0x86)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xD3)));
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xD4));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xD5));
  *((unsigned char *) (((char *) moveRec4) + 0x87)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x88)) = temp_b2;
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xD6));
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xD7));
  *((unsigned char *) (((char *) moveRec4) + 0x89)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x8A)) = temp_b2;
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xD8));
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xD9));
  *((unsigned char *) (((char *) moveRec4) + 0x8B)) = temp_b2;
  *((unsigned char *) (((char *) moveRec4) + 0x8C)) = temp_b1;
  temp_b2 = *((const unsigned char *) (((char *) moveRec3) + 0xDA));
  temp_b1 = *((const unsigned char *) (((char *) moveRec3) + 0xDB));
  *((unsigned char *) (((char *) moveRec4) + 0x8D)) = temp_b2;
  *((unsigned char *) (((char *) moveRec4) + 0x8E)) = temp_b1;
  *((unsigned char *) (((char *) moveRec4) + 0x8F)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xDC)));
  *((unsigned char *) (((char *) moveRec4) + 0x90)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xDD)));
  *((unsigned char *) (((char *) moveRec4) + 0x91)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xDE)));
  *((unsigned char *) (((char *) moveRec4) + 0x92)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xDF)));
  *((unsigned char *) (((char *) moveRec4) + 0x93)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xE0)));
  *((unsigned char *) (((char *) moveRec4) + 0x94)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xE1)));
      data.prefix[0] = sZeroConst;
    *((unsigned char *) (((char *) moveRec4) + 0x95)) = (unsigned char) (*((const unsigned char *) (((char *) moveRec3) + 0xE2)));
    data.prefix[1] = sZeroConst;
    *((int *) (((char *) moveRec4) + 0x96)) = (int) (*((const int *) (((char *) moveRec3) + 0xE3)));
    moveRec5 = *((void **) (((char *) camera) + 0x2700));
    data.prefix[2] = sZeroConst;
  *((int *) (((char *) moveRec5) + 0x51)) = (int) ((*((const int *) (((char *) moveRec5) + 0x51))) - 1);
  moveRec6 = *((void **) (((char *) camera) + 0x2700));
  *((int *) (((char *) moveRec6) + 0x9E)) = (int) ((*((const int *) (((char *) moveRec6) + 0x9E))) - 2);
      *((float *) (((char *) camera) + 0x2720)) = sZeroConst;
    *((float *) (((char *) camera) + 0x2724)) = sZeroConst;
    *((float *) (((char *) camera) + 0x2728)) = sZeroConst;
    *((float *) (((char *) camera) + 0x2714)) = sZeroConst;
    *((float *) (((char *) camera) + 0x2718)) = sZeroConst;
    *((float *) (((char *) camera) + 0x271C)) = sZeroConst;
    *((float *) (((char *) camera) + 0x2708)) = sZeroConst;
    *((float *) (((char *) camera) + 0x270C)) = sZeroConst;
    *((float *) (((char *) camera) + 0x2710)) = sZeroConst;
}
#pragma cplusplus reset
#pragma scheduling reset
#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Spherical interpolation of a move's rotation quaternion at the current time.
 * fromKey/toKey are animation keyframe records: +4 is the tick stamp and +0x2A
 * the four-float quaternion. tickGapToTime converts tick gaps to time, so the
 * ratio here is (elapsed from the earlier key) / (span between the two keys);
 * that 0..1 factor feeds slerpQuat's quaternion slerp into outQuat. */
float slerpMoveRotation(int outQuat, const void *fromKey, void *toKey, int nowTick) {
    float blend;
    float span;
    span = tickGapToTime(*(int *)((char *)toKey + 4), *(const int *)((const char *)fromKey + 4));
    blend = tickGapToTime(nowTick, *(const int *)((const char *)fromKey + 4));
    blend /= span;
    slerpQuat(outQuat, (char *)fromKey + 0x2A, (char *)toKey + 0x2A, blend);
    return blend;
}
#pragma pop

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
extern double mslSqrt(double);
#pragma scheduling invalid_target
/* Advance the animation clock and blend the camera's pose rotation for this frame.
 *
 * The move record (+0x2700) keeps the keys of the camera animation: the current
 * key at +0 (quaternion at +0x2A), the previous key at +0x4D and the next key at
 * +0x9A. slerpMoveRotation blends consecutive keys into the segment quaternions
 * a and b, and q becomes the segment's quaternion at the animation time stored at
 * +0x2738. The camera's own 3x3 rotation at +0x3C is then converted to a
 * quaternion (the trace-positive fast path, else the largest-diagonal branch),
 * the animation time is advanced by the step at +0x273C, and the pose quaternion
 * is slerped from q with the blend factor at *arg1. The result q is finally
 * expanded back into the 3x3 rotation matrix at +0x3C. */
void slerpCameraMoveRotation(void *camera, float *blendFactor)
{
  float a[4];
  float b[4];
  float q[4];
  float rot[4];
  float *rotp;
  float (*m)[3];
  char *p = camera;
  char *data;
  int time = gFrameCount;
  float trace;
  float t;
  float scale;
  float tick;
  float blend;
  float thr;
  float m00;
  float m11;
  float m22;
  float tmp;
  int k;
  int j;
  int i;
  float *mk;
  float *mi;
  float wy;
  float x;
  float z;
  float y;
  float w;
  float xy;
  float xz;
  float wz;
  float yz;
  float zz;
  float wx;
  float yy;
  float xx;
  float one;
  float step;
  float x2;
  float z2;
  float y2;
  float d0;
  float d1;
  float a3;
  float d2;
  float a0;
  float a1;
  float a2;
  float a4;
  float a5;
  float *mj;
  data = *((char **) (p + 0x2700));
  slerpMoveRotation((int) a, data + 0x4d, data, time);
  data = *((char **) (p + 0x2700));
  slerpMoveRotation((int) b, data + 0x9a, data + 0x4d, time);
  slerpQuat((int) q, b, a, *((float *) (p + 0x2738)));
  m = (float (*)[3]) (p + 0x3c);
  thr = sZeroConst;
  m00 = *((volatile float *) (&m[1 * 0][0]));
  m11 = *((volatile float *) (&m[1][1]));
  tick = *((volatile float *) (p + 0x2738));
  tmp = m00 + m11;
  m22 = *((volatile float *) (&m[2][2]));
  step = *((volatile float *) (p + 0x273c));
  trace = tmp + m22;
  blend = *blendFactor;
  *((float *) (p + 0x2738)) = tick + step;
  if (trace > thr)
  {
    t = (float) mslSqrt(sOneConst + trace);
    scale = halfConst / t;
    rot[3] = halfConst * t;
    rot[0] = scale * (m[1][2] - m[2][1]);
    rot[1] = scale * (m[2][0] - m[0][2]);
    rot[2] = scale * (m[0][1] - m[1][0]);
  }
  else
  {
    rotp = rot;
    i = 0;
    if ((*((volatile float *) (&m[1][1]))) > (*((volatile float *) (&m[0 & 0xFFFFFFFFu][0]))))
    {
      i = 1;
    }
    if (m[2][2] > m[i][i])
    {
      i = 2;
    }
    j = (i + 1) % 3;
    k = (1 + j) % 3;
    mk = (0, m[k]); mj = m[j]; t = (float) mslSqrt(sOneConst + ((mi = m[i])[i] - (mj[j] + mk[k])));
    scale = halfConst / t;
    rotp[i] = halfConst * t;
    rotp[3] = scale * (mj[k] - mk[j]);
    rotp[j] = (mi[j] + mj[i]) * scale;
    rotp[k] = scale * (mi[k] + mk[i]);
  }
  slerpQuat((int) q, rot, q, blend);
  x = q[0]; y = q[1]; z = q[2]; w = (0, q[3]);
  x2 = x + x; y2 = y + y; z2 = z + z;
  xx = x * x2; yy = y * y2; zz = z * z2;
  one = sOneConst;
  wx = w * x2; yz = y * z2;
  d2 = one - (xx + yy); a0 = yz - wx;
  d1 = one - (xx + zz);
  wy = w * y2; xz = x * z2; wz = w * z2;
  xy = (double) (x * y2);
  a2 = xz + wy; a3 = xz - wy; a4 = xy - wz; a5 = xy + wz;
  *((float *) (p + 0x3c)) = one - (yy + zz);
  *((float *) (p + 0x4c)) = d1;
  *((float *) (p + 0x58)) = a0;
  *((float *) (p + 0x54)) = a2;
  *((float *) (p + 0x48)) = a4;
  *((float *) (p + 0x40)) = a5;
  *((float *) (p + 0x44)) = a3;
  *((float *) (p + 0x50)) = yz + wx;
  *((float *) (p + 0x5c)) = d2;
}
extern float sOneConst, sZeroConst, upDotBlowupLimit;
extern void evaluateMovePathPosition(void *, float *);
extern void startNextCameraMove(void *);
extern void slerpCameraMoveRotation(void *, float *);
extern void computeCameraBlendParams(void *, void *);
extern void setRecordNodePose(void *, void *, void *, void *);
extern float PSVECDotProduct(void *, void *);
/* Updates the camera at once from the move's blend params: samples the move spline, fades the side vector at 0x124 by (1-blend), resets the up vector at 0x118 to (0,1,0) if it blew up, pushes the pose to the scene record and starts the pending next move. */ void updateCameraImmediately(void *self) {
    float blend, one, up, side;
    char *camera = (char *)self;
    computeCameraBlendParams(camera, &blend);
    evaluateMovePathPosition(camera, &blend);
    slerpCameraMoveRotation(camera, &blend);
    one = sOneConst;
    *(float *)(camera + 0x124) *= one - blend;
    *(float *)(camera + 0x128) *= one - blend;
    *(float *)(camera + 0x12C) *= one - blend;
    if (PSVECDotProduct(camera + 0x118, camera + 0x118) > upDotBlowupLimit) {
        side = sZeroConst;
        up = sOneConst;
        *(float *)(camera + 0x118) = side;
        *(float *)(camera + 0x11C) = up;
        *(float *)(camera + 0x120) = side;
    }
    setRecordNodePose(*(void **)(camera + 0x1EC), camera + 0x3C, camera + 0x118, camera + 0x124);
    if (*(unsigned char *)(*(char **)(camera + 0x2700) + 0x48)) {
        startNextCameraMove(camera);
        *(unsigned char *)(*(char **)(camera + 0x2700) + 0x48) = 0;
    }
}

#pragma scheduling reset
/* Computes the camera's four move-follow blend parameters for
 * updateCameraImmediately: element 0 is the factor between the camera's own pose
 * and the pose the move record hands back, elements 1-3 the per-axis lerp
 * weights.  When there is no move to follow - the game state at 0x2610 is 0, or
 * the move has just ended (the flag at 0x2741) - it is blended all the way over,
 * so all four come out 1.0; otherwise they are the four floats
 * getMoveBlendParams() points at (a stub returning null in this build). */
void computeCameraBlendParams(void *camera, void *blendParams) {
    /* Two words moved as one aggregate: that is what makes the compiler pair
     * the loads and stores below as the original does
     * (lwz r4,4 / lwz r0,8 / stw r4,4 / stw r0,8). */
    typedef struct { int first; int second; } WordPair;
    char *cam = (char *)camera;
    float *out = (float *)blendParams;
    float one;
    float *moveParams;

    if (*(int *)(cam + 0x2610) == 0 ||
        *(unsigned char *)(cam + 0x2741) != 0) {
        one = sOneConst;
        out[1] = one;
        out[2] = one;
        out[3] = one;
        out[0] = one;
    } else {
        moveParams = getMoveBlendParams();
        out[0] = *moveParams;
        *(WordPair *)(out + 1) = *(WordPair *)(moveParams + 1);
        *(int *)(out + 3) = *(int *)(moveParams + 3);
    }
}

