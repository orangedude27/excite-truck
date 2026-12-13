// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *, int, int);
extern int gCpuLightStaticDtor;
extern short lbl_8055FE98;
extern short lbl_8055FE9A;
extern short lbl_8055FE9C;
extern int gCpuLightBillboardBatch[];
extern int gCpuLightBillboardBatchAtexitSlot[];
extern void destroyCpuLightBillboardBatch(void);
#include <types.h>
#include <macros.h>
void initCpuLightBillboardBatch(void);
DECL_SECTION(".ctors") funcptr_t D_802ED5DC = initCpuLightBillboardBatch;
#pragma push
#pragma scheduling invalid_target
/* cpulight module static constructor (.ctors): push this module's static-destructor record, seed the shared render defaults (0x100/0x405/0x401), then point the global billboard batch at its 10-record inline buffer (capacity 10, count 0) and register destroyCpuLightBillboardBatch for exit. */ void initCpuLightBillboardBatch(void) {
    /* Static initializer: register a destructor for gCpuLightStaticDtor, initialize the
     * global object gCpuLightBillboardBatch (self pointer +12, capacity 10, count 0) and
     * register its destructor destroyCpuLightBillboardBatch. */
    fn_8000D838(&gCpuLightStaticDtor);
    lbl_8055FE98 = 0x100;
    lbl_8055FE9A = 0x405;
    lbl_8055FE9C = 0x401;
    *(void **)&gCpuLightBillboardBatch = (char *)&gCpuLightBillboardBatch + 12;
    gCpuLightBillboardBatch[2] = 0xA;
    gCpuLightBillboardBatch[1] = 0;
    ((void (*)(void *, void *, void *))__register_global_object)(&gCpuLightBillboardBatch, &destroyCpuLightBillboardBatch, &gCpuLightBillboardBatchAtexitSlot);
}
#pragma pop
