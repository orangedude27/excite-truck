// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Debug list built by this unit: data points at the inline storage[16] and the
   runtime static-destructor link node is chained through the link words. */
typedef struct DebugArray {
    void **data;
    int count, capacity;
    void *storage[16];
} DebugArray;

int sDebugArrayLink1[3] = {0};
static DebugArray sDebugArray1 = {0};
static int sDebugArrayLink2[3] = {0};
static DebugArray sDebugArray2 = {0};
__declspec(section ".sdata") extern unsigned char sDtorRecord_8055F9E0[];
extern void fn_8000D838(void *);
extern void destroyFirstDebugArray(void *, int);
extern void destroySecondDebugArray(void *, int);
extern void __register_global_object(void *, void (*)(void *, int), void *);
#pragma push
#pragma scheduling 603
#pragma pool_data on
/* .ctors static initializer: chain this unit's static-destructor record
 * (sDtorRecord_8055F9E0), then build the two capacity-16 debug arrays in their
 * inline storage and register each with the runtime cleanup list. */
void initGlobalDebugArrays(void)
{
    fn_8000D838(sDtorRecord_8055F9E0);

    sDebugArray1.data = sDebugArray1.storage;
    sDebugArray1.capacity = 16;
    sDebugArray1.count = 0;
    __register_global_object(&sDebugArray1, destroyFirstDebugArray, sDebugArrayLink1);

    sDebugArray2.data = sDebugArray2.storage;
    sDebugArray2.capacity = 16;
    sDebugArray2.count = 0;
    __register_global_object(&sDebugArray2, destroySecondDebugArray, sDebugArrayLink2);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802B59D4_0)(void) = initGlobalDebugArrays;
#pragma force_active reset
