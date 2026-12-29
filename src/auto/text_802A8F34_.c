// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
#include <macros.h>

void initModelGroupRegistry(void);
DECL_SECTION(".ctors") funcptr_t D_802ED534 = initModelGroupRegistry;

#pragma push
#pragma small_data off
/* The model-group registry: a count/capacity array of model groups whose
 * storage (MODEL_GROUP_CAPACITY pointers) starts right after this header. */
typedef struct ModelGroupRegistry {
    void **groups; /* +0x00 group pointers, stored just past this header */
    int count;     /* +0x04 groups in use */
    int capacity;  /* +0x08 pointer slots available */
} ModelGroupRegistry;

#define MODEL_GROUP_CAPACITY 10

extern unsigned char sModelGroupDtorRecord;
extern int sUnusedFFFF0000; /* written once here as 0xFFFF0000; nothing else reads it */
extern ModelGroupRegistry gModelGroupRegistry;
extern unsigned char sModelGroupDtorLink[];
extern void fn_8000D838(void *);
#define RegisterStaticDtor fn_8000D838
extern void destroyModelGroupRegistry(void);
extern void __register_global_object(void *, void (*)(void), void *, int);

#pragma push
#pragma small_data off
#pragma scheduling invalid_target
void initModelGroupRegistry(void) {
    /* Static initializer for the model-group registry: register its
     * static-destructor record, point it at the 10 group slots that follow the
     * header with count 0, and register destroyModelGroupRegistry as its
     * global destructor. */
    RegisterStaticDtor(&sModelGroupDtorRecord);
    sUnusedFFFF0000 = 0xFFFF0000;
    gModelGroupRegistry.groups = (void **)((char *)&gModelGroupRegistry + sizeof(ModelGroupRegistry));
    gModelGroupRegistry.capacity = MODEL_GROUP_CAPACITY;
    gModelGroupRegistry.count = 0;
    ((void (*)(void *, void *, void *))__register_global_object)(&gModelGroupRegistry, destroyModelGroupRegistry, (char *)&sModelGroupDtorLink);
}
#pragma scheduling on
