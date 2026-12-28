#include "types.h"
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern int sSpinMatrixDtorRecord; /* static-destructor record of the unit's static object (tag 0x31 at +0, link at +4) */
extern int sSpinMatrixCapacitySentinel; /* +0x8 word of that same static object */
extern int gSpinMatrixTable[];
extern int gObjectPrevPositions[]; /* 8 entries of {s32 frame; f32 x, y, z}: last sampled position per tracked object */
extern void noopMatrixElementInit(void);
extern void noopPrevPositionElementInit(void);
extern void fn_8000D838(void *);
/* MSL __construct_array: run ctor(elem, 1) over count elements of elemSize bytes, then
   dtor(elem, -1) back down the constructed prefix when a destructor was supplied (arg 5
   of this shared prototype is the destructor slot; 0 means none). */
extern void fn_8002F53C(void *, void *, int, int, int);
#pragma scheduling invalid_target
void initSpinMatrixTables(void) {
    /* Unit static initializer (.ctors): register the unit's static destructor, set the
       static object's +0x8 word to 0xFFFF0000, construct the 16 spin matrices (0x30 bytes
       each, trivial constructor) and the 8 previous-position entries (0x10 bytes each,
       empty constructor). */
    fn_8000D838(&sSpinMatrixDtorRecord);
    sSpinMatrixCapacitySentinel = 0xFFFF0000;
    fn_8002F53C(gSpinMatrixTable, noopMatrixElementInit, 0, 0x30, 0x10);
    fn_8002F53C(gObjectPrevPositions, noopPrevPositionElementInit, 0, 0x10, 8);
}
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED1EC = initSpinMatrixTables;
