// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char lbl_8040EC90[];
extern char lbl_8040EC84[];
extern void __ct__Q46nw4hbm3snd6detail7ChannelFv(void);
extern void __dt__Q46nw4hbm3snd6detail7ChannelFv(void);
extern void destroySndChannelPool(void);
extern void fn_8002F53C(void *, void (*)(void), void (*)(void), int, int);
extern void __register_global_object(void *, void (*)(void), void *);
/* Static constructor for the global nw4hbm::snd::detail::Channel pool: builds the 0x41 channels (0xE8 bytes each) and registers destroySndChannelPool so the array is torn down at shutdown. */ void initSndChannelPool(void) {
    /* Construct the global nw4hbm sound channel pool and register its cleanup. */
    fn_8002F53C(lbl_8040EC90, __ct__Q46nw4hbm3snd6detail7ChannelFv, __dt__Q46nw4hbm3snd6detail7ChannelFv, 0xE8, 0x41);
    __register_global_object(0, destroySndChannelPool, lbl_8040EC84);
}

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_800EAE58_0)(void) = initSndChannelPool;
#pragma force_active reset
