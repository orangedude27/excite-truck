// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char sDtorRecord_8055E928;
extern unsigned char gSoeventRecords[];
extern unsigned char soeventClassTable[];
extern void noopSoeventStub(void);
extern void noopSoeventClassCtor(void);
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
#pragma scheduling invalid_target
/* Initialize a subsystem: reset its state and construct two fixed-size object arrays
 * (8 elements of 0x18 bytes, 0x20 elements of 0x4C4 bytes) using empty constructors. */
/* Static ctor (.ctors): link the soevent state node into the static-dtor chain and construct the 8 soevent spawn records (0x18) and the 0x20-entry class table (0x4C4) with empty constructors. */ void initSoeventSystem(void) {
    fn_8000D838(&sDtorRecord_8055E928);
    fn_8002F53C(gSoeventRecords, noopSoeventStub, 0, 0x18, 8);
    fn_8002F53C(soeventClassTable, noopSoeventClassCtor, 0, 0x4C4, 0x20);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801D3264_0)(void) = initSoeventSystem;
#pragma force_active reset
