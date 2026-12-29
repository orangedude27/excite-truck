// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
} InitObj;
int sModelGlobalState[4] = {0};
static InitObj sObj1 = {0};
static int sDtorLink2[4] = {0};
static InitObj sObj2 = {0};
static int sDtorLink3[4] = {0};
static InitObj sObj3 = {0};
extern __declspec(section ".sdata") char sModelDtorRecord[];
extern __declspec(section ".sdata") int sModelInitFlag;
void fn_8000D838(char *);
void destroyModelEntryContainer(void);
void destroyModelRecordContainer(void);
void destroyModelInstancePool(void);
void __register_global_object(InitObj *, void (*)(void), InitObj *);

#pragma push
#pragma scheduling 603
void initModelGlobalStatics(void) {
    /* .ctors entry: register this unit's static-destructor record, then zero and
       register the three model-system global objects (instance pool, record
       container, entry container) with their deleting destructors. */
    fn_8000D838(sModelDtorRecord);

    sObj1.unk0 = 0;
    sModelInitFlag = 0xFFFF0000;
    sObj1.unk8 = 0;
    sObj1.unk4 = 0;
    sObj1.unk14 = 0;
    sObj1.unk10 = 0;
    __register_global_object(&sObj1, destroyModelInstancePool, (InitObj *)sModelGlobalState);

    sObj2.unk0 = 0;
    sObj2.unk8 = 0;
    sObj2.unk4 = 0;
    sObj2.unk14 = 0;
    sObj2.unk10 = 0;
    __register_global_object(&sObj2, destroyModelRecordContainer, (InitObj *)sDtorLink2);

    sObj3.unk0 = 0;
    sObj3.unk8 = 0;
    sObj3.unk4 = 0;
    sObj3.unk14 = 0;
    sObj3.unk10 = 0;
    __register_global_object(&sObj3, destroyModelEntryContainer, (InitObj *)sDtorLink3);
}
#pragma pop
