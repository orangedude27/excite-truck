// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Manager list: the game's boot-time subsystem singletons register themselves
 * with registerManager (their constructors store the base vtable sNw4rEffectVTable
 * first) and drop out again in their destructors through unregisterManager;
 * lbl_8055E8E8 is the count and lbl_80438818 holds up to 16 of them.
 * initAllManagers..notifyCallbackObjects call one virtual of every manager -- init (+0xC),
 * reset (+0x10), update (+0x14) and exit (+0x18) -- and destroyAllManagers deletes
 * them all at shutdown.  The common base class keeps its virtual destructor
 * at vtable +0x8 and has no data of its own beyond the vtable pointer. */
extern int lbl_8055E8E8;
extern void *lbl_80438818[];
#define gManagerCount lbl_8055E8E8 /* number of registered boot-time managers */
#define gManagerList  lbl_80438818 /* array of registered manager objects */

/* Empty the boot-time manager list by zeroing its registered-manager count.
 * The ROM symbol reads __AXDSPInitCallback, but this list is not audio/DSP. */
void __AXDSPInitCallback_801D0CF0(void) {
    gManagerCount = 0;
}

#pragma cplusplus on
/* Free every manager registered in the boot manager list (registerManager appends,
 * up to 16 fit in lbl_80438818): walk the list back to front and delete each
 * object through its virtual destructor, then reset the count.  Run at the end
 * of the game's global shutdown (globalShutdown). */
extern "C" void destroyAllManagers(void) {
    class Manager {
    public:
        virtual ~Manager();
    };
    int managerIndex;
    Manager *managerObject;

    for (managerIndex = gManagerCount - 1; managerIndex >= 0; managerIndex--) {
        managerObject = (Manager *)gManagerList[managerIndex];
        delete managerObject;
    }
    gManagerCount = 0;
}
#pragma cplusplus off
void *__dt__Q34nw4r2ef6EffectFv_801D0D7C(void *arg0, int arg1) {
    /* Destructor for the base manager object: restore base vtable, unregister from the manager list, and optionally free. */
    extern void unregisterManager(void);
    extern void *sNw4rEffectVTable[];
    extern void *fn_80128668(void *);
    if (arg0) {
        *(void **)arg0 = sNw4rEffectVTable;
        unregisterManager();
        if (arg1 > 0) fn_80128668(arg0);
    }
    return arg0;
}

/* Register a boot-time manager: append it to the global manager list. */
/* Register a boot-time manager singleton: append it to the global manager list. */ void registerManager(void *managerObject) {
    gManagerList[gManagerCount++] = managerObject;
}

/* Drop one manager from the boot-time manager list by decrementing the global registered-manager count (paired with registerManager). */ void unregisterManager(void) {
    /* Unregister one boot-time manager: decrement the global manager count. */
    gManagerCount--;
}

#pragma cplusplus on
/* Run every registered boot-time manager's init virtual (vtable +0xC) at race start. */ extern "C" void initAllManagers(void) {
    /* Call the second virtual method on each registered object. */
    class Dummy_801D0E0C {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
    };
    int index;
    for (index = 0; index < gManagerCount; index++) {
        Dummy_801D0E0C *obj = (Dummy_801D0E0C *)gManagerList[index];
        obj->m1();
    }
}
extern "C" void exitAllManagers(void) {
    class Manager {
    public:
        virtual void d0();
        virtual void d1();
        virtual void d2();
        virtual void d3();
        virtual void d4();  /* exit, vtable slot 0x18 */
    };
    int managerIndex;

    /* Call the exit virtual on every registered boot-time manager at shutdown. */
    for (managerIndex = 0; managerIndex < gManagerCount; managerIndex++) {
        Manager *managerObject = (Manager *)gManagerList[managerIndex];
        managerObject->d4();
    }
}
#pragma cplusplus on
/* Run every registered boot-time manager's update virtual (vtable +0x14). */ extern "C" void updateAllManagers(void) {
    class Dummy_801D0ED4 {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
    };
    int i;

    /* Notifies each registered callback object in lbl_80438818 (count
     * lbl_8055E8E8) via virtual method m2. */
    for (i = 0; i < gManagerCount; i++) {
        Dummy_801D0ED4 *obj = (Dummy_801D0ED4 *)gManagerList[i];
        obj->m2();
    }
}
/* Per-frame hook from updateSoundAndEffects: run each registered manager's vtable+0x10 notify virtual. */ extern "C" void notifyCallbackObjects(void) {
    class Dummy_801D0F38 {
    public:
        virtual void m0();
        virtual void m1();
        virtual void m2();
        virtual void m3();
    };
    int i;

    /* Notifies each registered callback object in lbl_80438818 (count
     * lbl_8055E8E8) via virtual method m3. */
    for (i = 0; i < gManagerCount; i++) {
        Dummy_801D0F38 *obj = (Dummy_801D0F38 *)gManagerList[i];
        obj->m3();
    }
}
#pragma cplusplus off

