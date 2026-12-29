// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void (*)(void), void *);
extern void destroyGlobalRenderEntryList(void);
extern void destroyGlobalRenderEntry(void);
extern char sDtorRecord_8055FA60;
extern int sFlagWord_8055FA68;

typedef struct {
    void *data;
    int count;
    int capacity;
    int storage[16];
} GlobalList16;

typedef struct {
    void *data;
    int count;
    int capacity;
    int storage[4];
} GlobalList4;

int sRenderRegistry_804BFFE8[3] = {0};
static GlobalList16 sObj1 = {0};
static int sDtorLink2[3] = {0};
static GlobalList4 sObj2 = {0};

#pragma push
#pragma scheduling 603
/* Static initializer: sets the 0xFFFF0000 flag word and registers the two global render-entry lists (16-slot and 4-slot) with their destructors. */ void initGlobalRenderEntryLists(void) {
    fn_8000D838(&sDtorRecord_8055FA60);

    sObj1.data = sObj1.storage;
    sFlagWord_8055FA68 = 0xFFFF0000;
    sObj1.capacity = 16;
    sObj1.count = 0;
    __register_global_object(&sObj1, destroyGlobalRenderEntryList, sRenderRegistry_804BFFE8);

    sObj2.data = sObj2.storage;
    sObj2.count = 0;
    sObj2.capacity = 4;
    __register_global_object(&sObj2, destroyGlobalRenderEntry, sDtorLink2);
}
#pragma pop
