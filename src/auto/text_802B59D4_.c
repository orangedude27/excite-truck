// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef struct InitArrayB59D4 {
    void **data;
    int count, capacity;
    void *storage[16];
} InitArrayB59D4;
typedef struct DtorNodeB59D4 {
    void *a, *b, *c;
} DtorNodeB59D4;
typedef struct B59D4Group {
    DtorNodeB59D4 node1;
    InitArrayB59D4 array1;
    DtorNodeB59D4 node2;
    InitArrayB59D4 array2;
} B59D4Group;
int sDebugArrayLink1[3] = {0};
static InitArrayB59D4 sObj1 = {0};
static int sDtorLink2[3] = {0};
static InitArrayB59D4 sObj2 = {0};
__declspec(section ".sdata") extern unsigned char sDtorRecord_8055F9E0[];
extern void fn_8000D838(void *);
extern void destroyFirstDebugArray(void *, int);
extern void destroySecondDebugArray(void *, int);
extern void __register_global_object(void *, void (*)(void *, int), void *);
#pragma push
#pragma scheduling 603
#pragma pool_data on
/* Static initializer: run the .sdata init hook (fn_8000D838), then construct the two capacity-16 debug arrays (sObj1/sObj2) and register each with the runtime for cleanup. */ void initGlobalDebugArrays(void)
{
    fn_8000D838(sDtorRecord_8055F9E0);

    sObj1.data = sObj1.storage;
    sObj1.capacity = 16;
    sObj1.count = 0;
    __register_global_object(&sObj1, destroyFirstDebugArray, sDebugArrayLink1);

    sObj2.data = sObj2.storage;
    sObj2.capacity = 16;
    sObj2.count = 0;
    __register_global_object(&sObj2, destroySecondDebugArray, sDtorLink2);
}
#pragma pop
