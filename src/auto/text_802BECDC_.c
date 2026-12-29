// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sDtorRecord_8055FAC0[4];
extern void fn_8000D838(void *queue);
/* .ctors static initializer: register this unit's static-destructor record sDtorRecord_8055FAC0
 * (zero at boot) on the runtime's static-destructor chain headed by gStaticDtorListHead
 * via fn_8000D838. */
void registerStaticDtorRecord55FAC0(void) {
#define sStaticDtorRecord sDtorRecord_8055FAC0
    fn_8000D838(sStaticDtorRecord);
#undef sStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802BECDC_0)(void) = registerStaticDtorRecord55FAC0;
#pragma force_active reset
