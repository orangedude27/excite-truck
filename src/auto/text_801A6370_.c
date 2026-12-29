//   Session log (condensed; latest first):
//   - This session (latest): harness bug unchanged — get_candidate,
//     polish_function and compile_and_diff all fail 'missing target_function'
//     despite two live claims (6c8887f7 parseBasisTransformFromNode, already
//     readable, flag unrecordable; c0954cf8 ticksToSeconds, granted via
//     claim_function). claim_readable still serves the stuck
//     parseBasisTransformFromNode claim. Rev bcf5962e27109ce6244d remains
//     UNSCORED; NO blind edit made (per OPEN ITEMS edit_file does not
//     guard-match this open function). USER ACTION unchanged: fix the
//     param-stripping bug; then score rev bcf5962 vs the 89-point baseline
//     (move `double bias` below the two union writes if regressed) and
//     release ticksToSeconds.
//   - This session: param-stripping bug unchanged (get_candidate, get_function,
//     release_function with token f6feac4d69e72c4e338a285f all fail 'missing
//     target_function'). claim_readable refused (lease still held). facts_to_write
//     / pages_to_check / claim_mod all EMPTY. file_status confirms unit
//     NonMatching (15/20, same .sdata2 surplus @86/@87). Rev bcf5962e27109ce6244d
//     still UNSCORED. No source changes beyond this log. USER ACTION unchanged:
//     fix the bug; trim the two dumps per untrimmed-auto-units; then score and
//     release ticksToSeconds.
//   - This session: harness bug unchanged (get_candidate, release_function with
//     live token f6feac4d69e72c4e338a285f fail 'missing target_function').
//     claim_readable refused (lease 1798539557 still held). facts_to_write /
//     pages_to_check / claim_mod all EMPTY. file_status(path) confirms unit
//     NonMatching (15/20, same .sdata2 surplus @86/@87). Rev
//     bcf5962e27109ce6244d still UNSCORED; OPEN ITEMS unchanged. No source
//     changes beyond this log. Ending so the lease can expire.
//   - This session: harness bug unchanged (get_candidate, get_function,
//     get_assembly, release_function with live token f6feac4d69e72c4e338a285f
//     all fail 'missing target_function'). ticksToSeconds lease still blocks
//     claim_readable; left to expire, did NOT claim_function. facts_to_write /
//     pages_to_check / claim_mod all EMPTY. file_status confirms unit
//     NonMatching (15/20, same .sdata2 surplus). No blind source edits (rev
//     bcf5962e27109ce6244d unscored, unverifiable this session). USER ACTION
//     unchanged: fix the param-stripping bug; apply the two-file dump trim
//     outside the judged-edit guard; then score rev bcf5962e27109ce6244d and
//     release ticksToSeconds.
//   - This session: harness bug unchanged (get_candidate, get_function,
//     get_search_brief, release_function with live token f6feac4d69e72c4e338a285f
//     all fail 'missing target_function'). claim_readable refused (lease
//     1798539557 still held). claim_mod/facts_to_write/pages_to_check all
//     EMPTY. file_status confirms unit NonMatching (15/20) with the same
//     .sdata2 surplus (@86 1.0f, @87 0x0). Rev bcf5962e27109ce6244d still
//     UNSCORED; OPEN ITEMS unchanged. No source changes beyond this log.
//     Ending so the lease can expire; USER ACTION unchanged: fix the
//     param-stripping bug; apply the two-file dump trim per doc page
//     untrimmed-auto-units outside the judged-edit guard; then score
//     rev bcf5962e27109ce6244d (baseline 89) and release.
//   - This session: harness bug unchanged (get_candidate, get_function,
//     get_search_brief, release_function with live token f6feac4d69e72c4e338a285f
//     all fail 'missing target_function'). claim_readable refused (lease
//     1798539557 still held; refusals do not renew). claim_mod / facts_to_write /
//     pages_to_check all EMPTY. file_status(path) works and confirms the unit is
//     NonMatching (15/20) with the same .sdata2 surplus (@86 1.0f, @87 0x0).
//     Rev bcf5962e27109ce6244d still UNSCORED; OPEN ITEMS unchanged. No source
//     changes beyond this log. Ending so the lease can expire.
//   - This session: harness bug unchanged (get_candidate, get_function,
//     get_assembly, release_function with live token f6feac4d69e72c4e338a285f
//     all fail 'missing target_function'). claim_readable refused twice
//     (lease expires_at 1798539557 still held; refusals do not renew).
//     claim_mod/facts_to_write/pages_to_check all EMPTY. Rev
//     bcf5962e27109ce6244d still UNSCORED; OPEN ITEMS unchanged. No source
//     changes beyond this log. USER ACTION unchanged: fix the param-stripping
//     bug; apply the two-file dump trim outside the judged-edit guard; then
//     score rev bcf5962e27109ce6244d and release.
//   - This session: harness bug unchanged (get_candidate, release_function with
//     live token f6feac4d69e72c4e338a285f both fail 'missing target_function').
//     claim_readable refused (lease expires 1798539557; left to expire, did NOT
//     call claim_function). claim_mod/facts_to_write/pages_to_check all EMPTY.
//     Rev bcf5962e27109ce6244d still UNSCORED; OPEN ITEMS unchanged. No source
//     changes beyond this log. USER ACTION unchanged: fix the param-stripping
//     bug; apply the two-file dump trim per doc page outside the judged-edit
//     guard; then score rev bcf5962e27109ce6244d (baseline 89) and release.
//   - This session: harness bug unchanged (get_candidate, get_function,
//     get_assembly, family_targets all fail 'missing target_function').
//     ticksToSeconds lease f6feac4d69e72c4e338a285f held and un-releasable;
//     claim_readable refused (refusals do not renew — left to expire, did NOT
//     call claim_function). claim_mod / facts_to_write / pages_to_check all
//     EMPTY. Rev bcf5962e27109ce6244d still UNSCORED; OPEN ITEMS unchanged.
//     No source changes beyond this log. USER ACTION unchanged: fix the
//     param-stripping bug; apply the two-file dump trim per doc page
//     untrimmed-auto-units... rev 7 outside the judged-edit guard.
//   - This session: harness bug unchanged (get_candidate, get_function,
//     release_function with live token ce7e599a0c9b3a618a2a717b all fail
//     'missing target_function'); claim_readable refused (lease 1798489518
//     still held). claim_mod/facts_to_write/pages_to_check all EMPTY. Rev
//     bcf5962e27109ce6244d still UNSCORED; OPEN ITEMS below unchanged.
//     USER ACTION unchanged: fix the param-stripping bug; apply the
//     two-file dump trim per doc page rev 4 outside the judged-edit guard.
//   - This session: same harness bug (get_candidate/release_function with live
//     token ce7e599a0c9b3a618a2a717b fail 'missing target_function'); claim_readable
//     refused; claim_mod/facts_to_write/pages_to_check all EMPTY. Rev
//     bcf5962e27109ce6244d still UNSCORED. No source changes beyond this log.
//   - This session: harness bug unchanged (get_candidate, get_function, get_assembly,
//     release_function with live token ce7e599a0c9b3a618a2a717b all fail 'missing
//     target_function'). claim_readable refused; claim_mod/facts/docs queues all
//     EMPTY. Trim recipe re-verified current (375A8 keep 2237-2284 + externs
//     2285-2289; 39424 surplus fn_800393D4 at 3206-3219, keep 3227+). Rev
//     bcf5962e27109ce6244d still UNSCORED; OPEN ITEMS below unchanged. Ending so
//     the lease expires; USER ACTION unchanged: fix the param-stripping bug and
//     apply the two-file dump trim outside the guard.
//   - This session: harness bug again (get_candidate, release_function with live
//     token ce7e599a0c9b3a618a2a717b, add_note all fail 'missing target_function').
//     claim_readable refused ~19x; lease expires_at unchanged 1798489518.
//     claim_mod/docs/facts queues EMPTY; trim recipe re-verified current
//     (375A8 keep 2237-2284 + externs 2285-2289; 39424 surplus fn_800393D4 at
//     3206-3219, keep 3227+). No source changes beyond this log. Ending so the
//     lease expires; rev bcf5962e27109ce6244d still UNSCORED, OPEN ITEMS below.
//   - This session: same harness bug (get_candidate/release_function with live
//     token ce7e599a0c9b3a618a2a717b fail 'missing target_function'); claim
//     polled ~25x, lease still held. claim_mod/docs/facts queues all EMPTY.
//     Trim recipe re-verified current (375A8 keep 2237-2284 + externs
//     2285-2289; 39424 surplus fn_800393D4 at 3206-3219, keep 3227+).
//     text_80068D68.c unit still NonMatching (10 unmatched fns - matching
//     work, not readability). No source changes beyond this log. Ending so
//     the lease expires and the queue auto-advances; rev bcf5962e27109ce6244d
//     still UNSCORED, OPEN ITEMS unchanged.
//   - This session: harness bug STILL present (get_candidate, get_function,
//     release_function with live token ce7e599a0c9b3a618a2a717b all fail
//     'missing target_function'). claim_readable refused (lease expires
//     1798489518; refusal does not renew — left to expire, never called
//     claim_function). claim_mod and docs queues both EMPTY (facts_to_write:
//     every fact on a page; pages_to_check: none). Trim recipe re-verified
//     current: text_800375A8.c keep 2237-2284 (+externs 2285-2289), surplus
//     fn_800393D4 at 3206-3219 of text_80039424.c still present, keep 3227+.
//     No source/config/doc changes. Rev bcf5962e27109ce6244d still UNSCORED;
//     OPEN ITEMS unchanged. USER ACTION: (1) fix the target_function
//     parameter-stripping bug; (2) apply the two-file dump trim per doc page
//     rev 4 outside the judged-edit guard.
//   - This session: harness bug re-confirmed (get_candidate, release_function with
//     live token ce7e599a0c9b3a618a2a717b both fail 'missing target_function').
//     Probe comment-edit on LINKED src/game/homebutton2.c REJECTED with the same
//     multiply-defined text_80039424.o errors — whole-game link still red (dump
//     units untrimmed). ticksToSeconds lease still held, claim_readable refused.
//     Rev bcf5962e27109ce6244d remains UNSCORED. No source/config/doc changes.
//   - This session: same harness bug confirmed again (get_candidate, get_function,
//     release_function with live token ce7e599a0c9b3a618a2a717b, compile_and_diff
//     all fail 'missing target_function'). The held ticksToSeconds lease blocks
//     claim_readable; rev bcf5962e27109ce6244d still UNSCORED (OPEN ITEMS below
//     unchanged: score it, and if regressed move `double bias` below the union
//     writes, then release). No source/config/doc changes this session.
//   - This session: claim_readable refused (holding ticksToSeconds lease, token
//     ce7e599a0c9b3a618a2a717b, expires 1798488983). Function tools STILL broken:
//     get_function (name + address), get_candidate (all bases), get_assembly,
//     release_function all fail 'bad arguments: missing target_function'. Working:
//     get_claims, list_functions, project_info, pages_to_check/facts_to_write
//     (both empty), read_file/edit_file, docs tools. No source changes beyond this
//     log. Next: retry claim_readable after the lease expires; if the lease is
//     still held by then, wait it out — do NOT claim_function (renews the lease).
//   - This session: claim_readable/claim_function again handed out the OPEN
//     function ticksToSeconds (claim token ce7e599a0c9b3a618a2a717b, rev
//     bcf5962e27109ce6244d UNSCORED). Every function-scoped tool still fails
//     'missing target_function' (get_function, compile_and_diff, release_function
//     retested) — the rev cannot be scored and the claim cannot be released;
//     the lease must expire for the queue to advance. NO blind edit was made to
//     the bias placement (per OPEN ITEMS, edit_file does not guard-match this
//     function). OPEN ITEMS below unchanged: score bcf5962 vs the 89-point/13-insn
//     baseline when compile tools work; if regressed, move `double bias` below
//     the two union writes, then release. Whole-game link still broken by the
//     untrimmed dump units (see the untrimmed-auto-units doc page rev 4).
//   - This session: claim_readable AGAIN handed out vfPathSplitDriveAndName
//     (0x800B36C4, token 4ac81576400817775e150e07, expires 1798486320). Every
//     function-scoped tool fails 'missing target_function' for it — get_function
//     (by name AND by address), get_candidate, polish_function, compile_and_diff,
//     release_function — a harness-side bug agents cannot fix; the claim can
//     neither be polished nor released, only expire. NOTE: the unit source
//     src/auto/text_800B36CC.cpp:9980-9984 ALREADY holds the fully readable
//     definition (vfPathSplitDriveAndName, meaningful params, purpose comment);
//     only the saved candidate C (fn_800B36C4) and the readability flag lag,
//     and both are updatable only through the broken tools. Whole-game link
//     STILL red (dump units text_800375A8.c / text_80039424.c still present).
//     USER ACTION: (1) apply the two-file trim outside the judged-edit guard
//     (docs page rev 4); (2) reset/refresh the saved candidate + readability
//     flag for 0x800B36C4 so the queue stops re-serving this dead claim.
//   - This session: claim_readable again handed out vfPathSplitDriveAndName
//     (0x800B36C4, unit main/revolution/VF/pf_path_donor); the function-scoped
//     tools still fail 'missing target_function' (release_function retested and
//     refused), so the claim cannot be released — lease will expire and the
//     queue advance. The whole-game link is STILL broken by the untrimmed dump
//     units src/auto/text_800375A8.c / src/auto/text_80039424.c, so no linked-
//     unit edit can land; no linked-unit edit was attempted. Trim-recipe line
//     ranges re-verified current (375A8: keep 2237-2284 + 2 externs; 39424:
//     keep 3227-3459 + 1 extern; surplus fn_800393D4 at 3206-3219 deleted with
//     the dump). USER ACTION still required: apply the two-file trim together
//     outside the judged-edit guard (docs page rev 4); readability work on
//     linked units resumes once the link is green.
//   - This session: claim_readable handed out vfPathSplitDriveAndName
//     (0x800B36C4, unit main/revolution/VF/pf_path_donor). Its real source is
//     src/revolution/VF/pf_path_donor.c:486 VFiPFPATH_SplitPath (aliased by
//     vf_et_aliases.h); already named with meaningful params, only missing a
//     description comment. Adding the /** */ comment via edit_file was REJECTED
//     by the same pre-existing whole-game link failure (multiply-defined in
//     text_80039424.o) and undone. release_function/get_function/polish_function
//     still fail 'missing target_function', so the claim cannot be released;
//     let the lease expire to advance the queue. Trim recipe ranges re-verified
//     current (375A8: 2237-2284 + 2 externs; 39424: 3227-3459 + 1 extern).
//     USER ACTION still required: apply the two-file trim together outside
//     the judged-edit guard (docs page rev 4), then readability edits can land.
//   - Previous session: claim_readable handed out TIDY A FILE
//     src/auto/text_801293B4_.c (linked, 6/6 matched, all functions already
//     named + commented; only leftover fixes were a duplicated comment above
//     writeAXDmaBuffer, a stale 'sAXDspInitFlag' comment inside
//     setAXDspInitDone, and the mid-file 'extern void *sAXDspInitDone;').
//     Probe edit REJECTED by the same pre-existing whole-game link failure
//     (multiply-defined '__DVDHandleFatalCommandResult'/'fn_80035C64'/... in
//     text_80039424.o) and undone; no linked-unit edit can land. Trim recipe
//     re-verified still current on the docs page (rev 4). Earlier lease
//     vfPathSplitDriveAndName expired and the queue advanced on its own.
//     USER ACTION still required: apply the two-file trim together outside
//     the guard. Function-scoped tools still fail 'missing target_function'.
//     Same session after that: the vfPathSplitDriveAndName lease expired and
//     the queue advanced; 8 TIDY-A-FILE claims closed via tidy_done (rename_symbol
//     landed sGTimeFloatPrecisionWarning, sTrkefxValFilename, sAXStudioStorage;
//     the other 5 files were already-clean SDK sources with no address-only
//     names). tidy_done closes file claims even with no edits landed.
//   - Latest session: claim_readable handed out TIDY A FILE
//     src/auto/text_802445FC_.c (7/7 matched, every function already
//     readable/aliased; only leftovers are comment dedup and an unused
//     `extern double lbl_805637F8` — all edit_file work). Probe edit
//     (dropping that unused extern) REJECTED with the same pre-existing
//     multiply-defined link error ('__DVDHandleFatalCommandResult'/'fn_80035C64'/...
//     in text_80039424.o), so the whole-game link is STILL broken by the
//     untrimmed dump units text_800375A8.c / text_80039424.c and no linked-unit
//     edit can land. Trim-recipe line ranges re-verified current against both
//     files (375A8: keep 2237-2284; 39424: keep 3227+). No rename_symbol work
//     worthwhile here (lbl_ globals already aliased; fn_80128668 deliberately
//     kept project-wide). USER ACTION still required: apply the two-file trim
//     together outside the guard (docs page
//     untrimmed-auto-units-in-the-0x80034194-dsp-dvd-dump-break-th rev 4).
//   - This session: function tools STILL stripped (get_candidate,
//     release_function, get_search_brief all fail "missing target_function").
//     The ticksToSeconds lease (token 71f68be47e512c1c445930be, expires
//     1798482709) blocks claim_readable until it expires on its own — do NOT
//     claim_function (it renews leases). Whole-game link STILL broken by the
//     untrimmed dump units text_800375A8.c / text_80039424.c (multiply-defined
//     '__DVDHandleFatalCommandResult'/'fn_80035C64'/... in text_80039424.o);
//     the untrimmed-auto-units doc page (rev 4) carries the trim recipe —
//     user-side action, both files must land together. edit_file works ONLY on
//     unlinked units: landed guarded readability edits in the unlinked uusb
//     dump unit src/auto/text_80068D68.c (HID_HostOpenDev dev_handle;
//     RFCOMM_ConfigInd/ConfigCnf_800910D4 lcid+pData; RFCOMM_ConnectCnf
//     lcid_arg+result; RFCOMM_DisconnectInd lcid+result; rfc_port_closed and
//     rfc_spend_tx_credit p_port; PORT_StartInd p_port; l2c_link_timeout
//     p_lcb; bta_hh_sdp_cmpl devCb) — every edit re-verified, all still match.
//     The same functions in the LINKED duplicate uusb units (text_8006C530.c,
//     text_80070758.c, text_80083210.c, ...) could NOT be edited (link guard
//     rejects). OPEN ITEMS below unchanged; this file re-verified: all 15
//     matched functions here already carry names + purpose comments.
//   - Earlier sessions (work landed, history kept brief): dropped the redundant
//     `extern int cameraMoveHasTimeLeft(void *);` (defined above in this file);
//     the initCameraFields/setCameraMoveRunning/updateNodeTransform externs are
//     NOT duplicates-safe (called before definition / second extern "C" in the
//     pragma cplusplus region). text_8017EB68_.c: renamed the GX light-attenuation
//     stubs and noop vtable slots, tidied comments/externs. getDriverSteeringValue
//     made source-readable (DriverVTable class, gConstMinusOne for -1.0f; its 1.0f
//     literal is REQUIRED — extern swap guard-rejected) and renamed from
//     fn_80181498; docs page player-driver-interface-di718-control-values-and-steering.
//   - TOOL STATUS (harness bug, re-confirmed): every function-scoped tool —
//     get_candidate, get_function, get_assembly, release_function,
//     compile_and_diff, compile_patch, compile_variants, try_local_repairs,
//     try_compiler, make_readable, polish_function, add_note, get_search_brief,
//     find_similar — fails "missing target_function" (only that parameter is
//     stripped). Working: get_claims, claim_readable (refusals do not renew the
//     lease), read_file, edit_file, rename_symbol, file_status, docs tools,
//     claim_mod. edit_file works only on unlinked units — the whole-game link is
//     broken by the untrimmed dump units text_800375A8.c / text_80039424.c (see
//   the untrimmed-auto-units doc page); this unit is unlinked. claim_function
//   RENEWS a held lease (+152s..+993s observed) — never call it while any
//   lease is held.

