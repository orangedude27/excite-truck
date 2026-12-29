// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
__declspec(section ".sdata") extern unsigned char sDtorRecord_8055FC18;
#pragma push
#pragma scheduling 603
/* Static initialiser of the model-display unit: register its static-destructor
 * record (the record at sDtorRecord_8055FC18, tagged 0x31 and pushed on the chain head by
 * fn_8000D838), then clear the display-entry pool and the per-model instance,
 * display-entry and name-override pools.  The static arrays below are what place
 * those pools at their original .bss offsets. */
void initModelDisplayStatics(void) {
    static int gDisplayEntryPool_local[4];
    static char pad[0x48];
    static int gModelPool58_local[3];
    static int gModelInstances_local[3];
    static int gModelDisplayEntryPool_local[3];
    static int gModelNameOverrideTable_local[3];
    fn_8000D838(&sDtorRecord_8055FC18);
    gDisplayEntryPool_local[0] = 0;
    gDisplayEntryPool_local[2] = 0;
    gDisplayEntryPool_local[1] = 0;
    gModelPool58_local[2] = 0;
    gModelPool58_local[1] = 0;
    gModelPool58_local[0] = 0;
    gModelInstances_local[2] = 0;
    gModelInstances_local[1] = 0;
    gModelInstances_local[0] = 0;
    gModelDisplayEntryPool_local[2] = 0;
    gModelDisplayEntryPool_local[1] = 0;
    gModelDisplayEntryPool_local[0] = 0;
    gModelNameOverrideTable_local[2] = 0;
    *(volatile int *)&gModelNameOverrideTable_local[1] = 0;
    gModelNameOverrideTable_local[0] = 0;
}
#pragma pop

#include <types.h>
DECL_SECTION(".ctors") funcptr_t D_802ED5A4 = initModelDisplayStatics;
