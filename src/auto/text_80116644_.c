// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

/* Lazy-initialized global nw4hbm::ut objects: a CharWriter and the single
 * TagProcessorBase instance. Guard bytes and objects live in .sdata. */
__declspec(section ".sdata") extern u8 lbl_8055DEBC;
__declspec(section ".sdata") extern u8 lbl_8055DEBD;
__declspec(section ".sdata") extern char lbl_8055DEB4[];
__declspec(section ".sdata") extern char lbl_8055DEB8[];

#define gCharWriterReady  lbl_8055DEBC
#define gTagProcReady     lbl_8055DEBD
#define gCharWriter       lbl_8055DEB4
#define gTagProcessor     lbl_8055DEB8

extern void fn_8010C7DC(void *);  /* CharWriter vtable-pointer constructor */
extern void fn_8010D0E0(void *);  /* TagProcessorBase vtable-pointer constructor */
extern void fn_8010C7EC(void);    /* CharWriter deleting destructor */
extern void fn_8010D0F0(void);    /* TagProcessorBase deleting destructor */
extern char lbl_8041D4F0[];       /* global-object registry node for the CharWriter */
extern char lbl_8041D4FC[];       /* global-object registry node for the TagProcessorBase */
extern void __register_global_object(void *, void (*)(void), void *);

void fn_80116644(void) {
    /* Lazily construct and register the global CharWriter and TagProcessorBase. */
    if ((s8)gCharWriterReady == 0) {
        fn_8010C7DC(gCharWriter);
        __register_global_object(gCharWriter, fn_8010C7EC, lbl_8041D4F0);
        gCharWriterReady = 1;
    }
    if ((s8)gTagProcReady == 0) {
        fn_8010D0E0(gTagProcessor);
        __register_global_object(gTagProcessor, fn_8010D0F0, lbl_8041D4FC);
        gTagProcReady = 1;
    }
}
