#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int fn_8000D838(void *);
extern s32 gModule8DtorRecord;
extern s32 gModule8StateWord0;
extern s32 gModule8StateWord1;
void initModuleState8(void) {
    /* Register a static-destructor record at gModule8DtorRecord, then initialize the
     * two words following it (offsets +8 and +0xC) to 0xFFFF0000. */
    fn_8000D838(&gModule8DtorRecord);
    gModule8StateWord0 = 0xFFFF0000;
    gModule8StateWord1 = 0xFFFF0000;
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801E2BEC_0)(void) = initModuleState8;
#pragma force_active reset
