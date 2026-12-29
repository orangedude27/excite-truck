// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* The five words at the head of the global UI/menu state; they are handed to the
   menu builders as one UI text/item descriptor. */
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} MenuUiState;

/* A global UI widget instance: vtable (base then derived), a float payload and flags. */
typedef struct {
    void *volatile vtable;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    float unk18;
    int unk1C;
} GlobalWidget;

/* A fixed-capacity list: data points at the inline storage until the list outgrows it. */
typedef struct {
    void *data;
    int count;
    int capacity;
    int storage[30];
} GlobalList;

MenuUiState gUiMenuState = {0};
static int sDtorLink1[3] = {0};      /* static-destructor chain link for sObj1 */
static GlobalWidget sObj1 = {0};     /* the global UI widget (+0x20 in gUiMenuState) */
static int sDtorLink2[4] = {0};      /* static-destructor chain link for sObj2 */
static GlobalList sObj2 = {0};       /* the global list of live UI widgets (+0x50) */
static int sDtorLink3[3] = {0};      /* static-destructor chain link for sObj3 */
static GlobalList sObj3 = {0};       /* the EBI record-entry list (+0xE0) */

extern void fn_8000D838(void *);
extern void safeDeleteObject20(void);
extern void resetAndFreeObjectCopy(void);
extern void resetAndFreeObject(void);
extern void __register_global_object(void *, void (*)(void), void *);
extern int sModuleStateFlag_8055F678;
extern float sZeroFloat_80564200;
extern unsigned char sEmptyWidgetVtable[];
extern unsigned char sDerivedWidgetVtable_803489C0[];
extern int sDtorRecord_8055F670;

#pragma push
#pragma scheduling 603
/* Static initializer for the global UI objects: link a static-destructor record, set up the UI widget (base then derived vtable) and its float payload, seed the menu state words, then build and register the destructors of the widget list and the EBI entry list (capacity 5 each). */ void initGlobalUiObjects(void) {
    fn_8000D838(&sDtorRecord_8055F670);

    sObj1.vtable = sEmptyWidgetVtable;
    sObj1.unk18 = sZeroFloat_80564200;
    gUiMenuState.unk0 = 0;
    gUiMenuState.unk4 = 0x7b;
    gUiMenuState.unk8 = 0;
    gUiMenuState.unkC = 0;
    gUiMenuState.unk10 = 0;
    sModuleStateFlag_8055F678 = 0x7f000000;
    sObj1.unk14 = 0;
    sObj1.vtable = sDerivedWidgetVtable_803489C0;
    __register_global_object(&sObj1, safeDeleteObject20, sDtorLink1);

    sObj2.data = sObj2.storage;
    sObj2.count = 0;
    sObj2.capacity = 5;
    __register_global_object(&sObj2, resetAndFreeObjectCopy, sDtorLink2);

    sObj3.data = sObj3.storage;
    sObj3.capacity = 5;
    sObj3.count = 0;
    __register_global_object(&sObj3, resetAndFreeObject, sDtorLink3);
}
#pragma pop
