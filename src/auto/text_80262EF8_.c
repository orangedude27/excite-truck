// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct Obj80262EF8 {
    void *vtable;
    unsigned char unk_04[0x10];
    unsigned int unk_14;
    float unk_18;
} Obj80262EF8;

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void safeDeleteObject15(void);
int sTimedUiGroupMenuEntry[5] = {0};
static int sDtorLink_80498F14[3] = {0};
static Obj80262EF8 sObj_80498F20 = {0};
extern unsigned char sEmptyWidgetVtable[];
extern unsigned char sTimedUiGroupVtable[];
extern int lbl_8055F3D8;
extern int lbl_8055F3E0;
extern float lbl_80563B90;

#pragma push
#pragma scheduling 603
void initTimedUiGroup(void) {
    fn_8000D838(&lbl_8055F3D8);
    sObj_80498F20.vtable = sEmptyWidgetVtable;
    sObj_80498F20.unk_18 = lbl_80563B90;
    sTimedUiGroupMenuEntry[1] = 0x7B;
    sTimedUiGroupMenuEntry[0] = 0;
    sTimedUiGroupMenuEntry[2] = 0;
    sTimedUiGroupMenuEntry[3] = 0;
    sTimedUiGroupMenuEntry[4] = 0;
    lbl_8055F3E0 = 0x7F000000;
    sObj_80498F20.unk_14 = 0;
    sObj_80498F20.vtable = sTimedUiGroupVtable;
    __register_global_object(&sObj_80498F20, safeDeleteObject15, sDtorLink_80498F14);
}
#pragma pop
