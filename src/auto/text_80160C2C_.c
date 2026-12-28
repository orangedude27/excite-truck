#include "types.h"
#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int sGlobalBufferDtorRecord;
extern int sGlobalBufferCapacitySentinel;
extern int gGlobalBufferDtorLink[];
extern int gGlobalBufferObject[];
extern void destroyGlobalBufferObject(void);
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *, int);

#pragma scheduling invalid_target
void initGlobalBufferObject(void) {
    /* Global constructor: register the static-destructor record, set the capacity
     * sentinel (0xFFFF0000), initialize the global inline-buffer object
     * (data -> its +12 inline storage, count = 0, capacity = 0x14), and link it
     * into the global destructor chain with destroyGlobalBufferObject. */
    fn_8000D838(&sGlobalBufferDtorRecord);
    sGlobalBufferCapacitySentinel = 0xFFFF0000;
    *(void **)&gGlobalBufferObject = (char *)&gGlobalBufferObject + 12;
    *(int *)((char *)&gGlobalBufferObject + 8) = 0x14;
    *(int *)((char *)&gGlobalBufferObject + 4) = 0;
    ((void (*)(void *, void *, void *))__register_global_object)(&gGlobalBufferObject, &destroyGlobalBufferObject, &gGlobalBufferDtorLink);
}
DECL_SECTION(".ctors") funcptr_t D_802ED1DC = initGlobalBufferObject;
