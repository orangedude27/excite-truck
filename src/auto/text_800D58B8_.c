// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern u32 gSharedStorageWord;
extern u32 gRootParentListHead;
void initRootParentSentinel(void);

#pragma section ".ctors$00"
DECL_SECTION(".ctors$00") funcptr_t D_802ED0D4 = initRootParentSentinel;

/* Static constructor (installed in .ctors$00): point the root-parent sentinel
   word gRootParentListHead — the address getRootParentListHead returns and that
   setAllBoundingBoxComponentTriggerTarget compares against bounding-box
   component parent chains — at the shared root node gSharedStorageWord. */
void initRootParentSentinel(void) {
    gRootParentListHead = (u32)&gSharedStorageWord;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800D58B8_0)(void) = initRootParentSentinel;
#pragma force_active reset
