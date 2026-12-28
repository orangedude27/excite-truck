// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

typedef unsigned int u32;
extern void fn_8000D838(void *);
extern int __register_global_object(void *, void *, void *);
extern unsigned char sBonusListenerDtorRecord, bonusListenerList[16], sBonusListenerDtorLink[];
extern void destroyBonusListenerList(void);
extern int sBonusListenerSentinel;
#pragma scheduling invalid_target
// Global constructor for callback/list object bonusListenerList: initializes sBonusListenerDtorRecord,
// sets sentinel sBonusListenerSentinel, sets up inline storage {data,count,capacity}, and registers
// destructor destroyBonusListenerList via __register_global_object.
/* Global ctor: links a static dtor record, stamps sentinel 0x7F000000, sets bonusListenerList to {inline items,count=0,capacity=8} and registers its destructor */ void initializeBonusListenerList(void) {
    fn_8000D838(&sBonusListenerDtorRecord);
    sBonusListenerSentinel = 0x7F000000;
    *(void **)&bonusListenerList = (char *)&bonusListenerList + 12;
    *(int *)((char *)&bonusListenerList + 8) = 8;
    *(int *)((char *)&bonusListenerList + 4) = 0;
    __register_global_object(&bonusListenerList, &destroyBonusListenerList, &sBonusListenerDtorLink);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8015EB98_0)(void) = initializeBonusListenerList;
#pragma force_active reset
