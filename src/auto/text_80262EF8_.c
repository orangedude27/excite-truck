// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

#include <types.h>
#include <static_dtor.h>

/* The five-word UI/menu descriptor the menu builders read for this controller;
   word 1 holds its menu id (0x7B). */
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} TimedUiGroupMenuState;

/* The global timed UI-group controller widget: vtable (the base one first, the
   derived one once the instance is set up), a payload word and a float payload. */
typedef struct {
    void *vtable;
    unsigned char unk_04[0x10];
    unsigned int unk_14;
    float unk_18;
} TimedUiGroupWidget;

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void safeDeleteObject15(void);
TimedUiGroupMenuState sTimedUiGroupMenuState = {0};
static int sDtorLink_80498F14[3] = {0};          /* destructor-chain link of sTimedUiGroupObj */
static TimedUiGroupWidget sTimedUiGroupObj = {0};
extern unsigned char sEmptyWidgetVtable[];
extern unsigned char sTimedUiGroupVtable[];
extern StaticDtorRecord sTimedUiGroupDtorRecord; /* this unit's static-destructor record, in .sbss */
extern unsigned int sTimedUiGroupStateFlag_8055F3E0;                /* menu word written as 0x7F000000 */
extern float sTimedUiGroupPayloadFloat_80563B90;

#pragma push
#pragma scheduling 603
/* Static initializer of the global timed UI-group controller: chain this unit's
   static-destructor record, seed the five-word menu descriptor (menu id 0x7B),
   then install the base and the derived widget vtable on the controller object
   and register its destructor. */
void initTimedUiGroup(void) {
    fn_8000D838(&sTimedUiGroupDtorRecord);
    sTimedUiGroupObj.vtable = sEmptyWidgetVtable;
    sTimedUiGroupObj.unk_18 = sTimedUiGroupPayloadFloat_80563B90;
    sTimedUiGroupMenuState.unk4 = 0x7B;
    sTimedUiGroupMenuState.unk0 = 0;
    sTimedUiGroupMenuState.unk8 = 0;
    sTimedUiGroupMenuState.unkC = 0;
    sTimedUiGroupMenuState.unk10 = 0;
    sTimedUiGroupStateFlag_8055F3E0 = 0x7F000000;
    sTimedUiGroupObj.unk_14 = 0;
    sTimedUiGroupObj.vtable = sTimedUiGroupVtable;
    __register_global_object(&sTimedUiGroupObj, safeDeleteObject15, sDtorLink_80498F14);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80262EF8_0)(void) = initTimedUiGroup;
#pragma force_active reset
