// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern int sRoleEntryTableDtorRecord;
extern int roleEntryTable[3];
extern int roleEntryTableDtorChain[];
extern void *destroyRoleEntryTable(void *, int);
#pragma scheduling invalid_target
/* Static initializer: points the global roleEntryTable at its 8 inline entry slots (+0xC), zeroes its count, and registers it with destroyRoleEntryTable as its static destructor. */ void initRoleEntryTable(void) {
    /* Initialize global state and register a global object destructor. */
    fn_8000D838(&sRoleEntryTableDtorRecord);
    roleEntryTable[0] = (int)((char *)roleEntryTable + 12);
    roleEntryTable[2] = 8;
    roleEntryTable[1] = 0;
    __register_global_object((void *)roleEntryTable, (void *)destroyRoleEntryTable, (void *)&roleEntryTableDtorChain[0]);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80167784_0)(void) = initRoleEntryTable;
#pragma force_active reset
