// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern char treeShadowListCommitted;
__declspec(section ".data") extern unsigned int lbl_8034B008;
extern void *treeShadowNodeList;
extern int fn_80128668(void *);
extern int createTreeShadowListPool(int);
/* Insert a new node at the head of the treeShadowNodeList list: install the
   lbl_8034B008 vtable at +4, point next at the old head, then publish it
   as the new head. */
void fn_802C2914(void *node) {
    *(void **)((char *)node + 4) = &lbl_8034B008;
    *(void **)node = treeShadowNodeList;
    treeShadowNodeList = node;
}

/* Unlink `node` from the treeShadowNodeList list if present, optionally free it,
   and return the original pointer. */
/* Unlink `node` from the treeShadowNodeList list if present, free it when shouldFree > 0, and return it (destructor unlink/free helper). */ int unlinkAndFreeNode(void *node, int deleteFlag) {
    void *current;
    void **linkPtr;
    if (node != 0) {
        linkPtr = (void **)&treeShadowNodeList;
        while ((current = *linkPtr) != 0) {
            if (current == node) { *linkPtr = *(void **)current; break; }
            linkPtr = (void **)current;
        }
        if (deleteFlag > 0) fn_80128668(node);
    }
    return (int)node;
}

#pragma cplusplus on
/* Sum calc() over the treeShadowNodeList node list, commit via createTreeShadowListPool,
   run finish() on each, then mark done. */
extern "C" void finalizeListNodePool(void) {
    /* Sum calc() over the tree-shadow node list, allocate a pool that big,
       run finish() on each node, then mark the list committed. */
    struct ListLink {
        ListLink *next;
    };
    class ListNode : public ListLink {
    public:
        virtual int calc() = 0;
        virtual void finish() = 0;
    };
    int poolEntryTotal = 0;
    {
        ListNode *listNode;
        for (listNode = (ListNode *)treeShadowNodeList; listNode != 0; listNode = (ListNode *)listNode->next)
            poolEntryTotal += listNode->calc();
    }
    createTreeShadowListPool(poolEntryTotal);
    {
        ListNode *listNode;
        for (listNode = (ListNode *)treeShadowNodeList; listNode != 0; listNode = (ListNode *)listNode->next)
            listNode->finish();
    }
    treeShadowListCommitted = 1;
}
#pragma cplusplus off
/* Clear the commit-done flag (part of the UI shutdown reset in runUIFallbackCleanup). */
void resetTreeShadowListCommitFlag(void) {
#define sCommitDone treeShadowListCommitted
    sCommitDone = 0;
#undef sCommitDone
}
