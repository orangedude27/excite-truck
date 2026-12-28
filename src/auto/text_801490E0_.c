// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern void fn_8000D838(void *);
extern void destroyStringObject(void *, s32);
extern void __register_global_object(void *, void *, void *);
extern char sVtblFieldColorA[];
extern char sVtblFieldColorB[];
extern char sVtblFieldScale[];
extern char sVtblFieldResize[];
extern char sVtblFieldMove[];
/* Per-module state block: word 1 is seeded with 0x7B, the rest is cleared. */
s32 sParamFieldState[5] = {0};
/* Three-word link node that __register_global_object keeps for the string below. */
static s32 sStringDtorLink_8042FBB4[3] = {0};
/* This unit's inline-buffer string: {char *buf; s32 len; s32 cap} in front of a
 * 160-byte buffer that buf points into; destroyStringObject frees it at exit. */
static s32 sInlineStringObject[3 + 40] = {0};
/* This module's 8-byte static-destructor record {u8 tag; void *next}. */
extern s32 sUnitDtorRecord;
/* 0xAARRGGBB colours seeded at startup: opaque red and 50%-alpha black. */
extern s32 sFieldColorRed;
extern s32 sFieldColorBlack50;
/* The parameter-field widget objects: a vtable pointer, plus the current
 * palette/channel index for the two colour ones. */
extern s32 sFieldMove;
extern s32 sFieldResize;
extern s32 sFieldScale;
extern s32 sFieldColorB[2];
extern s32 sFieldColorA[2];

#pragma push
#pragma scheduling 603
#pragma opt_propagation off
/* Module static constructor (.ctors) for the parameter-field widget unit: links the
 * module's static-destructor record, seeds the field colours and state block, installs
 * the vtables of the five field widgets (Move, Resize, Scale, two colour fields) and
 * registers the global inline-buffer string for deletion at shutdown. */
/* Static constructor: registers the module's destructor record and global string, and installs the vtables of the five layout-field widgets. */ void initParamFieldStaticState(void) {
    /* Link this module's static-destructor record onto the global chain. */
    fn_8000D838(&sUnitDtorRecord);
    /* Seed the field-widget colours and clear the module state block. */
    sFieldColorRed = 0xFFFF0000;
    sParamFieldState[1] = 0x7B;
    sParamFieldState[0] = 0;
    sFieldColorBlack50 = 0x7F000000;
    sParamFieldState[2] = 0;
    sParamFieldState[3] = 0;
    sParamFieldState[4] = 0;
    /* Install the vtables of the five layout-field widgets: Move, Resize, Scale
     * and the two colour fields (whose second word starts at index 0). */
    sFieldMove = (s32)sVtblFieldMove;
    sFieldResize = (s32)sVtblFieldResize;
    sFieldScale = (s32)sVtblFieldScale;
    sFieldColorB[0] = (s32)sVtblFieldColorB;
    sFieldColorB[1] = 0;
    sFieldColorA[0] = (s32)sVtblFieldColorA;
    sFieldColorA[1] = 0;
    /* Give the global string its inline buffer and length, then register it for
     * deletion at shutdown. */
    sInlineStringObject[0] = (s32)&sInlineStringObject[3];
    sInlineStringObject[2] = 0x28;
    sInlineStringObject[1] = 0;
    __register_global_object(sInlineStringObject, destroyStringObject, sStringDtorLink_8042FBB4);
}
#pragma pop
