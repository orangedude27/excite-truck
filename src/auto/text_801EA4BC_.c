// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055EB68[4];
extern void fn_8000D838(void *queue);
/* .ctors entry: register this unit's static-destructor record (lbl_8055EB68, .sbss)
 * on the global destructor list headed by gStaticDtorListHead (see fn_8000D838). */
void registerStaticDtorRecord55EB68(void) {
#define gStaticDtorRecord lbl_8055EB68
    fn_8000D838(gStaticDtorRecord);
#undef gStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801EA4BC_0)(void) = registerStaticDtorRecord55EB68;
#pragma force_active reset
