#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 fn_8000D838(void *);
struct S8013 { char pad[0x240]; s32 entryCount; };
extern struct S8013 lineInfoCache;
extern s32 lineInfoCacheDtorNode;
#pragma scheduling invalid_target
void resetLineInfoCache(void) {
    /* Reset the line-info resource cache: register its static destructor node, then clear its entry count. */
    fn_8000D838(&lineInfoCacheDtorNode);
    lineInfoCache.entryCount = 0;
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8013C714_0)(void) = resetLineInfoCache;
#pragma force_active reset
