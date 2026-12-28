// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <macros.h>
extern void fn_8000D838(void *record); /* tag a record 0x31 and push it on the global static-destructor chain */
#define registerStaticDtor fn_8000D838 /* global rename blocked by the 50-unit rebuild cap; file-local alias, as in text_8000D800_.c */
#define registerArray fn_8002F53C /* runtime/array: register a fixed-size object array (base, ctor, dtor, elemSize, count) */
extern void jumpCamCircleSlotCtor(void);
extern unsigned char jumpCamUnitState[];
extern unsigned char jumpCamCircles[];
extern unsigned char jumpCamStaticDtorRecord;
extern unsigned int jumpCamDtorListEnd;
extern int jumpCamDtorTableEnd;
#pragma push
#pragma scheduling 603
/* Static constructor for the JumpCam feedback unit: tags and links this unit's
 * static-destructor record (jumpCamStaticDtorRecord) on the runtime's dtor chain,
 * initializes the unit's sbss/bss globals, and registers the jumpCamCircles pool
 * (12 entries of 0x10 bytes, no per-element ctor/dtor) with the runtime array
 * registry. The globals jumpCamDtorListEnd/C4 and jumpCamUnitState are only written here
 * (0x7B = 123 at jumpCamUnitState+4); their readers were not identified in this pass. */
void initJumpCamCircles(void) {
    registerStaticDtor(&jumpCamStaticDtorRecord);
    jumpCamDtorListEnd = 0xFFFF0000;
    *(int *)(jumpCamUnitState + 4) = 0x7B;
    *(int *)(jumpCamUnitState + 0) = 0;
    *(int *)(jumpCamUnitState + 8) = 0;
    *(int *)(jumpCamUnitState + 0xC) = 0;
    *(int *)(jumpCamUnitState + 0x10) = 0;
    jumpCamDtorTableEnd = 0x7F000000;
    registerArray(jumpCamCircles, jumpCamCircleSlotCtor, 0, 0xC, 0x10);
}
#pragma pop

#pragma force_active on
DECL_SECTION(".ctors") funcptr_t D_802ED48C = initJumpCamCircles;
#pragma force_active reset
