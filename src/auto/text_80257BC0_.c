// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

extern void *sRecordTableDtorRecord;
extern s32 sRecordTableStateFlag_8055F350;
extern s32 sRecordTableEndEntry[];
void fn_8000D838(void *);

#pragma scheduling invalid_target
#pragma opt_propagation off
#pragma opt_dead_assignments off
/* Static constructor for the record-table UI state: registers the destructor record
 * sRecordTableDtorRecord, resets the sRecordTableEndEntry menu-entry sentinel to
 * {label=0, type=0x7B, value=0, flags=0, id=0} and sets sRecordTableStateFlag_8055F350 to 0x7F000000. */
void ctorInitRecordTableState(void) {
    s32 entryType;
    s32 *unusedBase;
    fn_8000D838(&sRecordTableDtorRecord);
    unusedBase = sRecordTableEndEntry + 1;
    sRecordTableEndEntry[0] = 0;
    entryType = 0x7B;
    sRecordTableEndEntry[1] = entryType;
    sRecordTableEndEntry[2] = 0;
    sRecordTableEndEntry[3] = 0;
    sRecordTableEndEntry[4] = 0;
    sRecordTableStateFlag_8055F350 = 0x7F000000;
}
#pragma opt_dead_assignments reset
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80257BC0_0)(void) = ctorInitRecordTableState;
#pragma force_active reset
