// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Register a static-destructor record on the global chain. */
extern void fn_8000D838(void *record);
#define registerStaticDtor fn_8000D838

/* MSL array constructor: call ctor once on each element of the array. */
extern void fn_8002F53C(void *array, void (*ctor)(void), int, int stride, int count);
#define constructArray fn_8002F53C

/* This module's static-destructor record, in .sbss. */
extern int lbl_8055D620;
#define sStaticDtorRecord lbl_8055D620

/* Default token value for the tips-camera subsystem. */
extern int lbl_8055D628;
#define sDefaultToken lbl_8055D628

/* No-op default constructor for each camera slot. */
extern void fn_80021948(void);
#define defaultTipsCameraCtor fn_80021948

/* Tips-camera sequence: up to eight 0x70-byte entries. */
extern char lbl_8035B758[];
#define sTipsCameras lbl_8035B758

#pragma scheduling invalid_target
/* Initialize the tips-camera subsystem: register its destructor record, set the
   default token, and default-construct the eight camera slots. */
void initTipsCameras(void) {
    registerStaticDtor(&sStaticDtorRecord);
    sDefaultToken = 0x7F000000;
    constructArray(sTipsCameras, defaultTipsCameraCtor, 0, 0x70, 8);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800218FC_0)(void) = initTipsCameras;
#pragma force_active reset
