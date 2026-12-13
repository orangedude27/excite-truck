#include "types.h"
#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int lbl_8055E2C0;
extern int lbl_8055E2C8;
extern int gGlobalBufferDtorLink[];
extern int gGlobalBufferObject[];
extern void destroyGlobalBufferObject(void);
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *, int);

#pragma scheduling invalid_target
void initGlobalBufferObject(void) {
#define RegisterStaticDestructor fn_8000D838
#define StaticDtorRecord lbl_8055E2C0
#define CapacitySentinel lbl_8055E2C8
#define GlobalObject gGlobalBufferObject
#define ObjectRegistry gGlobalBufferDtorLink
#define DestroyGlobalObject destroyGlobalBufferObject
    /* Global constructor: register a static-destructor record, set a capacity sentinel,
     * initialize a small inline-storage object (data -> +12, count = 0, capacity = 0x14),
     * and register its destructor DestroyGlobalObject via __register_global_object. */
    RegisterStaticDestructor(&StaticDtorRecord);
    CapacitySentinel = 0xFFFF0000;
    *(void **)&GlobalObject = (char *)&GlobalObject + 12;
    *(int *)((char *)&GlobalObject + 8) = 0x14;
    *(int *)((char *)&GlobalObject + 4) = 0;
    ((void (*)(void *, void *, void *))__register_global_object)(&GlobalObject, &DestroyGlobalObject, &ObjectRegistry);
#undef RegisterStaticDestructor
#undef StaticDtorRecord
#undef CapacitySentinel
#undef GlobalObject
#undef ObjectRegistry
#undef DestroyGlobalObject
}
DECL_SECTION(".ctors") funcptr_t D_802ED1DC = initGlobalBufferObject;
