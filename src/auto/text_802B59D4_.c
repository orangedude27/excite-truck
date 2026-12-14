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
extern unsigned char lbl_804BE448[];
__declspec(section ".sdata") extern unsigned char lbl_8055F9E0[];
extern void fn_8000D838(void *);
extern void destroyFirstDebugArray(void *, int);
extern void destroyDebugGlobalObject(void *, int);
extern void __register_global_object(void *, void (*)(void *, int), void *);
static inline InitArrayB59D4 *initArrayB59D4(InitArrayB59D4 *a) {
    a->data = a->storage;
    a->capacity = 16;
    a->count = 0;
    return a;
}
/* Construct and register the two embedded arrays without defining their data. */
#pragma push
#pragma scheduling 603
#pragma opt_propagation off
#pragma cplusplus on
extern "C" void fn_802B59D4(void)
{
  unsigned char *base = lbl_804BE448;
  InitArrayB59D4 *first;
  InitArrayB59D4 *second;
  unsigned char *temp;
  fn_8000D838(lbl_8055F9E0);
  first = (InitArrayB59D4 *) (base + 0xC);
  first->data = first->storage;
  first->capacity = 16;
  first->count = 0;
  __register_global_object(first, destroyFirstDebugArray, (&((B59D4Group *) base)[0].array1) - 0xC);
  (second = (InitArrayB59D4 *) (base + 0x64))->data = ((InitArrayB59D4 *) (base + 0x64))->storage;
  temp = base + 0x58;
  ((InitArrayB59D4 *) (base + 0x64))->capacity = 16;
  second->count = 0;
  __register_global_object((InitArrayB59D4 *) (base + 0x64), destroyDebugGlobalObject, temp);
}
#pragma pop

#pragma cplusplus reset
