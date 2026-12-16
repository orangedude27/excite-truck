#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern s32 fn_8000D838(void *);
extern s32 sStatRecordDtorRecord;
#pragma small_data off
__declspec(section ".data") extern s32 gEmptyStatTableSentinel;
void initStatRecordModule(void) {
#define RegisterStaticDtor fn_8000D838
#define sDtorRecord        sStatRecordDtorRecord
    /* Register this module's static-destructor record, then clear the sentinel word. */
    RegisterStaticDtor(&sDtorRecord);
    gEmptyStatTableSentinel = 0;
#undef sDtorRecord
#undef RegisterStaticDtor
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8001D7A8_0)(void) = initStatRecordModule;
#pragma force_active reset
