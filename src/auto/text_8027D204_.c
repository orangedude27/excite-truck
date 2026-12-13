// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern int fn_8002F53C(void *, void *, void *, int, int);
extern unsigned char sEventPathGroupDtorRecord;
extern char gEventPathGroups[];
extern char sEventPathGroupArrayDtorRecord[];
extern void *constructPlayerGroup(void *);
extern void *destroyPlayerGroup(void *, int);
extern void destroyEventPathGroups(void);
#pragma push
#pragma scheduling invalid_target
/* File-static initializer (run from .ctors): queue this unit's static-destructor
 * record, construct the 4 player blocks of gEventPathGroups (0x3B10 bytes each)
 * with constructPlayerGroup, and register destroyEventPathGroups so the array is
 * destroyed at shutdown. */
void initEventPathGroupStatics(void) {
    fn_8000D838(&sEventPathGroupDtorRecord);
    fn_8002F53C(gEventPathGroups, constructPlayerGroup, destroyPlayerGroup, 0x3B10, 4);
    __register_global_object(0, destroyEventPathGroups, sEventPathGroupArrayDtorRecord);
}
#pragma pop

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_8027D204_0)(void) = initEventPathGroupStatics;
#pragma force_active reset
