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
/* Static initializer: registers a static-destructor record, then sets its associated word. */
void initModuleShutdownAndMaxSentinel(void)
{
#define s_initRecord sModuleShutdownRecord
#define STATIC_DTOR_LIST_END 0x7f000000
    fn_8000D838(&s_initRecord);
    sMaxValueSentinel = STATIC_DTOR_LIST_END;
#undef STATIC_DTOR_LIST_END
#undef s_initRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8000D800_0)(void) = initModuleShutdownAndMaxSentinel;
#pragma force_active reset
