// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Inline pointer-array record registered as a global object: {items, count, capacity}. */
typedef struct PointerArray {
    void *items;   /* points at the first slot, just past this header */
    int count;     /* slots in use */
    int capacity;  /* slots available */
} PointerArray;

extern void fn_8000D838(void *);
extern void __register_global_object(void *, void *, void *);
extern void destroyGlobalObject(void);
unsigned int gObjectListBlock[5] = {0};
static unsigned int sPad_804422EC[9] = {0};
static float gValuePair[34] = {0};
static unsigned int gDtorLink[3] = {0};
static unsigned int gObjectListArray[3 + 0x40] = {0};
extern int gStaticDtorNode;
extern int lbl_8055E950;
extern float f32Minus999;
extern float f32Zero;
#pragma push
#pragma scheduling 603
/* Seeds the object-list module: static destructor node, header words, the {-999, 0} value pair and an empty 64-slot pointer array, then registers the array's global destructor. */
/* Seeds the object-list module: static destructor node, header words, the {-999, 0} value pair and an empty 64-slot pointer array, then registers the array's global destructor. */ void initObjectListGlobals(void)
{
    fn_8000D838(&gStaticDtorNode);
    gObjectListBlock[0] = 0;
    gObjectListBlock[1] = 0x7B;
    gObjectListBlock[2] = 0;
    gObjectListBlock[3] = 0;
    gObjectListBlock[4] = 0;
    lbl_8055E950 = 0x7F000000;
    gValuePair[0] = f32Minus999;
    gValuePair[1] = f32Zero;
    gObjectListArray[0] = (unsigned int)&gObjectListArray[3];
    gObjectListArray[2] = 0x40;
    gObjectListArray[1] = 0;
    __register_global_object(gObjectListArray, destroyGlobalObject, gDtorLink);
}
#pragma pop
