// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E0E8[8];          /* this unit's 8-byte static-destructor record (.sbss) */
extern void fn_8000D838(void *record);
#define registerStaticDtorRecord fn_8000D838 /* tag the record 0x31 and push it on the global dtor chain */
extern unsigned int staticDtorListEnd;
extern unsigned int lbl_8055E0F4;
#define STATIC_DTOR_LIST_END  0xFFFF0000 /* "not on the dtor list" marker */
#define END_OF_TABLE_SENTINEL 0x7F000000 /* list/table terminator (float 1.7e38) */
void registerDtor_8055E0E8(void) {
    registerStaticDtorRecord(&lbl_8055E0E8);
    lbl_8055E0F4 = END_OF_TABLE_SENTINEL;
    staticDtorListEnd = STATIC_DTOR_LIST_END;
}
#undef registerStaticDtorRecord

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80138BB0_0)(void) = registerDtor_8055E0E8;
#pragma force_active reset
