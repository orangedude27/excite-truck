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

int lbl_80357E00[3] = {0};
static GlobalList sObj1 = {0};
static int sDtorLink2[3] = {0};
static GlobalList sObj2 = {0};

#pragma push
#pragma scheduling 603
void initStaticGlobalLists(void) {
    fn_8000D838(&lbl_8055D580);

    sObj1.data = sObj1.storage;
    sObj1.capacity = 32;
    sObj1.count = 0;
    __register_global_object(&sObj1, destroyStaticGlobalObject1, lbl_80357E00);

    sObj2.data = sObj2.storage;
    sObj2.capacity = 32;
    sObj2.count = 0;
    __register_global_object(&sObj2, destroyStaticGlobalObject2, sDtorLink2);
}
#pragma pop
