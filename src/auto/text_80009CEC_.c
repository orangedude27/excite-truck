// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
/* Global object with a small inline buffer: data points at inlineBuffer while the
 * object still uses its own storage; capacity is the size of that storage. */
struct InlineBufferObject {
    unsigned char *data;            /* 0x00: current storage */
    int length;                     /* 0x04: bytes stored */
    int capacity;                   /* 0x08: bytes available in the storage */
    unsigned char inlineBuffer[28]; /* 0x0C: built-in storage used before growing */
};

/* Per-module static state, in memory order: the shared 5-word state block, the
 * C++ global-object link node, then the registered buffer object. */
static int sStateWords[5] = {0};
static int sGlobalObjectLink[3] = {0};
static struct InlineBufferObject sGlobalBuffer = {0};

extern void fn_8000D838(void *);
extern void destroyRegisteredGlobalObject(void);
extern void __register_global_object(void *, void *, void *);
extern int sBufferStaticDtorRecord;
extern int sBufferListEnd;

#pragma push
#pragma scheduling 603
#pragma opt_propagation off
/* Static initializer (.ctors) for the module's global inline-buffer object: chain
 * the module's static-destructor record, reset the shared 5-word state block (slot
 * 1 holds the 0x7B "empty entry" type), point the buffer at its inline storage and
 * register the object so its destructor runs at exit. */
/* Module static initializer (.ctors): chain the module's static-destructor record, reset the shared 5-word state block, point the global inline buffer at its own 28-byte storage and register it for deletion at exit. */ void initGlobalBufferStatic(void) {
#define registerStaticDtor fn_8000D838
    registerStaticDtor(&sBufferStaticDtorRecord);
#undef registerStaticDtor
    sStateWords[0] = 0;
    sStateWords[2] = 0;
    sStateWords[1] = 0x7B;
    sStateWords[3] = 0;
    sStateWords[4] = 0;
    sBufferListEnd = 0x7F000000;
    sGlobalBuffer.data = sGlobalBuffer.inlineBuffer;
    sGlobalBuffer.capacity = 28;
    sGlobalBuffer.length = 0;
    __register_global_object(&sGlobalBuffer, destroyRegisteredGlobalObject, sGlobalObjectLink);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80009CEC_0)(void) = initGlobalBufferStatic;
#pragma force_active reset
