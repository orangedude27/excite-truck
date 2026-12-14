// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern int gValueFileDtorNode;
extern int valueFileObjectList[3];
extern int gValueFileAtexitSlot[];
extern void *destroyValueFileObjectList(void *, int);
#pragma scheduling invalid_target
/* Constructor: register this unit's static-destructor node, set up the valueFileObjectList
 * header (items pointer past the header, count 0, capacity 4), and register the list with
 * the global-destructor system under destroyValueFileObjectList. */
/* Constructor: register this unit's static-destructor node, set up the valueFileObjectList header (items past the header, count 0, capacity 4), and register the list with the global-destructor system under destroyValueFileObjectList. */ /* Constructor of the global valueFileObjectList: registers this unit's static-destructor node, points the list past its header with count 0 and capacity 4, and chains destroyValueFileObjectList onto the runtime's global-object list. */ void registerValueFileObjectList(void) {
    fn_8000D838(&gValueFileDtorNode);
    valueFileObjectList[0] = (int)((char *)valueFileObjectList + 12);
    valueFileObjectList[2] = 4;
    valueFileObjectList[1] = 0;
    __register_global_object((void *)valueFileObjectList, (void *)destroyValueFileObjectList, (void *)&gValueFileAtexitSlot[0]);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_registerValueFileObjectList)(void) = registerValueFileObjectList;
#pragma force_active reset
