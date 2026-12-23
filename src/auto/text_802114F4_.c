// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct InitArray_802114F4 {
    void *data;
    int count;
    int capacity;
    int storage[0x80];
} InitArray_802114F4;
typedef struct DtorNode_802114F4 {
    void *a, *b, *c;
} DtorNode_802114F4;
typedef struct ModState_802114F4 {
    int a, b, c, d, e;
} ModState_802114F4;
ModState_802114F4 lbl_80489C88 = {0};
static char sPad_802114F4[0x6418 - sizeof(ModState_802114F4)] = {0};
static DtorNode_802114F4 sDtorLink1_802114F4 = {0};
static InitArray_802114F4 sObj1_802114F4 = {0};
static DtorNode_802114F4 sDtorLink2_802114F4 = {0};
static InitArray_802114F4 sObj2_802114F4 = {0};
__declspec(section ".sdata") extern unsigned char lbl_8055EEB0[];
extern unsigned int lbl_8055EEB8;
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void destroyRegisteredObject(void);
extern void destroyUiGlobalObject(void);
#pragma push
#pragma scheduling 603
#pragma pool_data on
void initTrackMusicStatics(void) {
    fn_8000D838(lbl_8055EEB0);
    lbl_80489C88.a = 0;
    lbl_80489C88.b = 123;
    lbl_80489C88.c = 0;
    lbl_80489C88.d = 0;
    lbl_80489C88.e = 0;
    lbl_8055EEB8 = 0x7f000000;
    sObj1_802114F4.data = sObj1_802114F4.storage;
    sObj1_802114F4.capacity = 0x80;
    sObj1_802114F4.count = 0;
    __register_global_object(&sObj1_802114F4, destroyRegisteredObject, &sDtorLink1_802114F4);
    sObj2_802114F4.data = sObj2_802114F4.storage;
    sObj2_802114F4.capacity = 0x80;
    sObj2_802114F4.count = 0;
    __register_global_object(&sObj2_802114F4, destroyUiGlobalObject, &sDtorLink2_802114F4);
}
#pragma pop
