// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned char sDtorRecord_8055EAF0;
extern unsigned char sPlayerDrawListBase[];
extern unsigned char sEventContext[];
extern void noopCarPreviewHook(void);
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern void resetEventContext(void *);
extern int lbl_8055EAF8;
extern float lbl_8055EAFC;
extern int lbl_8055EB00;
extern float sConstFloatPiOver4;
#pragma scheduling invalid_target
/* Static ctor: registers a destructor node, sets default preview parameters, builds the 4 per-player draw-list entries, and zeroes the preview state block. */ void initCarPreviewSubsystem(void) {
    /* Initializes the subsystem state: clears/reset state, sets default parameters, creates 4 fixed-size entries in the pool, and initializes the related object. */
    fn_8000D838(&sDtorRecord_8055EAF0);
    lbl_8055EAF8 = 0xFFFF0000;
    lbl_8055EAFC = sConstFloatPiOver4;
    lbl_8055EB00 = 0x7F000000;
    fn_8002F53C(sPlayerDrawListBase, noopCarPreviewHook, 0, 0x38, 4);
    resetEventContext(sEventContext);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801E9C18_0)(void) = initCarPreviewSubsystem;
#pragma force_active reset
