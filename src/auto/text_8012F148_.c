// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char sModuleDtorRecord8055DFF0[4];
extern void fn_8000D838(void *queue);
void initModuleStaticDtorRecord(void) {
#define chainStaticDtorRecord fn_8000D838
#define sModuleDtorRecord sModuleDtorRecord8055DFF0
    /* C++ static initializer (.ctors entry): tag this module's static-destructor record
     * and chain it onto the global dtor list. */
    chainStaticDtorRecord(sModuleDtorRecord);
#undef sModuleDtorRecord
#undef chainStaticDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8012F148_0)(void) = initModuleStaticDtorRecord;
#pragma force_active reset
