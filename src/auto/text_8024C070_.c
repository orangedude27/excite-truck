// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int fn_80128668(void);
extern int LoadBoolOptionValue(int, const char *, unsigned char *);
extern int setBoolOption(int, const char *, unsigned char);
extern int runDescriptorUiFlow(int *, int, int, int, int, int, int, int);
extern int uiAnimeScriptGetSetValue;
extern int lbl_802FA520[];
extern int sModuleStaticBlock[];
extern int lbl_80563920, lbl_80563924, lbl_80563928, lbl_8056392C;
extern const char lbl_8055C010, dbgEmptyLabel, sEmptyItemLabel;
extern char lbl_80343ECC[];
typedef struct {
    unsigned char flag;
    unsigned char pad0[3];
    int value;
    int settings[4];
    int config[5];
    struct {
        unsigned char enabled;
        unsigned char pad0[3];
        int sentinel;
        unsigned char secondary;
        unsigned char pad1[3];
        const char *name;
        volatile int selected;
        int *current;
        int *options;
        int count;
        int *value;
    } object;
    int args[20];
} Fn8024C070Frame;

/* Circular element queue used by the menu list code: +0x10 current index, +0x14 element
 * buffer, +0x1c element count, +0x20 where the selected element is copied out. */
typedef struct {
    char pad0[0x10];
    int idx;
    int *buf;
    int pad1;
    int cnt;
    int *out;
} CircularQueue;

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
void fn_8024C070(void) {
    Fn8024C070Frame frame;
    int value;
    int result;

    frame.flag = 0;
    LoadBoolOptionValue(5, &lbl_8055C010, &frame.flag);
    value = frame.flag != 0;
    frame.value = value;
    frame.settings[0] = lbl_80563928;
    frame.settings[2] = lbl_80563920;
    frame.settings[3] = lbl_80563924;
    frame.settings[1] = lbl_8056392C;

    frame.object.enabled = 0;
    frame.object.sentinel = -1;
    frame.object.secondary = 0;
    frame.object.name = lbl_80343ECC;
    frame.object.selected = 0;
    frame.object.current = &frame.settings[2];
    frame.object.options = &frame.settings[0];
    frame.object.count = 2;
    frame.object.value = &frame.value;
    if (value == lbl_80563920)
        frame.object.selected = 0;
    if (value == frame.settings[3])
        frame.object.selected = 1;

    frame.args[0] = (int)&lbl_8055C010;
    frame.args[1] = 0x10;
    frame.args[2] = 0;
    frame.args[3] = (int)&frame.object;
    frame.args[4] = 0;
    frame.args[5] = (int)&dbgEmptyLabel;
    frame.args[6] = 8;
    frame.args[7] = (int)&uiAnimeScriptGetSetValue;
    frame.args[8] = 2;
    frame.args[9] = 0;
    frame.args[10] = (int)&sEmptyItemLabel;
    frame.args[11] = 6;
    frame.args[12] = 0;
    frame.args[13] = -2;
    frame.args[14] = 0x1B;
    frame.args[15] = sModuleStaticBlock[0];
    frame.args[16] = sModuleStaticBlock[1];
    frame.args[17] = sModuleStaticBlock[2];
    frame.args[18] = sModuleStaticBlock[3];
    frame.args[19] = sModuleStaticBlock[4];

    frame.config[0] = lbl_802FA520[0];
    frame.config[1] = (int)frame.args;
    frame.config[2] = lbl_802FA520[2];
    frame.config[3] = lbl_802FA520[3];
    frame.config[4] = lbl_802FA520[4];
    ((int (*)(int *, int, int, int))runDescriptorUiFlow)(frame.config, -999, -999, 1);
    result = !(frame.value - 1);
    frame.flag = result;
    setBoolOption(5, &lbl_8055C010, result);
}
#pragma scheduling on
#pragma use_lmw_stmw on
/* Deleting-destructor helper: free the object with the ring allocator when deleting, then return it. */ int safeDeleteObject8(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668();
    }
    return object;
}

/* Step a ring buffer's index back one slot (wrapping to the last element), then
   copy that element into the queue's output slot. */
/* Step a circular queue's index back one slot (wrapping to the last element) and copy that element into the queue's output slot. */ void stepQueueBackward(CircularQueue *queue) {
    int previousIndex = (queue->cnt + queue->idx - 1) % queue->cnt;
    queue->idx = previousIndex;
    *queue->out = queue->buf[previousIndex];
}

/* Step a ring buffer's index forward one slot (wrapping at cnt), then copy that
   element into the queue's output slot. */
/* Advance a circular queue's index one slot (wrapping at cnt), then copy that element into the queue's output slot. */ void stepQueueForward(CircularQueue *queue) {
    int nextIndex = (queue->idx + 1) % queue->cnt;
    queue->idx = nextIndex;
    *queue->out = queue->buf[nextIndex];
}

/* Looks up table[index]: +0x10 holds the index and +0x18 the int table pointer. */
int fn_8024C2F8(void *entry) {
    return (*(int **)((char *)entry + 0x18))[*(int *)((char *)entry + 0x10)];
}

/* Looks up a queue's current element: +0x10 holds the index and +0x14 the int buffer pointer. */
int fn_8024C30C(void *queue) {
    return (*(int **)((char *)queue + 0x14))[*(int *)((char *)queue + 0x10)];
}

