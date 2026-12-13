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

#pragma scheduling invalid_target
void initSpinMatrixTables(void) {
    fn_8000D838(&lbl_8055E348);
    lbl_8055E350 = 0xFFFF0000;
    fn_8002F53C(gSpinMatrixTable, fn_80144DC8, 0, 0x30, 0x10);
    fn_8002F53C(gObjectPrevPositions, fn_8016A0AC, 0, 0x10, 8);
}
#pragma scheduling on

DECL_SECTION(".ctors") funcptr_t D_802ED1EC = initSpinMatrixTables;
