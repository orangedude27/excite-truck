// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void (*)(void), void *);
extern void destroyStaticGlobalObject1(void);
extern void destroyStaticGlobalObject2(void);
__declspec(section ".sdata") extern char lbl_8055D580;

typedef struct {
    void *data;
    int count;
    int capacity;
    int storage[0x280 / 4];
} GlobalList;

int sDtorLink1[3] = {0};
static GlobalList sGlobalList1 = {0};
static int sDtorLink2[3] = {0};
static GlobalList sGlobalList2 = {0};

#pragma push
#pragma scheduling 603
/* Static initializer: push the static dtor record, then construct the two capacity-32 global lists and register them for shutdown destruction. */ void initStaticGlobalLists(void) {
    fn_8000D838(&lbl_8055D580);

    sGlobalList1.data = sGlobalList1.storage;
    sGlobalList1.capacity = 32;
    sGlobalList1.count = 0;
    __register_global_object(&sGlobalList1, destroyStaticGlobalObject1, sDtorLink1);

    sGlobalList2.data = sGlobalList2.storage;
    sGlobalList2.capacity = 32;
    sGlobalList2.count = 0;
    __register_global_object(&sGlobalList2, destroyStaticGlobalObject2, sDtorLink2);
}
#pragma pop
