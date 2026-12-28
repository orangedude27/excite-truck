// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

/* Lazily-initialized global nw4hbm::ut objects: the TagProcessorBase
 * singletons for char and for wchar_t. Guard bytes and objects live in .sdata. */
__declspec(section ".sdata") extern u8 lbl_8055DEBC;
__declspec(section ".sdata") extern u8 lbl_8055DEBD;
__declspec(section ".sdata") extern char lbl_8055DEB4[];
__declspec(section ".sdata") extern char sTagProcessorWide[];

#define gTagProcessorCharReady  lbl_8055DEBC
#define gTagProcessorWideReady  lbl_8055DEBD
#define gTagProcessorChar       lbl_8055DEB4
#define gTagProcessorWide       sTagProcessorWide

extern void fn_8010C7DC(void *);  /* TagProcessorBase<char> vtable-pointer constructor */
extern void fn_8010D0E0(void *);  /* TagProcessorBase<wchar_t> vtable-pointer constructor */
extern void fn_8010C7EC(void);    /* TagProcessorBase<char> deleting destructor */
extern void fn_8010D0F0(void);    /* TagProcessorBase<wchar_t> deleting destructor */
extern char lbl_8041D4F0[];       /* global-object registry node for the char instance */
extern char lbl_8041D4FC[];       /* global-object registry node for the wchar_t instance */
extern void __register_global_object(void *, void (*)(void), void *);

/* Lazily construct and register the global TagProcessorBase singletons. */
/* Lazily construct and register the global TagProcessorBase singletons for char and wchar_t (one-time, guarded). */ void initGlobalTagProcessors(void) {
    /* Lazily construct and register the global TagProcessorBase singletons. */
    if ((s8)gTagProcessorCharReady == 0) {
        fn_8010C7DC(gTagProcessorChar);
        __register_global_object(gTagProcessorChar, fn_8010C7EC, lbl_8041D4F0);
        gTagProcessorCharReady = 1;
    }
    if ((s8)gTagProcessorWideReady == 0) {
        fn_8010D0E0(gTagProcessorWide);
        __register_global_object(gTagProcessorWide, fn_8010D0F0, lbl_8041D4FC);
        gTagProcessorWideReady = 1;
    }
}
