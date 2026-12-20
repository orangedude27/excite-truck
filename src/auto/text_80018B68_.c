// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8055D568[4];
extern void fn_8000D838(void *record);

/* .ctors entry D_802ED0AC: push this module's static-destructor record onto the global dtor chain. */
void linkModuleDtorRecord(void) {
    fn_8000D838(lbl_8055D568);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80018B68_0)(void) = linkModuleDtorRecord;
#pragma force_active reset
