// .ctors thunk for the race-result module (text_801AE600_.c); its .ctors entry is at 0x802ED23C.
#include <types.h>

#include <static_dtor.h>

extern StaticDtorRecord gRaceResultDtorRecord; /* this module's record, in .sbss */
extern int gRaceResultStateWord;              /* state word right behind it */
void fn_8000D838(void *);
void initRaceResultModule(void);

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_801AE570_0)(void) = initRaceResultModule;
#pragma force_active reset

void initRaceResultModule(void) {
    /* C++ static initializer (its .ctors entry is at 0x802ED23C) of the race-result
     * module in text_801AE600_.c: push this module's static-destructor record onto
     * the global list, then set the module's state word to the 0xFFFF0000
     * "nothing set yet" sentinel. */
    fn_8000D838(&gRaceResultDtorRecord);
    gRaceResultStateWord = 0xFFFF0000;
}
