// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern int gValueFileDtorNode;
extern int valueFileObjectList[3];
extern int gValueFileModuleName[];
extern void *destroyValueFileObjectList(void *, int);
#pragma scheduling invalid_target
/* Initialize and register this translation unit's global object-list record. */
void registerValueFileObjectList(void) {
    fn_8000D838(&gValueFileDtorNode);
    valueFileObjectList[0] = (int)((char *)valueFileObjectList + 12);
    valueFileObjectList[2] = 4;
    valueFileObjectList[1] = 0;
    __register_global_object((void *)valueFileObjectList, (void *)destroyValueFileObjectList, (void *)&gValueFileModuleName[0]);
}
#pragma scheduling on

#pragma force_active on
__declspec(section ".ctors") void (* const _ctor_fn_802AE530_0)(void) = registerValueFileObjectList;
#pragma force_active reset
