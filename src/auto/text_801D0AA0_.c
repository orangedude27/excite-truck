// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

typedef struct {
    void* data;
    int count;
    int capacity;
    int storage[16];
} GlobalList;

int sObj1DtorLink[3] = {0};
static GlobalList sObj1 = {0};
static int sDtorLink2[3] = {0};
static GlobalList sObj2 = {0};

extern void fn_8000D838(void*);
extern void __register_global_object(void*, void (*)(void), void*);
extern u8 sDtorRecord_8055E8C8;
extern void destroyRegisteredGlobal(void);
extern void deleteEntryObject(void);

#pragma push
#pragma scheduling 603
/* Static initializer: register a static-destructor node, then construct two capacity-16 global entry lists and register them with the runtime for cleanup. */ void initGlobalObjectLists(void) {
    fn_8000D838(&sDtorRecord_8055E8C8);

    sObj1.data = sObj1.storage;
    sObj1.capacity = 16;
    sObj1.count = 0;
    __register_global_object(&sObj1, destroyRegisteredGlobal, sObj1DtorLink);

    sObj2.data = sObj2.storage;
    sObj2.capacity = 16;
    sObj2.count = 0;
    __register_global_object(&sObj2, deleteEntryObject, sDtorLink2);
}
#pragma pop
