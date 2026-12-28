// Code of main that had no source file yet: decomp.wtf gave it this one. (probe: is the guarded build live?)
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E0E8[8];          /* this unit's 8-byte static-destructor record (.sbss) */
extern void fn_8000D838(void *record); /* push a static-destructor record onto the global dtor chain */
extern unsigned int lbl_8055E0F0;
extern unsigned int lbl_8055E0F4;
#pragma scheduling 603
#define STATIC_DTOR_LIST_END  0xFFFF0000 /* "not on the dtor list" marker */
#define END_OF_TABLE_SENTINEL 0x7F000000 /* list/table terminator (1.7e38 read as a float) */
/* .ctors initializer for this translation unit: registers its static-destructor
   record (lbl_8055E0E8) on the global dtor chain, then seeds the module's two
   state sentinels - STATIC_DTOR_LIST_END at lbl_8055E0F0 and END_OF_TABLE_SENTINEL
   at lbl_8055E0F4 - and returns 0xFFFF0000, the value the caller set. */
unsigned int initColorDefaults55E0E8(void) {
    fn_8000D838(&lbl_8055E0E8);
    lbl_8055E0F4 = END_OF_TABLE_SENTINEL;
    lbl_8055E0F0 = STATIC_DTOR_LIST_END;
    return STATIC_DTOR_LIST_END;
}

#pragma force_active on
__declspec(section ".ctors") unsigned int (* const _ctor_fn_80138BB0_0)(void) = initColorDefaults55E0E8;
#pragma force_active reset
