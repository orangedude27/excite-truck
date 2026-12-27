// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

struct InlineBufferObject_80265C5C {
    unsigned char *data;
    int length;
    int capacity;
    unsigned char inlineBuffer[200];
};

int uiFlowFooter[5] = {0};
static int sDtorLink_80498F6C[3] = {0};
static struct InlineBufferObject_80265C5C sGlobalObj_80498F78 = {0};
extern int lbl_8055F438;
extern int lbl_8055F440;
extern void fn_8000D838(void *);
extern void *cleanupGlobalObject(void *, int);
extern void __register_global_object(void *, void *, void *);

#pragma push
#pragma scheduling 603
#pragma opt_propagation off
void fn_80265C5C(void) {
    unsigned char *tmp;
    fn_8000D838(&lbl_8055F438);
    do {
    uiFlowFooter[0] = 0;
    uiFlowFooter[2] = 0;
    lbl_8055F440 = 0x7F000000;
    uiFlowFooter[1] = 0x7B;
    uiFlowFooter[3] = 0;
    uiFlowFooter[4] = 0;
    tmp = sGlobalObj_80498F78.inlineBuffer;
    sGlobalObj_80498F78.data = tmp;
    sGlobalObj_80498F78.capacity = 0x32;
    sGlobalObj_80498F78.length = 0;
    } while (0);
    __register_global_object(&sGlobalObj_80498F78, cleanupGlobalObject, sDtorLink_80498F6C);
}
#pragma pop
