// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
#include <macros.h>

void initModelGroupRegistry(void);
DECL_SECTION(".ctors") funcptr_t D_802ED534 = initModelGroupRegistry;

#pragma push
#pragma small_data off
typedef struct { void *p; int a; int b; } GlobalObj;
extern unsigned char sModelGroupDtorRecord;
extern int lbl_8055F8D0;
extern GlobalObj gModelGroupRegistry;
extern unsigned char sModelGroupDtorLink[];
extern void fn_8000D838(void *);
extern void destroyModelGroupRegistry(void);
extern void __register_global_object(void *, void (*)(void), void *, int);

#pragma scheduling invalid_target
void initModelGroupRegistry(void) {
    /* Initialize a global object (storage pointer, capacity 10, count 0) and register its destructor. */
    fn_8000D838(&sModelGroupDtorRecord);
    lbl_8055F8D0 = 0xFFFF0000;
    gModelGroupRegistry.p = (char *)&gModelGroupRegistry + 12;
    gModelGroupRegistry.b = 10;
    gModelGroupRegistry.a = 0;
    ((void (*)(void *, void *, void *))__register_global_object)(&gModelGroupRegistry, destroyModelGroupRegistry, (char *)&sModelGroupDtorLink);
}
#pragma scheduling on
