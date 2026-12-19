// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *sColorModuleDtorRecord;
extern int sModuleColorSentinel;
void fn_8000D838(void *);
/* Registers this module's static-destructor record and sets its 32-bit aRGB
 * value to 0xFFFF0000 (opaque red). */
void initModuleDtorAndColorSentinel(void) {
#define sDtorRecord sColorModuleDtorRecord /* static-destructor record for this module */
#define sColor sModuleColorSentinel      /* 32-bit aRGB value */
    fn_8000D838(&sDtorRecord);
    sColor = 0xFFFF0000;
#undef sColor
#undef sDtorRecord
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80160AE8_0)(void) = initModuleDtorAndColorSentinel;
#pragma force_active reset
