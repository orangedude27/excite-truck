// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, unsigned long, unsigned long);
extern char sPoolDtorRecord;
extern int lbl_8055F8B8;
extern char lbl_804BD5D8[];
extern void emptyPoolEntryCtor(void);
#pragma scheduling invalid_target
/* Initializes the pool state at sPoolDtorRecord/lbl_8055F8B8 and constructs 8 entries
 * of 0x1C bytes in lbl_804BD5D8 using emptyPoolEntryCtor as the constructor. */
void initPoolState(void) {
#define poolState sPoolDtorRecord
#define poolFlags lbl_8055F8B8
#define poolStorage lbl_804BD5D8
#define poolCtor emptyPoolEntryCtor

    fn_8000D838(&poolState);
    poolFlags = 0x7F000000;
    fn_8002F53C(poolStorage, poolCtor, 0, 0x1C, 8);

#undef poolState
#undef poolFlags
#undef poolStorage
#undef poolCtor
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802A81A0_0)(void) = initPoolState;
#pragma force_active reset
