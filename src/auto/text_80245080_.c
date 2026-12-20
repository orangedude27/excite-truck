// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef signed long s32;
typedef unsigned char u8;

/* Vtable of the active save interface: the callback at +0xC accepts an object for saving. */
typedef struct SaveInterfaceVTable {
    u8 pad[0xC];
    s32 (*acceptObject)(s32);
} SaveInterfaceVTable;

/* Active save/dialog interface: vtable at +0x20, occupied-slot count at +0x24. */
typedef struct SaveInterface {
    u8 pad[0x20];
    SaveInterfaceVTable* vtable;
    s32 slotCount;
} SaveInterface;

extern volatile SaveInterface* gSaveInterface;
extern s32 sNandSaveInterfaceObj[];
#define gActiveSaveInterface gSaveInterface
#define gNandSaveInterfaceObj sNandSaveInterfaceObj
#ifndef NULL
#define NULL ((void*)0)
#endif

s32 setActiveSaveInterface(s32);
void clearUiAnimeDirectionFlag(void);
#define setNandSaveInterface setActiveSaveInterface
#define refreshSaveInterface clearUiAnimeDirectionFlag

#pragma optimization_level 1
s32 saveInterfaceAcceptsObject(s32 objectIndex) {
    /* Ask the active save interface, via its vtable callback, about this object;
       return 1 only if the callback reports 1. */
    void *vtable;
    s32 (*acceptCb)();
    s32 ok;
    ok = 0;
    vtable = *(void **)((char *)gActiveSaveInterface + 0x20);
    acceptCb = *(s32 (**)())((char *)vtable + 0xC);
    if (acceptCb != 0 && ((s32 (*)(s32))acceptCb)(objectIndex) == 1) ok = 1;
    return ok;
}
#pragma scheduling off
/* Refresh the save interface, then return 1 if its slot count is past 7 (full); otherwise increment the count and return 0. */
s32 allocateSaveSlot(s32 status) {
    s32 slotCount;
    s32 iface;
#pragma unused(status)
    refreshSaveInterface();
    iface = (s32)gActiveSaveInterface;
    slotCount = ((SaveInterface *)iface)->slotCount;
    if (slotCount > 7) {
        return 1;
    }
    ((SaveInterface *)iface)->slotCount = slotCount + 1;
    return 0;
}
void installNandSaveInterface(void) {
    /* Install the NAND-save interface object as the active save interface. */
    setActiveSaveInterface((s32)&sNandSaveInterfaceObj);
}

void shutdownNandSaveInterface(void) {
    /* Uninstall the active save interface (NULL clears it). */
    setActiveSaveInterface(0);
}
