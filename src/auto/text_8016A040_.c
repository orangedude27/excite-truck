#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern int lbl_8055E348;
extern int lbl_8055E350;
extern int gSpinMatrixTable[];
extern int gObjectPrevPositions[];
extern void fn_80144DC8(void);
extern void fn_8016A0AC(void);
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, int, int, int);

extern int lbl_8055E348;          /* static-destructor record of the unit's static object (tag 0x31 at +0, link at +4) */
extern int lbl_8055E350;          /* +0x8 word of that static object */
extern int gObjectPrevPositions[]; /* 8 entries of {s32 frame; f32 x, y, z}: last sampled position per tracked object */
#pragma scheduling invalid_target
void initSpinMatrixTables(void) {
    /* Unit static initializer (.ctors): register the unit's static destructor, set the
       static object's +0x8 word to 0xFFFF0000, construct the 16 spin matrices (0x30 bytes
       each, trivial constructor) and the 8 previous-position entries (0x10 bytes each,
       empty constructor). */
    fn_8000D838(&lbl_8055E348);
    lbl_8055E350 = 0xFFFF0000;
    fn_8002F53C(gSpinMatrixTable, fn_80144DC8, 0, 0x30, 0x10);
    fn_8002F53C(gObjectPrevPositions, fn_8016A0AC, 0, 0x10, 8);
}
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED1EC = initSpinMatrixTables;
