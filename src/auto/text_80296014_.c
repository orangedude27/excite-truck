// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern void truckLightEntryCtor(void);
extern int truckLightDtorRecord;
extern char truckLightQueue[];
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern void truckLightEntryCtor(void);
extern int truckLightDtorRecord;
extern char truckLightQueue[];
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern void truckLightEntryCtor(void);
extern int truckLightDtorRecord;
extern char truckLightQueue[];
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern void truckLightEntryCtor(void);
extern int truckLightDtorRecord;
extern char truckLightQueue[];
extern void fn_8000D838(void *);
extern void fn_8002F53C(void *, void (*)(void), int, int, int);
extern void truckLightEntryCtor(void);
extern int truckLightDtorRecord;
extern char truckLightQueue[];
#pragma scheduling invalid_target
void initTruckLightPool(void) {
    /* Initializes a fixed-size object pool/storage (8 entries of 0x184 bytes) using callback truckLightEntryCtor. */
#define poolStorage truckLightQueue
#define poolState truckLightDtorRecord
#define Pool_Init fn_8002F53C
#define Pool_ClearState fn_8000D838
#define Pool_ConstructEntry truckLightEntryCtor

    Pool_ClearState(&poolState);
    Pool_Init(poolStorage, Pool_ConstructEntry, 0, 0x184, 8);

#undef poolStorage
#undef poolState
#undef Pool_Init
#undef Pool_ClearState
#undef Pool_ConstructEntry
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80296014_0)(void) = initTruckLightPool;
#pragma force_active reset
