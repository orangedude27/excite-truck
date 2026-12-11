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
int removeFromList(void *node, int shouldFree) {
    void *cur;
    void **link;
    if (node != 0) {
        link = (void **)&treeShadowNodeList;
        while ((cur = *link) != 0) {
            if (cur == node) { *link = *(void **)cur; break; }
            link = (void **)cur;
        }
        if (shouldFree > 0) fn_80128668(node);
    }
    return (int)node;
}

#pragma cplusplus on
/* Sum calc() over the treeShadowNodeList node list, commit via createTreeShadowListPool,
   run finish() on each, then mark done. */
extern "C" void finalizeListNodePool(void) {
    struct Prefix {
        Prefix *next;
    };
    class Node : public Prefix {
    public:
        virtual int calc() = 0;
        virtual void finish() = 0;
    };
    int sum = 0;
    {
        Node *node;
        for (node = (Node *)treeShadowNodeList; node != 0; node = (Node *)node->next)
            sum += node->calc();
    }
    createTreeShadowListPool(sum);
    {
        Node *node;
        for (node = (Node *)treeShadowNodeList; node != 0; node = (Node *)node->next)
            node->finish();
    }
    treeShadowListCommitted = 1;
}
#pragma cplusplus off
/* Clear the commit-done flag (part of the UI shutdown reset in fn_802AE9D0). */
void fn_802C2A34(void) {
#define sCommitDone treeShadowListCommitted
    sCommitDone = 0;
#undef sCommitDone
}
