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
/* NOTE (next agent): unit is still NonMatching — .text residual is the documented
   post-RA scheduling wall (target shares one r3=0xffff between stw r3,E0F0 and the
   return, lwz r0,0x14(r1) LR reload slotted between; MWCC materializes 0xffff twice).
   file_status also shows "data: differs" and ".ctors: differs (> only yours:
   _ctor_fn_80138BB0_0)" — the original may have NO .ctors entry at 0x802ED188
        (check what word lives there; resolve_addresses and read_data cannot see
     raw .ctors addresses — no symbol — so a working get_assembly is required;
          siblings like text_8013903C_ matched with
    DECL_SECTION(".ctors$00") + __declspec .ctors, which needs types.h and a cast
    here since funcptr_t is void(*)() and this ctor returns unsigned int).
         NOTE (this session): harness arg-stripping bug blocked get_candidate,
     get_assembly, compile_and_diff, release_function, add_note, try_compiler
     ("missing target_function"), so no compile was possible; lease allowed to
     expire. file_status still says ".ctors: differs (> only yours)" for the
     0x802ED188 word — verify the original's word there before keeping or
     dropping the __declspec .ctors entry. Sibling src/auto/text_8013903C_.c
     (matched) shows the original .ctors layout: it places D_802ED18C via
     DECL_SECTION(".ctors$00") plus its own __declspec entry, so the unknown
     original word is exactly 0x802ED188 (one word before the sibling's) —
     read it (working get_assembly/read_data needed; read_data rejects the raw
     address) before deciding keep/drop of _ctor_fn_80138BB0_0. Best score 101, remaining local
     repairs 0: do not retry unchanged families.
      NOTE (lease session): arg-stripping bug STILL live (get_function/get_assembly/
       release_function/claim_readable all drop target_function); readable queue is
       blocked by this lease until it expires. file_status re-confirmed: ".ctors:
       differs (< original, missing from yours; > only yours: _ctor_fn_80138BB0_0)"
       and resolve_addresses/read_data still cannot see the raw word at 0x802ED188
       (kind=unknown / "no data symbol"). Siblings D_802ED184 (text_80137D50_) and
       D_802ED18C (text_8013903C_) are matched+readable; only the 0x802ED188 slot
       remains unverified. Next action: user/harness fix, then compile_and_diff from
       the scheduling-off 406 baseline and settle the .ctors word.
     NOTE (untested lead, from a session that could not compile either): keep the
     assignment/return form and stop the scheduler reordering the two sdarel
     stores — try `*(volatile unsigned int *)&staticDtorListEnd = STATIC_DTOR_LIST_END;`
     with `return STATIC_DTOR_LIST_END;` (target wants `stw r0,F4` before
     `stw r3,F0`), or a `#pragma scheduling off` around the two stores. */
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
