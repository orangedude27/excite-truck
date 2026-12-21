// mem — engine memory ids ("mem: bad memory id %d").
// Recovered TU window 0x802E3DF8..0x802E3EA8 (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord55FF28 (+ .ctors slot 0x802ED5F4) remains in
// auto/text_802E3EA8_.c pending a promotion pass.
extern void Abend_Panic(const char *, ...);
extern char kMsgBadMemoryId[];
#pragma scheduling invalid_target
/* Return the 128-byte-aligned base and size of the MEM1 (id 0) or MEM2 (id 1) arena; a bad memory id panics with "mem: bad memory id %d". */ /* Return the 128-byte-aligned base and size of the MEM1 (0) or MEM2 (1) arena; a bad arena id is a fatal error. */ void getMemoryArenaBounds(int memId, void **baseOut, unsigned int *sizeOut) {
    unsigned int arenaHi = 0;
    unsigned int arenaLo = 0;

    /* Query MEM1 (0) or MEM2 (1) arena bounds, align lo up to 128 bytes, and return the aligned base/size; log bad arena ids. */
    if (memId == 0) {
        arenaLo = OSGetMEM1ArenaLo();
        arenaHi = OSGetMEM1ArenaHi();
    } else if (memId == 1) {
        arenaLo = OSGetMEM2ArenaLo();
        arenaHi = OSGetMEM2ArenaHi();
    } else {
        Abend_Panic(kMsgBadMemoryId, memId);
    }
    arenaLo = (arenaLo + 0x7f) & ~0x7f;
    *baseOut = (void *)arenaLo;
    *sizeOut = arenaHi - arenaLo;
}
#pragma scheduling on
