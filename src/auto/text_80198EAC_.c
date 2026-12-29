// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void __dt__Q36PSGame10SoundTable11CategoryMgrFv(void);
extern unsigned char gCategoryMgrDtorLink[];
extern unsigned char gCategoryMgr[];
extern unsigned char sCategoryMgrDtorRecord;
extern int sSoundTableSentinelA;
extern int sSoundTableSentinelB;
extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void __dt__Q36PSGame10SoundTable11CategoryMgrFv(void);
extern unsigned char gCategoryMgrDtorLink[];
extern unsigned char gCategoryMgr[];
extern unsigned char sCategoryMgrDtorRecord;
extern int sSoundTableSentinelA;
extern int sSoundTableSentinelB;

#pragma scheduling invalid_target
/* Global constructor for PSGame::SoundTable::CategoryMgr: registers a static
 * destructor node, seeds two sound-table sentinels (0xFFFF0000), sets the
 * singleton's storage pointer (self+0x10), capacity (0x80) and zeroed counts,
 * then chains its destructor on the global destructor chain. */
void constructCategoryMgr(void) {
    fn_8000D838(&sCategoryMgrDtorRecord);
    sSoundTableSentinelA = 0xFFFF0000;
    sSoundTableSentinelB = 0xFFFF0000;
    *(int *)(gCategoryMgr + 4) = 0x80;
    *(void **)gCategoryMgr = gCategoryMgr + 0x10;
    *(int *)(gCategoryMgr + 8) = 0;
    *(int *)(gCategoryMgr + 0xC) = 0;
    __register_global_object(gCategoryMgr, __dt__Q36PSGame10SoundTable11CategoryMgrFv, gCategoryMgrDtorLink);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_80198EAC_0)(void) = constructCategoryMgr;
#pragma force_active reset
