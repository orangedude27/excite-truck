// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>

/* Lazily-initialized global nw4hbm::ut objects: the TagProcessorBase
 * singletons for char and for wchar_t. Guard bytes and objects live in .sdata. */
__declspec(section ".sdata") extern u8 lbl_8055DEBC;
__declspec(section ".sdata") extern u8 lbl_8055DEBD;
__declspec(section ".sdata") extern char lbl_8055DEB4[];
__declspec(section ".sdata") extern char lbl_8055DEB8[];

#define gTagProcessorCharReady  lbl_8055DEBC
#define gTagProcessorWideReady  lbl_8055DEBD
#define gTagProcessorChar       lbl_8055DEB4
#define gTagProcessorWide       lbl_8055DEB8

extern void fn_8010C7DC(void *);  /* TagProcessorBase<char> vtable-pointer constructor */
extern void fn_8010D0E0(void *);  /* TagProcessorBase<wchar_t> vtable-pointer constructor */
extern void fn_8010C7EC(void);    /* TagProcessorBase<char> deleting destructor */
extern void fn_8010D0F0(void);    /* TagProcessorBase<wchar_t> deleting destructor */
extern char lbl_8041D4F0[];       /* global-object registry node for the char instance */
extern char lbl_8041D4FC[];       /* global-object registry node for the wchar_t instance */
extern void __register_global_object(void *, void (*)(void), void *);

/* The generated symbol can't be renamed (an unconfigured leftover unit, text_801076D0.cpp,
 * still mentions it, so the build rule for its object is missing); this alias names it. */
#define initTagProcessorGlobals fn_80116644
void fn_80116644(void) {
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
