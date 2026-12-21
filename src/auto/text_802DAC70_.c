// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, int, int);
extern unsigned char gBoneLightDtorRecord;
extern float gBoneMatrixTable[];
extern float cpuLightParams[];
extern void noopMatrixElementInit(void);
extern void noopVec3ElementInit(void);
#define pushStaticDtorRecord fn_8000D838
#define constructArrayElements fn_8002F53C
#define noopMatrixCtor noopMatrixElementInit   /* no-op ctor for 0x30-byte matrix elements */
#define noopVecCtor noopVec3ElementInit      /* no-op ctor for 0xC-byte vec elements */

#pragma scheduling invalid_target
/* .ctors initializer for the bone/light tables: register the module's static
   dtor record, then construct gBoneMatrixTable (0x30-byte matrix elements,
   0x16 entries) and cpuLightParams (0xC-byte vec elements, 0x51 entries)
   with no-op element constructors. */
void initBoneAndLightTables(void) {
    pushStaticDtorRecord(&gBoneLightDtorRecord);
    constructArrayElements(gBoneMatrixTable, noopMatrixCtor, 0, 0x30, 0x16);
    constructArrayElements(cpuLightParams, noopVecCtor, 0, 0xC, 0x51);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802DAC70_0)(void) = initBoneAndLightTables;
#pragma force_active reset
