// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

#include <static_dtor.h>

extern StaticDtorRecord gRaceResultDtorRecord; /* this module's record, in .sbss */
extern int gRaceResultStateWord;              /* state word right behind it */
void linkStaticDtorRecord(void *);
void initRaceResultModule(void);

#pragma section ".ctors$00"
DECL_SECTION(".ctors$00") funcptr_t D_802ED23C = initRaceResultModule;

void initRaceResultModule(void) {
#define RegisterStaticDtor fn_8000D838
#define s_dtorRecord       gRaceResultDtorRecord
#define s_stateWord        gRaceResultStateWord
    /* C++ static initializer (its .ctors entry is at 0x802ED23C) of the module
     * whose code starts at fn_801AE600: chain this module's static-destructor
     * record onto the global list, then set the module's state word to the
     * 0xFFFF0000 "nothing set yet" sentinel. */
    RegisterStaticDtor(&s_dtorRecord);
    s_stateWord = 0xFFFF0000;
#undef s_stateWord
#undef s_dtorRecord
#undef RegisterStaticDtor
}
