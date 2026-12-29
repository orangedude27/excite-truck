// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void fn_8000D838(void *);
extern s32 sMRollEndMenuEntry[];
extern s32 sMRollDtorRecord;
extern s32 sMRollStateFlags;
#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static initializer for the mroll menu state (.ctors slot 0x802ED418): registers the
 * destructor record sMRollDtorRecord, resets the sMRollEndMenuEntry sentinel's
 * MRollMenuEntry fields ({label=0, type=0x7B, value=0, flags=0, id=0}) and sets
 * sMRollStateFlags to 0x7F000000. */
void MRollStaticInit(void) {
    s32 entryType;
    s32 *unusedBase;

    fn_8000D838(&sMRollDtorRecord);

    unusedBase = sMRollEndMenuEntry + 1;
    sMRollEndMenuEntry[0] = 0;
    entryType = 0x7B;
    sMRollEndMenuEntry[1] = entryType;
    sMRollEndMenuEntry[2] = 0;
    sMRollEndMenuEntry[3] = 0;
    sMRollEndMenuEntry[4] = 0;

    sMRollStateFlags = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED418 = MRollStaticInit;
