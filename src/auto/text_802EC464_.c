// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>

void initModuleCounters(void);
DECL_SECTION(".ctors") funcptr_t D_802ED624 = initModuleCounters;

/* sDtorRecord_80560058: 8-byte (.sbss) record zeroed/linked by fn_8000D838. */
extern int sDtorRecord_80560058;
/* gSdInsertCount/gSongTableChangeCount: 8-byte (.sbss) counters, [1] cleared then [0] set
 * to 1 (a "generation"/initialized sentinel pair). */
extern int gSdInsertCount;
extern int gSongTableChangeCount;
extern void fn_8000D838(void *);
void initModuleCounters(void) {
#define dtorRecord sDtorRecord_80560058
#define counterA   gSdInsertCount
#define counterB   gSongTableChangeCount
    /* .ctors initializer: register a static-destructor node, then set two
       8-byte counters to 1 (clear high word, zero low word, increment). */
    fn_8000D838(&dtorRecord);
    *(volatile int *)((char *)&counterA + 4) = 0;
    *(volatile int *)&counterA = 0;
    (*(volatile int *)&counterA)++;
    *(volatile int *)((char *)&counterB + 4) = 0;
    *(volatile int *)&counterB = 0;
    (*(volatile int *)&counterB)++;
#undef dtorRecord
#undef counterA
#undef counterB
}
