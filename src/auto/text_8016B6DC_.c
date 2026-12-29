// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef struct {
    int data;
    int count;
    int limit;
    int pad0c;
    int array;
    int cap;
} InitObj;
int sModelGlobalState[4] = {0};
static InitObj sInstancePoolObj = {0};
static int sDtorLink2[4] = {0};
static InitObj sRecordContainerObj = {0};
static int sDtorLink3[4] = {0};
static InitObj sEntryContainerObj = {0};
extern __declspec(section ".sdata") char sModelDtorRecord[];
extern __declspec(section ".sdata") int sModelInitFlag;
/* Shared runtime helper that chains a unit's static-destructor record onto the
   global list; too many units reference it to rename, so alias it here. */
#define registerDtorRecord fn_8000D838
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
    registerDtorRecord(sModelDtorRecord);

    sInstancePoolObj.data = 0;
    sModelInitFlag = 0xFFFF0000;
    sInstancePoolObj.limit = 0;
    sInstancePoolObj.count = 0;
    sInstancePoolObj.cap = 0;
    sInstancePoolObj.array = 0;
    __register_global_object(&sInstancePoolObj, destroyModelInstancePool, (InitObj *)sModelGlobalState);

    sRecordContainerObj.data = 0;
    sRecordContainerObj.limit = 0;
    sRecordContainerObj.count = 0;
    sRecordContainerObj.cap = 0;
    sRecordContainerObj.array = 0;
    __register_global_object(&sRecordContainerObj, destroyModelRecordContainer, (InitObj *)sDtorLink2);

    sEntryContainerObj.data = 0;
    sEntryContainerObj.limit = 0;
    sEntryContainerObj.count = 0;
    sEntryContainerObj.cap = 0;
    sEntryContainerObj.array = 0;
    __register_global_object(&sEntryContainerObj, destroyModelEntryContainer, (InitObj *)sDtorLink3);
}
#pragma pop
