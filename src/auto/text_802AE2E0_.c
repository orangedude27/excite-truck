// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include <types.h>

extern int getQuietValueFile(void *);
extern int valueFileObjectList[3];
typedef struct { char a[0xC]; char b[0x10]; char c[0x10]; } Lists802AE328;
extern char lbl_80349FF0[];
extern u8 valueFileListInitialized;
extern u8 valueFileListResetFlag;
#pragma push
#pragma scheduling invalid_target
#pragma opt_common_subs off
#pragma dont_inline on
/* Append the object created for the given argument to the global object list. */
void appendValueFileObject(void *arg) {
    int object = getQuietValueFile(arg);
    if (object) {
        int *items = (int *)valueFileObjectList[0];
        int index = valueFileObjectList[1]++;
        items[index] = object;
    }
}

#pragma push
#pragma optimization_level 1
void initValueFileObjectList(void) {
    typedef struct { char a[0xC]; char b[0x10]; char c[0x10]; } Lists;
    Lists *lists = (Lists *)lbl_80349FF0;
    appendValueFileObject(lists->a);
    appendValueFileObject(lists->b);
    appendValueFileObject(lists->c);
    valueFileListInitialized = 1;
}

#pragma push
#pragma optimization_level 4
void fn_802AE374(void) {
    /* Reset the global object list on subsystem startup: mark it uninitialized,
     * raise its reset flag and clear the recorded entry count. */
    valueFileListInitialized = 0;
    valueFileListResetFlag = 1;
    valueFileObjectList[1] = 0;
}
#pragma opt_common_subs reset
/* Release every value-file object tracked in valueFileObjectList, then empty the list and clear the initialized/reset flags. */ void releaseTrackedValueFiles(void) {
    /* Release every object tracked in the global list (releaseValueFile drops one
       reference each), then empty the list and clear the initialized/reset flags. */
    int byteOffset = 0;
    int index = 0;
    while (index < valueFileObjectList[1]) {
        releaseValueFile((void *)(*(int *)((char *)valueFileObjectList[0] + byteOffset)));
        byteOffset += 4;
        index += 1;
    }
    valueFileObjectList[1] = 0;
    valueFileListInitialized = 0;
    valueFileListResetFlag = 0;
}
#pragma push
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" u8 valueFileListInitialized;
extern "C" int valueFileObjectList[3];
extern "C" void initValueFileObjectList(void);
#pragma scheduling invalid_target
#pragma opt_common_subs off
#pragma dont_inline on
extern "C" int findParamObject(void *query) {
    /* Dispatch over the parsed value-file objects (trkefx.val, sh_trkefx.val,
     * race.res/efx.val): lazily parse them on first use, then return the first
     * object whose Accepts(query) passes, calling its Handle(query); 0 if none. */
    class Handler {
    public:
        virtual int Handle(void *query);
        virtual void Reserved();
        virtual int Accepts(void *query);
    };
    register int offset;
    register int index;
    Handler *handler;

    if (valueFileListInitialized == 0)
        initValueFileObjectList();
    index = 0;
    offset = 0;
    while (index < valueFileObjectList[1]) {
        handler = *(Handler * volatile *)((char *)valueFileObjectList[0] + offset);
        if (handler->Accepts(query)) {
            handler = ((Handler **)valueFileObjectList[0])[index];
            return handler->Handle(query);
        }
        offset += 4;
        index++;
    }
    return 0;
}
#pragma use_lmw_stmw on
#pragma cplusplus reset
#pragma pop
extern u8 valueFileListInitialized;
extern u8 valueFileListResetFlag;
extern void initValueFileObjectList(void);
#pragma scheduling invalid_target
/* Return the entry at the given index from the global object list, initializing the list on first use. */
s32 getSceneObjectByIndex(s32 index) {
#define objectListInitialized valueFileListInitialized
#define objectList valueFileObjectList
#define InitObjectList initValueFileObjectList
    if ((s32)objectListInitialized == 0)
        InitObjectList();
    if (index >= 0) {
        s32 count = objectList[1];
        if (index < count)
            return ((s32 *)objectList[0])[index];
    }
    return 0;
#undef objectListInitialized
#undef objectList
#undef InitObjectList
}
#pragma scheduling on
