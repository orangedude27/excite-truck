// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sUnitDtorRecord8055E020[4];
extern void fn_8000D838(void *queue);
void initModuleStaticDtorRecord2(void) {
#define chainStaticDtorRecord fn_8000D838
#define sModuleDtorRecord sUnitDtorRecord8055E020
    /* C++ static initializer (.ctors entry): tag this module's static-destructor record
     * and chain it onto the global dtor list. */
    chainStaticDtorRecord(sModuleDtorRecord);
#undef sModuleDtorRecord
#undef chainStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012F574_0)(void) = initModuleStaticDtorRecord2;
#pragma force_active reset
