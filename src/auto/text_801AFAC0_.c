// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E618[4];
extern void fn_8000D838(void *queue);
/* Local aliases for readability: fn_8000D838 tags a record 0x31 and pushes it on the
   gStaticDtorListHead chain; lbl_8055E618 is this unit's .sbss record. */
#define registerStaticDtorRecord fn_8000D838
#define sUnitStaticDtorRecord lbl_8055E618
/* Register this unit's static-destructor record (lbl_8055E618) on the global destructor chain. */
void linkUnitStaticDtorRecord(void) {
    fn_8000D838(lbl_8055E618);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801AFAC0_0)(void) = linkUnitStaticDtorRecord;
#pragma force_active reset
