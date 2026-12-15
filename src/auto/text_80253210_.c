// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern void uiCameraEntryCtor(void);
extern int sUiCameraDtorRecord;
extern char gUiCameraTable[];
#pragma scheduling invalid_target
void initUiCameraTable(void) {
    /* Initialize the subsystem state and construct its fixed-size object array. */
    #define InitSubsystemState fn_8000D838
    #define ConstructArray     fn_8002F53C
    #define gSubsystemState    sUiCameraDtorRecord
    #define gObjectArray       gUiCameraTable
    #define ObjectCtor         uiCameraEntryCtor

    InitSubsystemState(&gSubsystemState);
    ConstructArray(gObjectArray, ObjectCtor, 0, 0x78, 2);

    #undef InitSubsystemState
    #undef ConstructArray
    #undef gSubsystemState
    #undef gObjectArray
    #undef ObjectCtor
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80253210_0)(void) = initUiCameraTable;
#pragma force_active reset
