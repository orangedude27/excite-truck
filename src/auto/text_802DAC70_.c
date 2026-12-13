// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, int, int);
extern unsigned char gBoneLightDtorRecord;
extern float gBoneMatrixTable[];
extern float cpuLightParams[];
extern void fn_80144DC8(void);
extern void fn_8001BA68(void);
#define pushStaticDtorRecord fn_8000D838
#define constructArrayElements fn_8002F53C
#define noopMatrixCtor fn_80144DC8   /* no-op ctor for 0x30-byte matrix elements */
#define noopVecCtor fn_8001BA68      /* no-op ctor for 0xC-byte vec elements */

#pragma scheduling invalid_target
/* Initializes subsystem state: links gBoneLightDtorRecord into the list managed by
 * fn_8000D838, then constructs the fixed-size element arrays at gBoneMatrixTable
 * (0x30-byte elements, 0x16 entries) and cpuLightParams (0xC-byte elements,
 * 0x51 entries) using fn_8002F53C with their respective callbacks. */
void initBoneAndLightTables(void) {
    fn_8000D838(&gBoneLightDtorRecord);
    fn_8002F53C(gBoneMatrixTable, fn_80144DC8, 0, 0x30, 0x16);
    fn_8002F53C(cpuLightParams, fn_8001BA68, 0, 0xC, 0x51);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802DAC70_0)(void) = initBoneAndLightTables;
#pragma force_active reset
