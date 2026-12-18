// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include "types.h"

extern char sShutdownRecord[4];
extern u32 sEndOfTableSentinel;
extern void fn_8000D838(void *record);

/* Static constructor (.ctors entry D_802ED094): register this module's static-destructor
 * record so its destructor runs at exit, then seed the following word with the
 * end-of-table sentinel. */
void initShutdownRecordAndTableSentinel(void) {
#define RegisterStaticDtor fn_8000D838
#define StaticDtorRecord   sShutdownRecord
#define EndOfTableSentinel sEndOfTableSentinel
#define STATIC_DTOR_LIST_END 0x7f000000
    RegisterStaticDtor(&StaticDtorRecord);
    EndOfTableSentinel = STATIC_DTOR_LIST_END;
#undef STATIC_DTOR_LIST_END
#undef EndOfTableSentinel
#undef StaticDtorRecord
#undef RegisterStaticDtor
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80012688_0)(void) = initShutdownRecordAndTableSentinel;
#pragma force_active reset
