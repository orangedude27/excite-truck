// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055E0E8[8];          /* this unit's 8-byte static-destructor record (.sbss) */
extern void fn_8000D838(void *record); /* push a static-destructor record onto the global dtor chain */
extern unsigned int lbl_8055E0F0;
extern unsigned int lbl_8055E0F4;
#pragma scheduling 603
/* .ctors initializer for this translation unit: registers its static-destructor
   record (lbl_8055E0E8) with fn_8000D838, then sets the module's two default
   32-bit values - 0x7F000000 at lbl_8055E0F4 and 0xFFFF0000 at lbl_8055E0F0 -
   and returns the latter. */
unsigned int initColorDefaults55E0E8(void) {
    fn_8000D838(&lbl_8055E0E8);
    *(unsigned long long *)&lbl_8055E0F0 = 0xFFFF00007F000000ULL;
    return 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") unsigned int (* const _ctor_fn_80138BB0_0)(void) = initColorDefaults55E0E8;
#pragma force_active reset
