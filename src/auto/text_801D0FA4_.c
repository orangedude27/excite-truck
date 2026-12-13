// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
extern void registerManager(void *);
extern void unregisterManager(void *);
extern void fn_80128668(void *);
extern s32 gListenerRegistryCount;
extern u8 sNw4rEffectVTable[16];
extern u8 sListenerVTable[16];
extern void *gListenerRegistry[256];

#pragma scheduling 603
/* Construct an object: set initial/base vtables, register in base and secondary lists, and return it. */
/* Construct an audio listener: set its base then listener vtables, register it with the boot manager list and the listener registry, and return it. */ void *constructAudioListener(void *listener) {
    *(void **)listener = sNw4rEffectVTable;
    registerManager(listener);
    *(void **)listener = sListenerVTable;
    gListenerRegistry[gListenerRegistryCount++] = listener;
    return listener;
}

/* Deleting destructor of a registered listener object.
   Pops the object off the listener registry, re-stamps the base vtable, unregisters
   it from the manager list, and frees it when shouldDelete is positive.
   Rename blocker: the leftover, non-build unit src/game/iy_nw4r_snd.cpp still
   calls destroyAudioListener, rename_symbol fails with ninja "unknown target
   build/REXE01/src/game/iy_nw4r_snd.o", and edit_file rejects that unconfigured
   unit, so the generated name cannot be replaced.
   Read it as destroyRegisteredListener. */
#define destroyRegisteredListener destroyAudioListener
/* Destroy an audio listener: drop it from the gListenerRegistry slot, restore its
 * sNw4rEffectVTable vtable, unregister it from the manager, and free it through the
 * ring heap when shouldDelete is positive. */
void *destroyAudioListener(void *listener, s32 shouldDelete) {
    if (listener != 0) {
        s32 count = gListenerRegistryCount - 1;
        gListenerRegistryCount = count;
        gListenerRegistry[count] = 0;
        if (listener != 0) {
            *(void **)listener = sNw4rEffectVTable;
            unregisterManager(listener);
        }
        if (shouldDelete > 0) fn_80128668(listener);
    }
    return listener;
}

#pragma cplusplus on
class Listener {
public:
    virtual void onInit(void *);
    virtual void onReset(void *);
    virtual void onUpdate(void *);
    virtual void onExit(void *);
    virtual void onSlot4(void *);
    virtual void onContextStart(void *);
    virtual void onContextEnd(void *);
};

/* Notify every registered listener in the table (in registration order) via
   virtual slot +0x1C that the race/level context is starting. */
/* Notify every registered listener (in registration order) via virtual slot 0x1C that the race/level context is starting. */ extern "C" void beginListenerContexts(void *context) {
    s32 i;
    for (i = 0; i < gListenerRegistryCount; i++) {
        ((Listener *)gListenerRegistry[i])->onContextStart(context);
    }
}

/* Notify every registered listener in gListenerRegistry (in reverse registration
   order) via virtual slot +0x20 that the race/level context is being torn down. */
/* Notifies every registered listener, in reverse registration order, that the race/level context is ending (virtual slot +0x20). */ extern "C" void endListenerContext(void *context) {
    s32 index;
    for (index = gListenerRegistryCount - 1; index >= 0; index--) {
        ((Listener *)gListenerRegistry[index])->onContextEnd(context);
    }
}
#pragma cplusplus off

#pragma scheduling on