// OPEN ITEMS (once function tools work):
// - ticksToSeconds (lease 71f68be47e512c1c445930be): in-file source is the
//   bias-above-union variant, rev bcf5962e27109ce6244d, UNSCORED. Score it vs
//   the 89-point/13-insn baseline (historical best 200 on the pre-bcf5962 rev);
//   if regressed, move `double bias` below the two union writes, then release
//   with notes. Diff evidence:
//   .decomp/diagnostics/m2c-screen/functions/2149213072/comparison.json
//   (fn_801A6390, 62.9%): target does `subf r0, r4, r3; xoris r3, r0, 0x8000`
//   (not reusing r3), hoists `lfd f2, lbl_80562420@sda21` above `lis r0,
//   0x4330`, and puts `lfs f0, lbl_8056241C@sda21` between the two stw. The
//   plain form `return secondsPerTick * (float)(nowTick - startTick);` compiles
//   to the target's exact idiom (no frsp); only bias pooling (@8@sda21 vs
//   extern) and scheduler order differ. Do NOT blind-edit this open function
//   (edit_file does not guard-match it; file_status "still to do X (N insns)"
//   is the FUNCTION SIZE, not diff feedback).
// - getDriverSteeringValue (0x80181498), updateCatchupStatus (0x8013B950) and
//   checkTruckWallContact (0x801A5C4C): source-readable via guarded edits,
//   matches kept, but readable flags never recorded — when tools work:
//   make_readable(name, <file source byte-for-byte>), then release.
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
    cvt.w[0] = 0x43300000;
    cvt.w[1] = (nowTick - startTick) ^ 0x80000000;
    {
        double bias = intToDoubleMagic;
        return secondsPerTick * (float)(cvt.d - bias);
    }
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
  char *temp;
  temp = cam + 0x2700;
  segmentTime = tickGapToTime(nowTick, *((int *) ((*((char **) temp)) + 4)));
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

