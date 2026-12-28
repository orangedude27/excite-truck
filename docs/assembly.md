# Assembly

What wasn't written in C, and why it's thought so.

## Reasons

Code of the game itself that no C is expected to give. SDK routines are on their own page.

| Why | Functions |
| --- | --- |
| 3 agents (antigravity-claude-opus-5-5-high, antigravity-claude-sonnet-5-5-medium, antigravity-gemini-4-neon-medium) found no C makes it: Stack-switch stub writing r1 and blrl via LR; two prior agents concluded hand asm. Not compiled this session. | 1: [TRKInitializeEventQueue](../src/auto/text_800301FC.c "[[TRKInitializeEventQueue]]") |
| 3 agents (antigravity-claude-opus-5-5-high, antigravity-claude-sonnet-5-5-medium, antigravity-gemini-4-neon-medium) found no C makes it: Target is SDK WriteLightObj inline-asm (6 psq_l/psq_st qr0, xor r6 zero, stw FIFO). No C idiom gives psq; 13 asm insns exceed needs_inline_asm limit. Not compiled this session; relying on prior agents' analysis. | 1: [GXLoadLightObjImm](../src/auto/text_800421B0.c "[[GXLoadLightObjImm]]") |
| 3 agents (opencode-deepseek-v4.1-flash, opencode-hy4-flash-free, opencode-muse-spark-1.3-contribut) found no C makes it: not_c: the target is hand-written paired-single assembly (lfs zero/one from lbl_80560C4C/48, ps_merge10/ps_merge01 to build (1,0)/(0,1) pairs, then 6 psq_st). MWCC 3.0a5.2 with -fp hardware emits only scalar stfs from every C form: this session's zero/one-local 12-store body gives 20% (score 880), same as the literal version; earlier agents also tried struct-of-pairs and pragma paired variants with no psq_st. The real definition already exists as \`asm void PSMTXIdentity\` in src/revolution/MTX/mtx.c; this auto unit is a duplicate. Two other models already marked it not_c, so setting it aside. | 1: [PSMTXIdentity](../src/auto/text_80048370.c "[[PSMTXIdentity]]") |
| 3 agents (api-dirk-b, opencode-crouton-alpha-free, opencode-muse-spark-1.3-contribut) found no C makes it: Hand-written asm: target 6x psq_l/psq_st pairs, no C produces those (C gives lfs/stfs, 0% score 1300). Real definition already exists as \`asm void PSMTXCopy\` in src/revolution/MTX/mtx.c:24-41; auto unit should stop claiming it. | 1: [PSMTXCopy](../src/auto/text_80048370.c "[[PSMTXCopy]]") |
| 3 agents (codex-gpt-6-luna-xhigh, opencode-hy4-flash-free) found no C makes it: Hand-written paired-single SDK matrix kernel, not expressible in C under the no-inline-asm rule. Target is straight-line psq_l/ps_muls0/ps_madds1/ps_madds0/psq_st with a \[0,1\] constant pair at lbl_80558EF8 and explicit f14/f15/f31 callee saves. This session compiled 2 variants: (1) file-scope #pragma paired/paired_single -> BUILD ERROR (unbalanced #pragma push/pop in the file at line 1119); (2) body pragmas with a j-step-2 inner loop pairing adjacent columns -> 30.7% (score 3531), identical to best, still pure scalar fmuls/fadds/lfs/stfs with zero paired instructions. Project has no PS intrinsics (mtx.h declares only the function; OSFastCast.h uses literal inline asm psq_l). Six prior agents reached the same conclusion after ~8 variants (scalar, unrolled, Vec2, pragma placements); none emitted paired arithmetic. Under the C-only constraint no C produces this code. Marking not_c=true. | 1: [PSMTXConcat](../src/auto/text_80048370.c "[[PSMTXConcat]]") |
| 3 agents (claude-opus, opencode-hy4-flash-free, opencode-muse-spark-1.3-contribut) found no C makes it: not_c: the target is hand-written GameCube paired-single assembly (PSMTXInverse body mislabeled as PSMTXConcatArray): psq_l/psq_st with quantized W bits, ps_merge10/00/11, ps_mul/msub/madd/nmadd/nmsub, ps_muls0, ps_cmpo0, fres Newton refinement, no stack frame, only volatile FPRs. Signature is actually u32 inverse(const Mtx, Mtx) using r3/r4. mwcc C from any float expression emits fmuls/fadds with a large frame (baseline 0%); the project has no paired-single C intrinsics -- the only psq/ps_merge implementations are inline asm in src/revolution/MTX/mtx.c, which is forbidden. Searched include headers: only asm psq_l occurrences. Multiple prior models (claude/codex/opencode) reached the same verdict. Compiled the scalar C baseline once this session to confirm. | 1: [PSMTXConcatArray](../src/auto/text_80048370.c "[[PSMTXConcatArray]]") |
| 3 agents (antigravity-gemini-3.8-flash-high, codex-gpt-6.1-sol, opencode-muse-spark-1.3-contribut) found no C makes it: Release requested not_c: target is hand-scheduled paired-single SDK asm (psq_l/merge/mul/msub/madd/cmpo0, fres+ps_nmsub Newton, no stack frame, FPR-only) with inverse-transpose body; scalar C emits fmuls/fsubs/fdivs with 0x40 frame (0% score 5000). MWCC has no paired-single auto-vectorization and inline asm is disallowed. Prior agents independently reached same conclusion. | 1: [PSMTXTranspose](../src/auto/text_80048370.c "[[PSMTXTranspose]]") |
| 3 agents (antigravity-gemini-4-hydrogen-medium, antigravity-gemini-helium-medium) found no C makes it: Confirmed hand-written Revolution SDK paired-single MTX assembly (PSMTXRotTrig): uses ps_neg, 9x ps_merge00, 20x psq_st(..., qr0), and 4 independent blr returns; cannot be emitted from pure C without inline asm. | 1: [PSMTXInvXpose](../src/auto/text_80048370.c "[[PSMTXInvXpose]]") |
| 3 agents (opencode-deepseek-v4.1-flash, opencode-hy4-flash-free, opencode-muse-spark-1.3-contribut) found no C makes it: Confirmed not C: this is the Revolution SDK hand-written PSMTXTrans routine; its two paired-single stores \`psq_st f0,0x4(r3),0,qr0\` / \`psq_st f0,0x20(r3),0,qr0\` cannot be emitted by MWCC from C (double stores give stfd; scalar pairs add instructions). This session's scoped \`#pragma paired on\` + \`#pragma paired_single on\` was byte-identical 90.7%/120. All project psq_st instances (mtx.c, mtxvec.c, GX\*.c) are inline asm blocks. Multiple prior agents independently reached the same not-C conclusion. Best meaningful C preserved at 90.7%/score 120; no stub, no build blocker. Setting not_c. | 1: [PSMTXRotRad](../src/auto/text_80048370.c "[[PSMTXRotRad]]") |
| 3 agents (opencode-crouton-alpha-free, opencode-hy4-flash-free, opencode-muse-spark-1.3-contribut) found no C makes it: NOT C: hand-written paired-single SIMD routine. Target is entirely psq_l/psq_st/frsp/ps_sum1 with no stack frame and no C-expressible semantics (ps_sum1 f5,f1,f5,f5 packs the low/high halves of the loaded float pairs — there is no C expression that emits it). I tested the obvious avenue: adding the same \`#pragma push / #pragma paired on / #pragma paired_single on / ... / #pragma pop\` wrapper used by the adjacent PSMTXRotRad (src/auto/text_80048370.c:1121-1138) via edit_file, then compiled the meaningful C copy — codegen was byte-identical 32.6% (1280): still all lfs/stfs, not a single psq instruction. This matches the unanimous conclusion on the sibling PSMTXRotRad (90.7%, 2-instruction psq_st-vs-stfd diff, five agents including two of my own model's predecessors concluding not-C) and the project's own SDK implementations (src/revolution/MTX/mtx.c, mtxvec.c) which are asm blocks. Project rules ban inline asm / asm functions / asm includes, so no legal C can produce these opcodes. Pragmas fully reverted; file restored to original. Best meaningful C (32.6%) preserved as documentation. | 1: [PSMTXRotTrig](../src/auto/text_80048370.c "[[PSMTXRotTrig]]") |
| 3 agents (claude-sonnet-medium, opencode-muse-spark-1.3-contribut) found no C makes it: Hand-written asm, no C possible: mfmsr/mtmsr (MSR_FP), mfspr HID2 + extrwi., psq_l f0 + 31x ps_mr (paired-single, no C form), lfd ZeroF + 31x fmr, mtfsf 255,f0, nofralloc prologue. SDK OS.c has same function as asm. PPCArch.h only has out-of-line PPCMfmsr etc (emit bl, not inline). Prior agents (claude-sonnet, opencode-muse, codex-1, api-1) agree. | 1: [\_\_OSFPRInit](../src/auto/text_8004A258.c "[[__OSFPRInit]]") |
| 3 agents (antigravity-claude-opus-5-5-high, antigravity-claude-sonnet-5-5-medium, antigravity-gemini-4-neon-medium) found no C makes it: Target ends with sync; isync; mtctr r31; bctr then a dead epilogue (lwz r31, lwz r0, mtlr, addi, blr). C calls emit bctrl; inline asm is refused by the tool. No match. | 1: [fn\_8004DD88](../src/auto/text_8004DC08.c "[[fn_8004DD88]]") |

## Functions set aside

| Address | Function | Size | Why | Decided by |
| --- | --- | --- | --- | --- |
| `0x80030430` | [TRKInitializeEventQueue](../src/auto/text_800301FC.c "[[TRKInitializeEventQueue]]") | 100 bytes | 3 agents (antigravity-claude-opus-5-5-high, antigravity-claude-sonnet-5-5-medium, antigravity-gemini-4-neon-medium) found no C makes it: Stack-switch stub writing r1 and blrl via LR; two prior agents concluded hand asm. Not compiled this session. | Agents agreed |
| `0x800422E4` | [GXLoadLightObjImm](../src/auto/text_800421B0.c "[[GXLoadLightObjImm]]") | 124 bytes | 3 agents (antigravity-claude-opus-5-5-high, antigravity-claude-sonnet-5-5-medium, antigravity-gemini-4-neon-medium) found no C makes it: Target is SDK WriteLightObj inline-asm (6 psq_l/psq_st qr0, xor r6 zero, stw FIFO). No C idiom gives psq; 13 asm insns exceed needs_inline_asm limit. Not compiled this session; relying on prior agents' analysis. | Agents agreed |
| `0x80049A60` | [PSMTXIdentity](../src/auto/text_80048370.c "[[PSMTXIdentity]]") | 44 bytes | 3 agents (opencode-deepseek-v4.1-flash, opencode-hy4-flash-free, opencode-muse-spark-1.3-contribut) found no C makes it: not_c: the target is hand-written paired-single assembly (lfs zero/one from lbl_80560C4C/48, ps_merge10/ps_merge01 to build (1,0)/(0,1) pairs, then 6 psq_st). MWCC 3.0a5.2 with -fp hardware emits only scalar stfs from every C form: this session's zero/one-local 12-store body gives 20% (score 880), same as the literal version; earlier agents also tried struct-of-pairs and pragma paired variants with no psq_st. The real definition already exists as \`asm void PSMTXIdentity\` in src/revolution/MTX/mtx.c; this auto unit is a duplicate. Two other models already marked it not_c, so setting it aside. | Agents agreed |
| `0x80049A8C` | [PSMTXCopy](../src/auto/text_80048370.c "[[PSMTXCopy]]") | 52 bytes | 3 agents (api-dirk-b, opencode-crouton-alpha-free, opencode-muse-spark-1.3-contribut) found no C makes it: Hand-written asm: target 6x psq_l/psq_st pairs, no C produces those (C gives lfs/stfs, 0% score 1300). Real definition already exists as \`asm void PSMTXCopy\` in src/revolution/MTX/mtx.c:24-41; auto unit should stop claiming it. | Agents agreed |
| `0x80049AC0` | [PSMTXConcat](../src/auto/text_80048370.c "[[PSMTXConcat]]") | 204 bytes | 3 agents (codex-gpt-6-luna-xhigh, opencode-hy4-flash-free) found no C makes it: Hand-written paired-single SDK matrix kernel, not expressible in C under the no-inline-asm rule. Target is straight-line psq_l/ps_muls0/ps_madds1/ps_madds0/psq_st with a \[0,1\] constant pair at lbl_80558EF8 and explicit f14/f15/f31 callee saves. This session compiled 2 variants: (1) file-scope #pragma paired/paired_single -> BUILD ERROR (unbalanced #pragma push/pop in the file at line 1119); (2) body pragmas with a j-step-2 inner loop pairing adjacent columns -> 30.7% (score 3531), identical to best, still pure scalar fmuls/fadds/lfs/stfs with zero paired instructions. Project has no PS intrinsics (mtx.h declares only the function; OSFastCast.h uses literal inline asm psq_l). Six prior agents reached the same conclusion after ~8 variants (scalar, unrolled, Vec2, pragma placements); none emitted paired arithmetic. Under the C-only constraint no C produces this code. Marking not_c=true. | Agents agreed |
| `0x80049B8C` | [PSMTXConcatArray](../src/auto/text_80048370.c "[[PSMTXConcatArray]]") | 248 bytes | 3 agents (claude-opus, opencode-hy4-flash-free, opencode-muse-spark-1.3-contribut) found no C makes it: not_c: the target is hand-written GameCube paired-single assembly (PSMTXInverse body mislabeled as PSMTXConcatArray): psq_l/psq_st with quantized W bits, ps_merge10/00/11, ps_mul/msub/madd/nmadd/nmsub, ps_muls0, ps_cmpo0, fres Newton refinement, no stack frame, only volatile FPRs. Signature is actually u32 inverse(const Mtx, Mtx) using r3/r4. mwcc C from any float expression emits fmuls/fadds with a large frame (baseline 0%); the project has no paired-single C intrinsics -- the only psq/ps_merge implementations are inline asm in src/revolution/MTX/mtx.c, which is forbidden. Searched include headers: only asm psq_l occurrences. Multiple prior models (claude/codex/opencode) reached the same verdict. Compiled the scalar C baseline once this session to confirm. | Agents agreed |
| `0x80049C84` | [PSMTXTranspose](../src/auto/text_80048370.c "[[PSMTXTranspose]]") | 200 bytes | 3 agents (antigravity-gemini-3.8-flash-high, codex-gpt-6.1-sol, opencode-muse-spark-1.3-contribut) found no C makes it: Release requested not_c: target is hand-scheduled paired-single SDK asm (psq_l/merge/mul/msub/madd/cmpo0, fres+ps_nmsub Newton, no stack frame, FPR-only) with inverse-transpose body; scalar C emits fmuls/fsubs/fdivs with 0x40 frame (0% score 5000). MWCC has no paired-single auto-vectorization and inline asm is disallowed. Prior agents independently reached same conclusion. | Agents agreed |
| `0x80049DC8` | [PSMTXInvXpose](../src/auto/text_80048370.c "[[PSMTXInvXpose]]") | 176 bytes | 3 agents (antigravity-gemini-4-hydrogen-medium, antigravity-gemini-helium-medium) found no C makes it: Confirmed hand-written Revolution SDK paired-single MTX assembly (PSMTXRotTrig): uses ps_neg, 9x ps_merge00, 20x psq_st(..., qr0), and 4 independent blr returns; cannot be emitted from pure C without inline asm. | Agents agreed |
| `0x80049E78` | [PSMTXRotRad](../src/auto/text_80048370.c "[[PSMTXRotRad]]") | 52 bytes | 3 agents (opencode-deepseek-v4.1-flash, opencode-hy4-flash-free, opencode-muse-spark-1.3-contribut) found no C makes it: Confirmed not C: this is the Revolution SDK hand-written PSMTXTrans routine; its two paired-single stores \`psq_st f0,0x4(r3),0,qr0\` / \`psq_st f0,0x20(r3),0,qr0\` cannot be emitted by MWCC from C (double stores give stfd; scalar pairs add instructions). This session's scoped \`#pragma paired on\` + \`#pragma paired_single on\` was byte-identical 90.7%/120. All project psq_st instances (mtx.c, mtxvec.c, GX\*.c) are inline asm blocks. Multiple prior agents independently reached the same not-C conclusion. Best meaningful C preserved at 90.7%/score 120; no stub, no build blocker. Setting not_c. | Agents agreed |
| `0x80049EAC` | [PSMTXRotTrig](../src/auto/text_80048370.c "[[PSMTXRotTrig]]") | 76 bytes | 3 agents (opencode-crouton-alpha-free, opencode-hy4-flash-free, opencode-muse-spark-1.3-contribut) found no C makes it: NOT C: hand-written paired-single SIMD routine. Target is entirely psq_l/psq_st/frsp/ps_sum1 with no stack frame and no C-expressible semantics (ps_sum1 f5,f1,f5,f5 packs the low/high halves of the loaded float pairs — there is no C expression that emits it). I tested the obvious avenue: adding the same \`#pragma push / #pragma paired on / #pragma paired_single on / ... / #pragma pop\` wrapper used by the adjacent PSMTXRotRad (src/auto/text_80048370.c:1121-1138) via edit_file, then compiled the meaningful C copy — codegen was byte-identical 32.6% (1280): still all lfs/stfs, not a single psq instruction. This matches the unanimous conclusion on the sibling PSMTXRotRad (90.7%, 2-instruction psq_st-vs-stfd diff, five agents including two of my own model's predecessors concluding not-C) and the project's own SDK implementations (src/revolution/MTX/mtx.c, mtxvec.c) which are asm blocks. Project rules ban inline asm / asm functions / asm includes, so no legal C can produce these opcodes. Pragmas fully reverted; file restored to original. Best meaningful C (32.6%) preserved as documentation. | Agents agreed |
| `0x8004A258` | [\_\_OSFPRInit](../src/auto/text_8004A258.c "[[__OSFPRInit]]") | 296 bytes | 3 agents (claude-sonnet-medium, opencode-muse-spark-1.3-contribut) found no C makes it: Hand-written asm, no C possible: mfmsr/mtmsr (MSR_FP), mfspr HID2 + extrwi., psq_l f0 + 31x ps_mr (paired-single, no C form), lfd ZeroF + 31x fmr, mtfsf 255,f0, nofralloc prologue. SDK OS.c has same function as asm. PPCArch.h only has out-of-line PPCMfmsr etc (emit bl, not inline). Prior agents (claude-sonnet, opencode-muse, codex-1, api-1) agree. | Agents agreed |
| `0x8004DD88` | [fn\_8004DD88](../src/auto/text_8004DC08.c "[[fn_8004DD88]]") | 60 bytes | 3 agents (antigravity-claude-opus-5-5-high, antigravity-claude-sonnet-5-5-medium, antigravity-gemini-4-neon-medium) found no C makes it: Target ends with sync; isync; mtctr r31; bctr then a dead epilogue (lwz r31, lwz r0, mtlr, addi, blr). C calls emit bctrl; inline asm is refused by the tool. No match. | Agents agreed |

## Matched with inline assembly

C except for a few instructions no C gives.

| Address | Function | Size | Assembly instructions |
| --- | --- | --- | --- |
| `0x80004170` | [\_\_start](../src/revolution/OS/__start.c "[[__start]]") | 364 bytes | 1 |
| `0x800042DC` | [\_\_init\_registers](../src/revolution/OS/__start.c "[[__init_registers]]") | 144 bytes | 1 |
| `0x80004414` | [\_\_init\_hardware](../src/revolution/OS/__ppc_eabi_init.c "[[__init_hardware]]") | 36 bytes | 1 |
| `0x80004438` | [\_\_flush\_cache](../src/revolution/OS/__ppc_eabi_init.c "[[__flush_cache]]") | 52 bytes | 1 |
| `0x8002F790` | [\_\_cvt\_fp2unsigned](../src/runtime/runtime.c "[[__cvt_fp2unsigned]]") | 92 bytes | 1 |
| `0x8002F7EC` | [\_\_save\_fpr](../src/runtime/runtime.c "[[__save_fpr]]") | 76 bytes | 1 |
| `0x8002F838` | [\_\_restore\_fpr](../src/runtime/runtime.c "[[__restore_fpr]]") | 76 bytes | 1 |
| `0x8002F884` | [\_\_save\_gpr](../src/runtime/runtime.c "[[__save_gpr]]") | 76 bytes | 1 |
| `0x8002F8D0` | [\_\_restore\_gpr](../src/runtime/runtime.c "[[__restore_gpr]]") | 76 bytes | 1 |
| `0x8002F91C` | [\_\_div2u](../src/runtime/runtime.c "[[__div2u]]") | 236 bytes | 1 |
| `0x8002FA08` | [\_\_div2i](../src/runtime/runtime.c "[[__div2i]]") | 312 bytes | 1 |
| `0x8002FB40` | [\_\_mod2u](../src/runtime/runtime.c "[[__mod2u]]") | 228 bytes | 1 |
| `0x8002FC24` | [\_\_mod2i](../src/runtime/runtime.c "[[__mod2i]]") | 268 bytes | 1 |
| `0x8002FD30` | [shiftLeft64](../src/runtime/runtime.c "[[shiftLeft64]]") | 36 bytes | 1 |
| `0x8002FD54` | [int64ToFloat](../src/runtime/runtime.c "[[int64ToFloat]]") | 180 bytes | 1 |
| `0x8002FE08` | [doubleToUint64](../src/runtime/runtime.c "[[doubleToUint64]]") | 168 bytes | 1 |
| `0x80033EF4` | [PPCMfmsr](../src/revolution/BASE/PPCArch.c "[[PPCMfmsr]]") | 8 bytes | 1 |
| `0x80033EFC` | [PPCMtmsr](../src/revolution/BASE/PPCArch.c "[[PPCMtmsr]]") | 8 bytes | 1 |
| `0x80033F04` | [PPCMfhid0](../src/revolution/BASE/PPCArch.c "[[PPCMfhid0]]") | 8 bytes | 1 |
| `0x80033F0C` | [PPCMthid0](../src/revolution/BASE/PPCArch.c "[[PPCMthid0]]") | 8 bytes | 1 |
| `0x80033F14` | [PPCMfl2cr](../src/revolution/BASE/PPCArch.c "[[PPCMfl2cr]]") | 8 bytes | 1 |
| `0x80033F1C` | [PPCMtl2cr](../src/revolution/BASE/PPCArch.c "[[PPCMtl2cr]]") | 8 bytes | 1 |
| `0x80033F24` | [PPCMtdec](../src/revolution/BASE/PPCArch.c "[[PPCMtdec]]") | 8 bytes | 1 |
| `0x80033F2C` | [PPCSync](../src/revolution/BASE/PPCArch.c "[[PPCSync]]") | 8 bytes | 1 |
| `0x80033F34` | [PPCHalt](../src/revolution/BASE/PPCArch.c "[[PPCHalt]]") | 20 bytes | 1 |
| `0x80033F48` | [PPCMtmmcr0](../src/revolution/BASE/PPCArch.c "[[PPCMtmmcr0]]") | 8 bytes | 1 |
| `0x80033F50` | [PPCMtmmcr1](../src/revolution/BASE/PPCArch.c "[[PPCMtmmcr1]]") | 8 bytes | 1 |
| `0x80033F58` | [PPCMtpmc1](../src/revolution/BASE/PPCArch.c "[[PPCMtpmc1]]") | 8 bytes | 1 |
| `0x80033F60` | [PPCMtpmc2](../src/revolution/BASE/PPCArch.c "[[PPCMtpmc2]]") | 8 bytes | 1 |
| `0x80033F68` | [PPCMtpmc3](../src/revolution/BASE/PPCArch.c "[[PPCMtpmc3]]") | 8 bytes | 1 |
| `0x80033F70` | [PPCMtpmc4](../src/revolution/BASE/PPCArch.c "[[PPCMtpmc4]]") | 8 bytes | 1 |
| `0x80033F78` | [PPCMffpscr](../src/revolution/BASE/PPCArch.c "[[PPCMffpscr]]") | 32 bytes | 2 |
| `0x80033FC0` | [PPCMfhid2](../src/revolution/BASE/PPCArch.c "[[PPCMfhid2]]") | 8 bytes | 1 |
| `0x80033FC8` | [PPCMthid2](../src/revolution/BASE/PPCArch.c "[[PPCMthid2]]") | 8 bytes | 1 |
| `0x80033FD0` | [PPCMfwpar](../src/revolution/BASE/PPCArch.c "[[PPCMfwpar]]") | 12 bytes | 1 |
| `0x80033FDC` | [PPCMtwpar](../src/revolution/BASE/PPCArch.c "[[PPCMtwpar]]") | 8 bytes | 1 |
| `0x8003400C` | [PPCSetFpNonIEEEMode](../src/revolution/BASE/PPCArch.c "[[PPCSetFpNonIEEEMode]]") | 8 bytes | 1 |
| `0x800340D4` | [\_\_DBExceptionDestination](../src/revolution/DB/db.c "[[__DBExceptionDestination]]") | 16 bytes | 1 |
| `0x80049EF8` | [PSMTXScale](../src/revolution/MTX/mtxvec.c "[[PSMTXScale]]") | 40 bytes | 1 |
| `0x80049F20` | [PSMTXMultVec](../src/revolution/MTX/mtxvec.c "[[PSMTXMultVec]]") | 84 bytes | 1 |
| `0x8004A0F8` | [PSVECNormalize](../src/revolution/MTX/vec.c "[[PSVECNormalize]]") | 68 bytes | 1 |
| `0x8004A13C` | [PSVECMag](../src/revolution/MTX/vec.c "[[PSVECMag]]") | 68 bytes | 1 |
| `0x8004A180` | [PSVECDotProduct](../src/revolution/MTX/vec.c "[[PSVECDotProduct]]") | 32 bytes | 1 |
| `0x8004A1A0` | [PSVECCrossProduct](../src/revolution/MTX/vec.c "[[PSVECCrossProduct]]") | 60 bytes | 1 |
| `0x8004A1DC` | [PSVECSquareDistance](../src/revolution/MTX/vec.c "[[PSVECSquareDistance]]") | 40 bytes | 1 |
| `0x8004A204` | [PSQUATMultiply](../src/revolution/MTX/quat.c "[[PSQUATMultiply]]") | 84 bytes | 1 |
| `0x8004B358` | [\_\_OSDBJump](../src/auto/text_8004A258.c "[[__OSDBJump]]") | 4 bytes | 1 |
| `0x8004B380` | [OSExceptionVector](../src/auto/text_8004A258.c "[[OSExceptionVector]]") | 156 bytes | 1 |
| `0x8004B41C` | [OSDefaultExceptionHandler](../src/auto/text_8004A258.c "[[OSDefaultExceptionHandler]]") | 88 bytes | 1 |
| `0x8004BC44` | [DecrementerExceptionHandler](../src/revolution/OS/OSAlarm.c "[[DecrementerExceptionHandler]]") | 80 bytes | 1 |
| `0x8004C588` | [DCEnable](../src/revolution/OS/OSCache.c "[[DCEnable]]") | 20 bytes | 1 |
| `0x8004C59C` | [DCInvalidateRange](../src/revolution/OS/OSCache.c "[[DCInvalidateRange]]") | 44 bytes | 1 |
| `0x8004C5C8` | [DCFlushRange](../src/revolution/OS/OSCache.c "[[DCFlushRange]]") | 48 bytes | 1 |
| `0x8004C5F8` | [DCStoreRange](../src/revolution/OS/OSCache.c "[[DCStoreRange]]") | 48 bytes | 1 |
| `0x8004C628` | [DCFlushRangeNoSync](../src/revolution/OS/OSCache.c "[[DCFlushRangeNoSync]]") | 44 bytes | 1 |
| `0x8004C654` | [DCStoreRangeNoSync](../src/revolution/OS/OSCache.c "[[DCStoreRangeNoSync]]") | 44 bytes | 1 |
| `0x8004C680` | [DCZeroRange](../src/revolution/OS/OSCache.c "[[DCZeroRange]]") | 44 bytes | 1 |
| `0x8004C6AC` | [ICInvalidateRange](../src/revolution/OS/OSCache.c "[[ICInvalidateRange]]") | 52 bytes | 1 |
| `0x8004C6E0` | [ICFlashInvalidate](../src/revolution/OS/OSCache.c "[[ICFlashInvalidate]]") | 16 bytes | 1 |
| `0x8004C6F0` | [ICEnable](../src/revolution/OS/OSCache.c "[[ICEnable]]") | 20 bytes | 1 |
| `0x8004C704` | [\_\_LCEnable](../src/revolution/OS/OSCache.c "[[__LCEnable]]") | 204 bytes | 1 |
| `0x8004C808` | [LCDisable](../src/revolution/OS/OSCache.c "[[LCDisable]]") | 40 bytes | 1 |
| `0x8004C830` | [LCLoadBlocks](../src/revolution/OS/OSCache.c "[[LCLoadBlocks]]") | 36 bytes | 1 |
| `0x8004C854` | [LCStoreBlocks](../src/revolution/OS/OSCache.c "[[LCStoreBlocks]]") | 36 bytes | 1 |
| `0x8004C9B8` | [LCQueueWait](../src/revolution/OS/OSCache.c "[[LCQueueWait]]") | 20 bytes | 1 |
| `0x8004CC4C` | [\_\_OSLoadFPUContext](../src/revolution/OS/OSContext.c "[[__OSLoadFPUContext]]") | 292 bytes | 1 |
| `0x8004CD70` | [\_\_OSSaveFPUContext](../src/revolution/OS/OSContext.c "[[__OSSaveFPUContext]]") | 296 bytes | 1 |
| `0x8004CE98` | [OSSaveFPUContext](../src/revolution/OS/OSContext.c "[[OSSaveFPUContext]]") | 8 bytes | 1 |
| `0x8004CEA0` | [OSSetCurrentContext](../src/revolution/OS/OSContext.c "[[OSSetCurrentContext]]") | 92 bytes | 1 |
| `0x8004CF08` | [OSSaveContext](../src/revolution/OS/OSContext.c "[[OSSaveContext]]") | 128 bytes | 1 |
| `0x8004CF88` | [OSLoadContext](../src/revolution/OS/OSContext.c "[[OSLoadContext]]") | 216 bytes | 1 |
| `0x8004D060` | [OSGetStackPointer](../src/revolution/OS/OSContext.c "[[OSGetStackPointer]]") | 8 bytes | 1 |
| `0x8004D068` | [OSSwitchFiber](../src/revolution/OS/OSContext.c "[[OSSwitchFiber]]") | 48 bytes | 1 |
| `0x8004D098` | [OSSwitchFiberEx](../src/revolution/OS/OSContext.c "[[OSSwitchFiberEx]]") | 48 bytes | 1 |
| `0x8004D0EC` | [OSInitContext](../src/revolution/OS/OSContext.c "[[OSInitContext]]") | 188 bytes | 1 |
| `0x8004D408` | [OSSwitchFPUContext](../src/revolution/OS/OSContext.c "[[OSSwitchFPUContext]]") | 132 bytes | 1 |
| `0x80050ED8` | [OSDisableInterrupts](../src/revolution/OS/OSInterrupt.c "[[OSDisableInterrupts]]") | 20 bytes | 1 |
| `0x80050EEC` | [OSEnableInterrupts](../src/revolution/OS/OSInterrupt.c "[[OSEnableInterrupts]]") | 20 bytes | 1 |
| `0x80050F00` | [OSRestoreInterrupts](../src/revolution/OS/OSInterrupt.c "[[OSRestoreInterrupts]]") | 36 bytes | 1 |
| `0x8005160C` | [ExternalInterruptHandler](../src/revolution/OS/OSInterruptRest.c "[[ExternalInterruptHandler]]") | 80 bytes | 1 |
| `0x8005192C` | [ConfigMEM1\_24MB](../src/revolution/OS/OSMemory.c "[[ConfigMEM1_24MB]]") | 128 bytes | 1 |
| `0x800519AC` | [ConfigMEM1\_48MB](../src/revolution/OS/OSMemory.c "[[ConfigMEM1_48MB]]") | 128 bytes | 1 |
| `0x80051A2C` | [ConfigMEM2\_52MB](../src/revolution/OS/OSMemory.c "[[ConfigMEM2_52MB]]") | 224 bytes | 1 |
| `0x80051B0C` | [ConfigMEM2\_56MB](../src/revolution/OS/OSMemory.c "[[ConfigMEM2_56MB]]") | 224 bytes | 1 |
| `0x80051BEC` | [ConfigMEM2\_64MB](../src/revolution/OS/OSMemory.c "[[ConfigMEM2_64MB]]") | 172 bytes | 1 |
| `0x80051C98` | [ConfigMEM2\_112MB](../src/revolution/OS/OSMemory.c "[[ConfigMEM2_112MB]]") | 224 bytes | 1 |
| `0x80051D78` | [ConfigMEM2\_128MB](../src/revolution/OS/OSMemory.c "[[ConfigMEM2_128MB]]") | 172 bytes | 1 |
| `0x80051E24` | [ConfigMEM\_ES1\_0](../src/revolution/OS/OSMemory.c "[[ConfigMEM_ES1_0]]") | 80 bytes | 1 |
| `0x80051E74` | [RealMode](../src/revolution/OS/OSMemory.c "[[RealMode]]") | 24 bytes | 1 |
| `0x80053518` | [SystemCallVector](../src/revolution/OS/OSSync.c "[[SystemCallVector]]") | 32 bytes | 1 |
| `0x80054B24` | [OSGetTime](../src/revolution/OS/OSTime.c "[[OSGetTime]]") | 24 bytes | 1 |
| `0x80054B3C` | [OSGetTick](../src/revolution/OS/OSTime.c "[[OSGetTick]]") | 8 bytes | 1 |
| `0x800560B0` | [\_\_init\_user](../src/revolution/OS/__ppc_eabi_init.c "[[__init_user]]") | 32 bytes | 1 |
