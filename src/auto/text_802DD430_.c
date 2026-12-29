// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *, int, int);
extern int gCpuLightStaticDtor;
extern short sCpuLightRequestedBlendMode;
extern short sCpuLightBlendModeNormal;
extern short sCpuLightBlendModeAdditive;
extern int gCpuLightBillboardBatch[];
extern int gCpuLightBillboardBatchAtexitSlot[];
extern void destroyCpuLightBillboardBatch(void);
#include <types.h>
#include <macros.h>
void initCpuLightBillboardBatch(void);
DECL_SECTION(".ctors") funcptr_t D_802ED5DC = initCpuLightBillboardBatch;
#pragma push
#pragma scheduling invalid_target
void initCpuLightBillboardBatch(void) {
    /* cpulight module static constructor (.ctors): push this module's static-destructor
     * record, seed the shared render defaults, then point the global billboard batch at
     * its inline record buffer (capacity 10, count 0) and register
     * destroyCpuLightBillboardBatch to run for it at exit. */
    fn_8000D838(&gCpuLightStaticDtor);
    sCpuLightRequestedBlendMode = 0x100; /* shared render defaults, same values the texture module seeds */
    sCpuLightBlendModeNormal = 0x405;
    sCpuLightBlendModeAdditive = 0x401;
    *(void **)&gCpuLightBillboardBatch = (char *)&gCpuLightBillboardBatch + 12; /* records start past the header */
    gCpuLightBillboardBatch[2] = 0xA; /* capacity */
    gCpuLightBillboardBatch[1] = 0;   /* count */
    ((void (*)(void *, void *, void *))__register_global_object)(&gCpuLightBillboardBatch, &destroyCpuLightBillboardBatch, &gCpuLightBillboardBatchAtexitSlot);
}
#pragma pop
