// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>
#pragma small_data off
extern void fn_8000D838(void *);
extern int gSplitRegionDtorNode;
extern int splitRegionTable[37];
void initSplitRegionTable(void);
DECL_SECTION(".ctors") funcptr_t D_802ED5E0 = initSplitRegionTable;
#pragma scheduling invalid_target
/* Static initializer: register the split-region table's destructor node and clear its entry count. */ void initSplitRegionTable(void) {
#define registerStaticDtor fn_8000D838
#define gTexCopyCacheDtorNode gSplitRegionDtorNode
#define gTexCopyCache splitRegionTable
    /* Static initializer for the texture-copy cache: register its destructor node, then clear the active entry count. */
    registerStaticDtor(&gTexCopyCacheDtorNode);
    gTexCopyCache[36] = 0;
#undef gTexCopyCache
#undef gTexCopyCacheDtorNode
#undef registerStaticDtor
}
#pragma scheduling on
