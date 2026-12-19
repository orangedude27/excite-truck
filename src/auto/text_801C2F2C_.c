// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sWireframeDtorRecord;
extern int gWireframeColor;
void fn_8000D838(void *);
void initWireframeDtorRecord(void) {
    // Initialize a global object: register its static-destructor record (tag 0x31)
    // on the global destructor chain via fn_8000D838, then set its state word to
    // the 0xFFFF0000 sentinel (gWireframeColor is the object's field at +8).
    fn_8000D838(&sWireframeDtorRecord);
    gWireframeColor = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801C2F2C_0)(void) = initWireframeDtorRecord;
#pragma force_active reset
