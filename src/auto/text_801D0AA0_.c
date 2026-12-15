// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

typedef struct {
    void* data;
    int count;
    int capacity;
    int storage[16];
} GlobalList;

int lbl_804386A8[3] = {0};
static GlobalList sObj1 = {0};
static int sDtorLink2[3] = {0};
static GlobalList sObj2 = {0};

extern void fn_8000D838(void*);
extern void __register_global_object(void*, void (*)(void), void*);
extern u8 lbl_8055E8C8;
extern void destroyRegisteredGlobal(void);
extern void deleteEntryObject(void);

void fn_801D0AA0(void) {
    u8* base = (u8*)lbl_804386A8;
    register u32* o;
    fn_8000D838(&lbl_8055E8C8);
    o = (u32*)(base + 0x0C);
    o[0] = (u32)(o + 3);
    o[2] = 0x10;
    o[1] = 0;
    __register_global_object(o, destroyRegisteredGlobal, (void*)((u8*)o - 0x0C));
    o = (u32*)(base + 0x64);
    o[2] = 0x10;
    o[0] = (u32)(o + 3);
    o[1] = 0;
    __register_global_object(o, deleteEntryObject, base + 0x58);
}
