// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

extern char sShutdownRecord[4];
extern u32 sEndOfTableSentinel;
extern void fn_8000D838(void *record);

/* Static constructor: register this module's shutdown record so its destructor runs at
   exit, then seed the following word with the 0x7F000000 end-of-table sentinel. */
void initShutdownRecordAndTableSentinel(void) {
#define registerStaticDtorRecord fn_8000D838 /* tag the record 0x31 and push it on gStaticDtorListHead */
#define END_OF_TABLE_SENTINEL 0x7f000000
    registerStaticDtorRecord(&sShutdownRecord);
    sEndOfTableSentinel = END_OF_TABLE_SENTINEL;
#undef END_OF_TABLE_SENTINEL
#undef registerStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80012688_0)(void) = initShutdownRecordAndTableSentinel;
#pragma force_active reset
