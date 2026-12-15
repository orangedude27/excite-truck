// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
} InitObj;
int lbl_804302E0[4] = {0};
static InitObj sObj1 = {0};
static int sDtorLink2[4] = {0};
static InitObj sObj2 = {0};
static int sDtorLink3[4] = {0};
static InitObj sObj3 = {0};
extern __declspec(section ".sdata") char lbl_8055E358[];
extern __declspec(section ".sdata") int lbl_8055E360;
void fn_8000D838(char *);
void destroyModelEntryContainer(void);
void destroyModelRecordContainer(void);
void destroyModelInstancePool(void);
void __register_global_object(InitObj *, void (*)(void), InitObj *);

void fn_8016B6DC(void) {
    char *base = (char *)lbl_804302E0;
    InitObj *obj;
    int zero = 0;
    union { unsigned long u; InitObj *p; } launder;

    fn_8000D838(lbl_8055E358);
    launder.u = (unsigned long)base + 0x10;
    obj = launder.p;
    *(int *)(base + 0x10) = zero;
    lbl_8055E360 = 0xFFFF0000;
    obj->unk8 = zero;
    obj->unk4 = zero;
    obj->unk14 = zero;
    obj->unk10 = zero;
    __register_global_object(obj, destroyModelInstancePool, (InitObj *)base);

    launder.u = (unsigned long)base + 0x38;
    obj = launder.p;
    *(int *)(base + 0x38) = zero;
    obj->unk8 = zero;
    obj->unk4 = zero;
    obj->unk14 = zero;
    obj->unk10 = zero;
    __register_global_object(obj, destroyModelRecordContainer, (InitObj *)(base + 0x28));

    launder.u = (unsigned long)base + 0x60;
    obj = launder.p;
    *(int *)(base + 0x60) = zero;
    obj->unk8 = zero;
    obj->unk4 = zero;
    obj->unk14 = zero;
    obj->unk10 = zero;
    __register_global_object(obj, destroyModelEntryContainer, (InitObj *)(base + 0x50));
}
