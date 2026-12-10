// mem — engine memory ids ("mem: bad memory id %d").
// Recovered TU window 0x802E3DF8..0x802E3EA8 (see docs/attribution_analysis.md).
// Static-init thunk fn_802E3EA8 (+ .ctors slot 0x802ED5F4) remains in
// auto/text_802E3EA8_.c pending a promotion pass.
extern void Abend_Panic(const char *, ...);
extern char kMsgBadMemoryId[];
#pragma scheduling invalid_target
/* Return the 128-byte-aligned base and size of the MEM1 (0) or MEM2 (1) arena; a bad arena id is a fatal error. */ void getMemoryArenaBounds(int arena, void **outLo, unsigned int *outSize) {
    unsigned int hi = 0;
    unsigned int lo = 0;

    /* Query MEM1 (0) or MEM2 (1) arena bounds, align lo up to 128 bytes, and return the aligned base/size; log bad arena ids. */
    if (arena == 0) {
        lo = OSGetMEM1ArenaLo();
        hi = OSGetMEM1ArenaHi();
    } else if (arena == 1) {
        lo = OSGetMEM2ArenaLo();
        hi = OSGetMEM2ArenaHi();
    } else {
        Abend_Panic(kMsgBadMemoryId, arena);
    }
    lo = (lo + 0x7f) & ~0x7f;
    *outLo = (void *)lo;
    *outSize = hi - lo;
}
#pragma scheduling on
