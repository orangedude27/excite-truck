// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void *, void *, unsigned long, unsigned long);
extern char sPoolDtorRecord;
extern int sPoolFlags;
extern char sPoolEntries[];
extern void emptyPoolEntryCtor(void);
#pragma push
#pragma scheduling 603
/* Static initializer for the 8-entry object pool: registers the pool's destructor
 * record, sets the pool flags to 0x7F000000 and constructs 8 entries of 0x1C bytes
 * each with a no-op constructor. */
void initPoolState(void) {
    fn_8000D838(&sPoolDtorRecord);
    sPoolFlags = 0x7F000000;
    fn_8002F53C(sPoolEntries, emptyPoolEntryCtor, 0, 0x1C, 8);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802A81A0_0)(void) = initPoolState;
#pragma force_active reset
