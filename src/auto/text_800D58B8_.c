// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u32 lbl_8055DDF8;
extern u32 lbl_8055DDE0;
void initRootParentSentinel(void);

#pragma section ".ctors$00"
DECL_SECTION(".ctors$00") funcptr_t D_802ED0D4 = initRootParentSentinel;

/* Static constructor (installed in .ctors$00): point the global at lbl_8055DDE0
   to the shared storage word lbl_8055DDF8. */
void initRootParentSentinel(void) {
    /* gSharedStorageWord / gpSharedPointer: see sibling ctor files. */
    lbl_8055DDE0 = (u32)&lbl_8055DDF8;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800D58B8_0)(void) = initRootParentSentinel;
#pragma force_active reset
