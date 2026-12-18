// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern char sModuleShutdownRecord[4];
extern int fn_8000D838(void*);
extern u32 sMaxValueSentinel;
void initModuleShutdownAndMaxSentinel(void);

#pragma section ".ctors$00"
DECL_SECTION(".ctors$00") funcptr_t D_802ED084 = initModuleShutdownAndMaxSentinel;

#pragma section ".ctors$00"
/* Static constructor: chain this module's shutdown record onto the global static-destructor
   list so it is destroyed at exit, then prime the module's 0x7F000000 (unbounded max) sentinel. */
void initModuleShutdownAndMaxSentinel(void)
{
#define registerStaticDtorRecord fn_8000D838 /* tag the record 0x31 and push it on gStaticDtorListHead */
#define MAX_VALUE_SENTINEL 0x7f000000
    registerStaticDtorRecord(&sModuleShutdownRecord);
    sMaxValueSentinel = MAX_VALUE_SENTINEL;
#undef MAX_VALUE_SENTINEL
#undef registerStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8000D800_0)(void) = initModuleShutdownAndMaxSentinel;
#pragma force_active reset
