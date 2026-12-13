// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern s32 sHudStaticDtorRecord;
extern s32 sHudColorGray;
extern s32 sHudColorWhite64;
extern s32 sHudColorBlack50;
extern s32 sHudColorBlack64;
extern s32 sArtSetHolderObject[0x54];
extern void deleteArtSetHolder(void);
extern s32 sArtSetHolderDtorVtable[];
// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#pragma scheduling invalid_target
/* Initializes global UI color/state values and registers the associated global object. */
void initHudStaticState(void) {
    fn_8000D838(&sHudStaticDtorRecord);
    sHudColorWhite64 = 0x64FFFFFF;
    sHudColorGray = 0xFFA70000 - 0x4C4D;
    sHudColorBlack50 = 0x7F000000;
    sHudColorBlack64 = 0x64000000;
    sArtSetHolderObject[0x14] = 0;
    __register_global_object(&sArtSetHolderObject[0], &deleteArtSetHolder, &sArtSetHolderDtorVtable[0]);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80012314_0)(void) = initHudStaticState;
#pragma force_active reset
