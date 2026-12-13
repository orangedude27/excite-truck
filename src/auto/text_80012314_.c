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
/* Startup ctor: seeds the four HUD colors, zeroes the art-set holder's slot, and registers that global object for deletion at exit. */ void initHudStaticState(void) {
    /* HUD module static constructor (.ctors): register the static-destructor
       record, seed the HUD row/marker colors, clear the global picture
       object's art-set handle and register that object for shutdown cleanup. */
#define s_staticDtorRecord sHudStaticDtorRecord
#define s_hudColor80       sHudColorBlack50 /* 0x7F000000, no reader found yet */
#define s_hudCurrentRowColor sHudColorWhite64 /* 0x64FFFFFF: current marker row */
#define s_hudNextRowColor  sHudColorBlack64 /* 0x64000000: following marker row */
#define s_hudBarMarkerColor sHudColorGray /* 0xFFA6B3B3: tick drawn on HUD bars */
#define s_hudPicture       sArtSetHolderObject /* global picture object, art-set handle at 0x50 */
    fn_8000D838(&s_staticDtorRecord);
    s_hudCurrentRowColor = 0x64FFFFFF;
    s_hudBarMarkerColor = 0xFFA70000 - 0x4C4D;
    s_hudColor80 = 0x7F000000;
    s_hudNextRowColor = 0x64000000;
    s_hudPicture[0x14] = 0;
    __register_global_object(&s_hudPicture[0], &deleteArtSetHolder, &sArtSetHolderDtorVtable[0]);
#undef s_hudPicture
#undef s_hudBarMarkerColor
#undef s_hudNextRowColor
#undef s_hudCurrentRowColor
#undef s_hudColor80
#undef s_staticDtorRecord
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80012314_0)(void) = initHudStaticState;
#pragma force_active reset
