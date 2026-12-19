// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sDtorRecordNegOneBlob;
extern int lbl_8055FAD8;
void fn_8000D838(void *);
void fn_802C0D44(void) {
    /* Static initializer: register sDtorRecordNegOneBlob as a static-destructor record,
       then set the adjacent float sentinel (lbl_8055FAD8) to 0xFFFF0000 (-1.0f). */
    fn_8000D838(&sDtorRecordNegOneBlob);
    lbl_8055FAD8 = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802C0D44_0)(void) = fn_802C0D44;
#pragma force_active reset
