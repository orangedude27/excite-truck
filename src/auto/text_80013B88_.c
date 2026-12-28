// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char gUnitStaticDtorRecord[4];
extern int gStateWords[5];
extern int fn_8000D838(void*);
#pragma scheduling invalid_target
#pragma opt_propagation off
/* Static initializer (.ctors) of this unit: chain the unit's static-destructor
   record onto the global list through fn_8000D838, then reset the shared
   five-word state block (slot 1 holds 123, the "empty entry" type). */
void initStateBlockFields(void) {
    int emptyEntryType;
    fn_8000D838(&gUnitStaticDtorRecord);
    gStateWords[0] = 0;
    emptyEntryType = 123;
    gStateWords[1] = emptyEntryType;
    gStateWords[2] = 0;
    gStateWords[3] = 0;
    gStateWords[4] = 0;
}
#pragma opt_propagation reset
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80013B88)(void) = initStateBlockFields;
#pragma force_active reset
