// stackalloc — stack allocator (StackAlloc::buf, BoneHandleAlloc).
// Recovered TU window 0x802D9C5C..0x802DAC70+thunk (see docs/attribution_analysis.md).
// Static-init thunk fn_802DAC70 (+ .ctors slot 0x802ED5D0) remains in
// auto/text_802DAC70_.c pending a promotion pass.
extern void *boneHandleAlloc;
extern void *operatorNew(int, void *);
extern int operatorNewArray(int, void *);
extern void StackAlloc_copyVec3(int, void *, int);
extern void StackAlloc_copyMtx(int, void *, int);
extern char boneHandleAllocName[];
extern char stackAllocBufName[];
__declspec(section ".sdata") extern char bonemgrName[];
extern float floatOne;
extern float floatZero;
extern float gBoneMatrixTable[];
extern float gBoneTailMatrix[];
extern char lbl_80346798[];
extern void Abend_Panic(char *, ...);
extern int memcpy(void *, const void *, unsigned int);
extern char lbl_80346798[];
extern void Abend_Panic(char *, ...);
extern int memcpy(void *, const void *, unsigned int);
extern float lbl_80565038;
extern float lbl_8056503C;
extern void *fn_802DA704(int, void *, int);
extern void fn_802DAA18(void *);

// One StackAlloc instance, "BoneHandleAlloc" (boneHandleAlloc), over a 0x19000
// byte arena named "StackAlloc::buf".  It bump-allocates records that queue a
// write into one of the shared bone tables; fn_802DAA18 applies the current
// record through the copy callback selected by its elemType.
struct StackAlloc {
    /* 0x00 */ void *vtable;    // StackAlloc_vtable, destructor at +8
    /* 0x04 */ unsigned char *buffer; // arena base
    /* 0x08 */ void *name;      // "BoneHandleAlloc"
    /* 0x0C */ int capacity;    // arena size
    /* 0x10 */ int used;        // bytes of the arena taken so far
    /* 0x14 */ void *copyVec3;  // StackAlloc_copyVec3: write 12-byte elements
    /* 0x18 */ void *copyMtx;   // StackAlloc_copyMtx: write 0x30-byte 3x4 matrices
    /* 0x1C */ void *copyInt;   // StackAlloc_copyInt: write 4-byte elements
    /* 0x20 */ void *current;   // record being applied, -1 when none
    /* 0x24 */ unsigned char status;
    /* 0x25 */ unsigned char initialized;
};

// A queued write, as handed out by the allocators below.  The arena block
// around it is [u32 1][this record, alignedSize bytes][u32 alignedSize].
struct StackAllocRecord {
    /* 0x00 */ int kind;        // 7 for the records queued here
    /* 0x04 */ int index;       // first element to write in the table
    /* 0x08 */ int count;       // number of elements in data[]
    /* 0x0C */ int elemType;    // 0 = Vec3 (copyVec3), 1 = matrix (copyMtx)
    /* 0x10 */ unsigned char status; // StackAlloc::status to restore
    /* 0x11 */ unsigned char pad_11[3];
    /* 0x14 */ void *next;      // companion 4-byte write {index, count, data}, or 0
    /* 0x18 */ unsigned char data[0x3C0];
};

#pragma scheduling off
extern void fn_80128668(void *);
extern void fn_80128670(int);
extern char StackAlloc_vtable[];
#pragma scheduling on
#pragma opt_propagation off
void StackAlloc_copyVec3(int arg0, void *arg1, int arg2)
{
  int __repair_literal;
  extern float lbl_804DB068[];
  float *var_r3;
  float *var_r4;
  float temp_r0_2;
  float temp_r1;
  float temp_r0;
  int var_r9 = 0;
  int temp_r7;
  int temp_r7_2;
  int var_ctr_2;
  int var_r8;
  unsigned int var_ctr;
  float *var_r6;
  float *var_r7;
  if (arg2 > 0)
  {
    temp_r7 = arg2 - 8;
    if (arg2 > 8)
    {
      var_r8 = 0;
      if ((arg2 >= 0) && (arg2 <= 0x7FFFFFFE))
      {
        var_r8 = 1;
      }
      if (var_r8 != 0)
      {
        var_ctr = (((unsigned int) (temp_r7 + 7)) >> 2) >> 1;
        var_r7 = (float *) arg1;
        var_r6 = &lbl_804DB068[arg0 * 3];
        __repair_literal = 0;
        if (temp_r7 > __repair_literal)
        {
          do
          {
            var_r9 += 8;
            var_r6[0 & 0xFFFFFFFFFFFFFFFFu] = var_r7[0];
            var_r6[1] = var_r7[1];
            var_r6[2] = var_r7[2];
            var_r6[3] = var_r7[3];
            var_r6[4] = var_r7[4];
            var_r6[5] = var_r7[5];
            var_r6[6] = var_r7[6];
            var_r6[7] = var_r7[7];
            var_r6[8] = var_r7[8];
            var_r6[9] = var_r7[9];
            var_r6[10] = var_r7[10];
            var_r6[11] = var_r7[11];
            var_r6[12] = var_r7[12];
            var_r6[13] = var_r7[13];
            var_r6[14] = var_r7[14];
            var_r6[15] = var_r7[15];
            var_r6[16] = var_r7[16];
            var_r6[17] = var_r7[17];
            var_r6[18] = var_r7[18];
            var_r6[19] = var_r7[19];
            var_r6[20] = var_r7[20];
            var_r6[21] = var_r7[21];
            var_r6[22] = var_r7[22];
            var_r6[23] = var_r7[23];
            var_r7 += 24;
            var_r6 += 24;
            var_ctr -= 1;
          }
          while (var_ctr != 0);
        }
      }
    }
    temp_r7_2 = var_r9 * 12;
    var_ctr_2 = arg2 - var_r9;
    var_r4 = (float *) (((char *) arg1) + temp_r7_2);
    var_r3 = (float *) ((((char *) lbl_804DB068) + temp_r7_2) + (((short) arg0) * 12));
    if (var_r9 <= (arg2 - 1))
    {
      do
      {
        temp_r0_2 = var_r4[0];
        temp_r1 = var_r4[1];
        var_r3[0] = temp_r0_2;
        temp_r0 = var_r4[2];
        var_r4 += 3;
        var_r3[1] = temp_r1;
        var_r3[2] = temp_r0;
        var_r3 += 3;
        var_ctr_2 -= 1;
      }
      while (var_ctr_2 != 0);
    }
  }
}

#pragma opt_propagation off
void StackAlloc_copyMtx(int arg0, void *arg1, int arg2) {
    unsigned int *src, *dest;
    int i = 0, n, ctr, safe;
    unsigned int t0, t1;
    if (arg2 > 0) {
        n = arg2 - 8;
        if (arg2 > 8) {
            safe = 0;
            if ((arg2 >= 0) && (arg2 <= 0x7ffffffe)) safe = 1;
            if (safe) {
                src = (unsigned int *)arg1;
                dest = (unsigned int *)((char *)gBoneMatrixTable + arg0 * 0x30);
                while (i < n) {
                t0 = src[0];
                t1 = src[1];
                dest[0] = t0;
                t0 = src[2];
                dest[1] = t1;
                t1 = src[3];
                dest[2] = t0;
                t0 = src[4];
                dest[3] = t1;
                t1 = src[5];
                dest[4] = t0;
                t0 = src[6];
                dest[5] = t1;
                t1 = src[7];
                dest[6] = t0;
                t0 = src[8];
                dest[7] = t1;
                t1 = src[9];
                dest[8] = t0;
                t0 = src[10];
                dest[9] = t1;
                t1 = src[11];
                dest[10] = t0;
                t0 = src[12];
                dest[11] = t1;
                t1 = src[13];
                dest[12] = t0;
                t0 = src[14];
                dest[13] = t1;
                t1 = src[15];
                dest[14] = t0;
                t0 = src[16];
                dest[15] = t1;
                t1 = src[17];
                dest[16] = t0;
                t0 = src[18];
                dest[17] = t1;
                t1 = src[19];
                dest[18] = t0;
                t0 = src[20];
                dest[19] = t1;
                t1 = src[21];
                dest[20] = t0;
                t0 = src[22];
                dest[21] = t1;
                t1 = src[23];
                dest[22] = t0;
                t0 = src[24];
                dest[23] = t1;
                t1 = src[25];
                dest[24] = t0;
                t0 = src[26];
                dest[25] = t1;
                t1 = src[27];
                dest[26] = t0;
                t0 = src[28];
                dest[27] = t1;
                t1 = src[29];
                dest[28] = t0;
                t0 = src[30];
                dest[29] = t1;
                t1 = src[31];
                dest[30] = t0;
                t0 = src[32];
                dest[31] = t1;
                t1 = src[33];
                dest[32] = t0;
                t0 = src[34];
                dest[33] = t1;
                t1 = src[35];
                dest[34] = t0;
                t0 = src[36];
                dest[35] = t1;
                t1 = src[37];
                dest[36] = t0;
                t0 = src[38];
                dest[37] = t1;
                t1 = src[39];
                dest[38] = t0;
                t0 = src[40];
                dest[39] = t1;
                t1 = src[41];
                dest[40] = t0;
                t0 = src[42];
                dest[41] = t1;
                t1 = src[43];
                dest[42] = t0;
                t0 = src[44];
                dest[43] = t1;
                t1 = src[45];
                dest[44] = t0;
                t0 = src[46];
                dest[45] = t1;
                t1 = src[47];
                dest[46] = t0;
                t0 = src[48];
                dest[47] = t1;
                t1 = src[49];
                dest[48] = t0;
                t0 = src[50];
                dest[49] = t1;
                t1 = src[51];
                dest[50] = t0;
                t0 = src[52];
                dest[51] = t1;
                t1 = src[53];
                dest[52] = t0;
                t0 = src[54];
                dest[53] = t1;
                t1 = src[55];
                dest[54] = t0;
                t0 = src[56];
                dest[55] = t1;
                t1 = src[57];
                dest[56] = t0;
                t0 = src[58];
                dest[57] = t1;
                t1 = src[59];
                dest[58] = t0;
                t0 = src[60];
                dest[59] = t1;
                t1 = src[61];
                dest[60] = t0;
                t0 = src[62];
                dest[61] = t1;
                t1 = src[63];
                dest[62] = t0;
                t0 = src[64];
                dest[63] = t1;
                t1 = src[65];
                dest[64] = t0;
                t0 = src[66];
                dest[65] = t1;
                t1 = src[67];
                dest[66] = t0;
                t0 = src[68];
                dest[67] = t1;
                t1 = src[69];
                dest[68] = t0;
                t0 = src[70];
                dest[69] = t1;
                t1 = src[71];
                dest[70] = t0;
                t0 = src[72];
                dest[71] = t1;
                t1 = src[73];
                dest[72] = t0;
                t0 = src[74];
                dest[73] = t1;
                t1 = src[75];
                dest[74] = t0;
                t0 = src[76];
                dest[75] = t1;
                t1 = src[77];
                dest[76] = t0;
                t0 = src[78];
                dest[77] = t1;
                t1 = src[79];
                dest[78] = t0;
                t0 = src[80];
                dest[79] = t1;
                t1 = src[81];
                dest[80] = t0;
                t0 = src[82];
                dest[81] = t1;
                t1 = src[83];
                dest[82] = t0;
                t0 = src[84];
                dest[83] = t1;
                t1 = src[85];
                dest[84] = t0;
                t0 = src[86];
                dest[85] = t1;
                t1 = src[87];
                dest[86] = t0;
                t0 = src[88];
                dest[87] = t1;
                t1 = src[89];
                dest[88] = t0;
                t0 = src[90];
                dest[89] = t1;
                t1 = src[91];
                dest[90] = t0;
                t0 = src[92];
                dest[91] = t1;
                t1 = src[93];
                dest[92] = t0;
                t0 = src[94];
                dest[93] = t1;
                t1 = src[95];
                dest[94] = t0;
                dest[95] = t1;
                    i += 8;
                    src += 96;
                    dest += 96;
                }
            }
        }
        ctr = arg2 - i;
        src = (unsigned int *)((char *)arg1 + i * 0x30);
        dest = (unsigned int *)((char *)gBoneMatrixTable + i * 0x30 + arg0 * 0x30);
        if (i < arg2) do {
            t0 = src[0];
            t1 = src[1];
            dest[0] = t0;
            t0 = src[2];
            dest[1] = t1;
            t1 = src[3];
            dest[2] = t0;
            t0 = src[4];
            dest[3] = t1;
            t1 = src[5];
            dest[4] = t0;
            t0 = src[6];
            dest[5] = t1;
            t1 = src[7];
            dest[6] = t0;
            t0 = src[8];
            dest[7] = t1;
            t1 = src[9];
            dest[8] = t0;
            t0 = src[10];
            dest[9] = t1;
            t1 = src[11];
            dest[10] = t0;
            dest[11] = t1;
            src += 12; dest += 12;
            ctr -= 1;
        } while (ctr != 0);
    }
}
void StackAlloc_copyInt(int arg0, void *arg1, int arg2) {
    extern int lbl_804DB458[];
    extern signed char lbl_8055FE58;
    int *var_r3;
    int *var_r4;
    int temp_r0;
    int temp_r0_2;
    int temp_r6;
    int temp_r7;
    int temp_r7_2;
    int var_ctr_2;
    int var_r8;
    int var_r9 = 0;
    unsigned int var_ctr;
    int *var_r7;
    int *var_r8_2;

    if (arg2 > 0) {
        temp_r7 = arg2 - 8;
        if (arg2 > 8) {
            var_r8 = 0;
            if (arg2 >= 0 && arg2 <= 0x7FFFFFFE)
                var_r8 = 1;
            if (var_r8 != 0) {
                var_ctr = (unsigned int)(temp_r7 + 7) >> 3;
                var_r7 = (int *)arg1;
                var_r8_2 = &lbl_804DB458[arg0];
                if (temp_r7 > 0) {
                    do {
                        var_r9 += 8;
                        var_r8_2[0] = var_r7[0];
                        var_r8_2[1] = var_r7[1];
                        var_r8_2[2] = var_r7[2];
                        var_r8_2[3] = var_r7[3];
                        var_r8_2[4] = var_r7[4];
                        temp_r6 = var_r7[6];
                        var_r8_2[5] = var_r7[5];
                        temp_r0 = var_r7[7];
                        var_r7 += 8;
                        var_r8_2[6] = temp_r6;
                        var_r8_2[7] = temp_r0;
                        var_r8_2 += 8;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
            }
        }
        temp_r7_2 = var_r9 * 4;
        var_ctr_2 = arg2 - var_r9;
        var_r4 = (int *)((char *)arg1 + temp_r7_2);
        var_r3 = (int *)((char *)lbl_804DB458 + temp_r7_2 + (arg0 * 4));
        if (var_r9 < arg2) {
            do {
                temp_r0_2 = *var_r4;
                var_r4 += 1;
                *var_r3 = temp_r0_2;
                var_r3 += 1;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    lbl_8055FE58 = 1;
}

#pragma push
#pragma scheduling invalid_target
/* Initializes the global BoneHandleAlloc stack allocator and its associated bone
 * matrix tables, setting the main table to repeated identity-like 4-float blocks
 * and the tail table to a 3x3 identity diagonal. */
/* Initialize the global BoneHandleAlloc stack allocator with a 0x19000-byte arena and its three callbacks, then pattern the bone matrix table gBoneMatrixTable and set the tail table gBoneTailMatrix to a 3x3 identity. */ void BoneHandleAlloc_init(void) {
    void *allocator;
    void *arena;
    float *boneMatrix;
    int matrixCount;
    int matrixIndex;
    float oneValue;
    float zeroValue;
    float *tailMatrix;
    allocator = operatorNew(0x28, bonemgrName);
    if (allocator != 0) {
        arena = (void *)operatorNewArray(0x19000, stackAllocBufName);
        *(void **)((char *)allocator + 8) = boneHandleAllocName;
        *(int *)((char *)allocator + 0x10) = 0;
        *(int *)((char *)allocator + 0xC) = 0x19000;
        *(void **)((char *)allocator + 4) = arena;
        *(void **)allocator = StackAlloc_vtable;
        *(void **)((char *)allocator + 0x14) = (void *)StackAlloc_copyVec3;
        *(void **)((char *)allocator + 0x18) = (void *)StackAlloc_copyMtx;
        *(void **)((char *)allocator + 0x1C) = (void *)StackAlloc_copyInt;
    }
    boneHandleAlloc = allocator;
    zeroValue = floatOne;
    oneValue = floatZero;
    boneMatrix = gBoneMatrixTable;
    matrixCount = 0xB;
    for (matrixIndex = 0; matrixIndex < matrixCount; matrixIndex++) {
        boneMatrix[0] = zeroValue;
        boneMatrix[1] = oneValue;
        boneMatrix[2] = oneValue;
        boneMatrix[3] = oneValue;
        boneMatrix[4] = zeroValue;
        boneMatrix[5] = oneValue;
        boneMatrix[6] = oneValue;
        boneMatrix[7] = oneValue;
        boneMatrix[8] = zeroValue;
        boneMatrix[9] = oneValue;
        boneMatrix[10] = oneValue;
        boneMatrix[11] = oneValue;
        boneMatrix[12] = zeroValue;
        boneMatrix[13] = oneValue;
        boneMatrix[14] = oneValue;
        boneMatrix[15] = oneValue;
        boneMatrix[16] = zeroValue;
        boneMatrix[17] = oneValue;
        boneMatrix[18] = oneValue;
        boneMatrix[19] = oneValue;
        boneMatrix[20] = zeroValue;
        boneMatrix[21] = oneValue;
        boneMatrix[22] = oneValue;
        boneMatrix[23] = oneValue;
        boneMatrix += 24;
    }
    oneValue = floatOne;
    zeroValue = floatZero;
    tailMatrix = gBoneTailMatrix;
    *tailMatrix++ = oneValue;
    *tailMatrix++ = zeroValue;
    *tailMatrix++ = zeroValue;
    *tailMatrix++ = zeroValue;
    *tailMatrix++ = oneValue;
    *tailMatrix++ = zeroValue;
    *tailMatrix++ = zeroValue;
    *tailMatrix++ = zeroValue;
    *tailMatrix = oneValue;
}
#pragma pop
/* Deleting destructor for a StackAlloc: reinstalls its vtable, frees its arena buffer, clears the buffer pointer, and optionally frees the object. */
void *StackAlloc_deletingDestructor(void *self, int deleteFlag) {
    if (self) {
        *(void **)self = StackAlloc_vtable;
        fn_80128670(*(int *)((char *)self + 4));
        if (self)
            *(int *)((char *)self + 4) = 0;
        if (deleteFlag > 0)
            fn_80128668(self);
    }
    return self;
}
/* Destroy the global stack allocator instance: release its arena buffer, free the object, and clear the global pointer. */
/* Destroy the global BoneHandleAlloc stack allocator: restore its vtable, free its arena buffer and the object itself, then clear the global pointer. */ void StackAlloc_destroyGlobal(void) {
    volatile struct StackAlloc *alloc = boneHandleAlloc;
    if (alloc != 0) {
        if (alloc != 0) {
            alloc->vtable = StackAlloc_vtable;
            fn_80128670((int)alloc->buffer);
            if (alloc != 0)
                alloc->buffer = 0;
        }
        fn_80128668((void *)alloc);
    }
    boneHandleAlloc = 0;
}

#pragma scheduling invalid_target
/* Reset the global BoneHandleAlloc stack allocator: empty the arena, clear the
   current record, mark it active and clear the busy flag. */
/* Reset the global BoneHandleAlloc stack allocator: empty its arena, clear the current record, set status active and clear the initialized flag. */ /* Reset the global BoneHandleAlloc stack allocator: empty its arena, clear the current record, set status to active and clear the initialized flag. */ void StackAlloc_reset(void) {
    volatile struct StackAlloc *alloc = (volatile struct StackAlloc *)boneHandleAlloc;
    alloc->used = 0;
    alloc->current = (void *)-1;
    alloc->status = 1;
    alloc->initialized = 0;
}
#pragma scheduling on
#pragma use_lmw_stmw off
void *fn_802DA550(void *arg0, void *arg1, int arg2, void *arg3, void *arg4, int arg5) {
    volatile struct StackAlloc *ctx;
    register int count1 = arg5;
    register int count2 = arg2;
    int bytes1;
    int size1;
    int aligned1;
    int used;
    int limit;
    int position;
    unsigned char *base;
    unsigned char *record1;
    int bytes2;
    int size2;
    int aligned2;
    unsigned char saved;
    unsigned char *record2;

    ctx = (volatile struct StackAlloc *)boneHandleAlloc;
    bytes1 = count1 * 4;
    size1 = bytes1 + 8;
    aligned1 = (size1 + 3) & ~3;
    used = ctx->used;
    if (aligned1 + used + 8 > ctx->capacity) {
        limit = ctx->capacity;
        Abend_Panic(lbl_80346798, ctx->name, size1, limit / 1024);
        record1 = 0;
    } else {
        base = (unsigned char *)used;
        base += (unsigned int)ctx->buffer;
        *(int *)base = 1;
        record1 = base + 4;
        position = (unsigned int)ctx->buffer;
        position += ctx->used;
        position += aligned1;
        *(int *)(position + 4) = aligned1;
        used = ctx->used;
        used += aligned1;
        used += 8;
        ctx->used = used;
    }
    *(int *)record1 = (int)arg3;
    *(int *)(record1 + 4) = count1;
    memcpy(record1 + 8, arg4, bytes1);

    bytes2 = count2 * 12;
    saved = ctx->initialized;
    ctx->initialized = 0;
    size2 = bytes2 + 0x18;
    aligned2 = (size2 + 3) & ~3;
    used = ctx->used;
    if (aligned2 + used + 8 > ctx->capacity) {
        limit = ctx->capacity;
        Abend_Panic(lbl_80346798, ctx->name, size2, limit / 1024);
        record2 = 0;
    } else {
        base = (unsigned char *)used;
        base += (unsigned int)ctx->buffer;
        *(int *)base = 1;
        record2 = base + 4;
        position = (unsigned int)ctx->buffer;
        position += ctx->used;
        position += aligned2;
        *(int *)(position + 4) = aligned2;
        used = ctx->used;
        used += aligned2;
        used += 8;
        ctx->used = used;
    }
    *(int *)record2 = 7;
    *(int *)(record2 + 4) = (int)arg0;
    *(int *)(record2 + 8) = count2;
    *(int *)(record2 + 0x0C) = 0;
    *(int *)(record2 + 0x14) = (int)record1;
    record2[0x10] = saved;
    memcpy(record2 + 0x18, arg1, bytes2);
    return record2;
}
#pragma scheduling on
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Allocates a 12-byte-per-element record from the stack allocator arena (type 7). */
void *fn_802DA704(int owner, void *data, int count) {
    /* Allocate a record for count 12-byte elements from the "BoneHandleAlloc"
     * stack-allocator arena, tag it with owner/count, copy data in and return it. */
    volatile unsigned char *state;
    int savedInitialized;
    unsigned char *blockBase;
    int payloadBytes;
    int used;
    int recordSize;
    int roundedSize;
    int alignedSize;
    unsigned int blockOffset;
    int newUsed;
    void *record;
    #define allocCapacity (*(volatile int *)(state + 0x0C))
    #define allocUsed (*(volatile int *)(state + 0x10))
    #define allocName (*(volatile int *)(state + 8))
    #define allocBuffer (*(unsigned int *)(state + 4))

    state = (volatile unsigned char *)boneHandleAlloc;
    payloadBytes = count * 12;
    savedInitialized = state[0x25];
    state[0x25] = 0;
    recordSize = payloadBytes + 0x18;
    roundedSize = recordSize + 3;
    used = allocUsed;
    alignedSize = roundedSize & ~3;
    if (alignedSize + used + 8 > allocCapacity) {
        int capacity = allocCapacity;
        Abend_Panic(lbl_80346798, allocName, recordSize, capacity / 1024);
        record = 0;
    } else {
        blockOffset = allocBuffer;
        blockBase = (unsigned char *)*(volatile int *)(state + 0x10);
        blockBase += blockOffset;
        *(int *)blockBase = 1;
        record = blockBase + 4;
        blockOffset = allocBuffer;
        used = allocUsed;
        used = blockOffset + used;
        blockOffset = used + alignedSize;
        *(int *)(blockOffset + 4) = alignedSize;
        newUsed = alignedSize + allocUsed;
        allocUsed = newUsed + 8;
    }
    *(int *)((char *)record + 0) = 7;
    *(int *)((char *)record + 4) = owner;
    *(int *)((char *)record + 8) = count;
    *(int *)((char *)record + 0x0C) = 0;
    *(int *)((char *)record + 0x14) = 0;
    *(unsigned char *)((char *)record + 0x10) = (unsigned char)savedInitialized;
    memcpy((char *)record + 0x18, data, payloadBytes);
    return record;
#undef allocCapacity
#undef allocUsed
#undef allocName
#undef allocBuffer
}
#pragma scheduling on
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
/* Queues a deferred StackAlloc write of `count` 3x4 bone matrices (0x30 bytes
   each) from `data`, starting at element `index` of the shared bone matrix
   table gBoneMatrixTable.  Allocates the record from the BoneHandleAlloc arena and
   returns it, or 0 if the arena is full; fn_802DAA18 applies it later through
   the copyMtx callback (elemType 1). */
struct StackAllocRecord *fn_802DA80C(int index, void *data, int count) {
    struct StackAllocRecord *record;
    volatile struct StackAlloc *alloc;
    int savedInitialized;
    unsigned char *blockBase;
    int payloadBytes;
    int used;
    int recordSize;
    int roundedSize;
    int alignedSize;
    unsigned int blockOffset;
    int newUsed;

    alloc = (volatile struct StackAlloc *)boneHandleAlloc;
    payloadBytes = count * 0x30;
    savedInitialized = alloc->initialized;
    alloc->initialized = 0;
    recordSize = payloadBytes + 0x18;
    roundedSize = recordSize + 3;
    used = alloc->used;
    alignedSize = roundedSize & ~3;
    if (alignedSize + used + 8 > alloc->capacity) {
        int capacity = alloc->capacity;
        Abend_Panic(lbl_80346798, alloc->name, recordSize, capacity / 1024);
        record = 0;
    } else {
        blockOffset = (unsigned int)alloc->buffer;
        blockBase = (unsigned char *)alloc->used;
        blockBase += blockOffset;
        *(int *)blockBase = 1;
        record = (struct StackAllocRecord *)(blockBase + 4);
        blockOffset = (unsigned int)alloc->buffer;
        used = alloc->used;
        used = blockOffset + used;
        blockOffset = used + alignedSize;
        *(int *)(blockOffset + 4) = alignedSize;
        newUsed = alignedSize + alloc->used;
        alloc->used = newUsed + 8;
    }
    record->kind = 7;
    record->index = index;
    record->count = count;
    record->elemType = 1;
    record->next = 0;
    record->status = (unsigned char)savedInitialized;
    memcpy(record->data, data, payloadBytes);
    return record;
}
#pragma scheduling on
#pragma use_lmw_stmw reset
#pragma scheduling on

extern float floatOne;
extern void Abend_Panic(char *, ...);
extern int memcpy(void *, const void *, unsigned int);
extern char lbl_80346798[];
#pragma scheduling on
/* Queue a fixed three-float record (kind 7) in the BoneHandleAlloc arena: the
 * payload is {x, y, 1/(z*z)} and the block always occupies 0x2c bytes. */
void *fn_802DA918(float x, float y, float z) {
    /* Queue one Vec3 {x, y, 1/(z*z)} at index 1 of the shared bone vector table
     * lbl_804DB068 through the BoneHandleAlloc arena; returns 0 if it is full. */
    float payload[3];
    unsigned char savedInitialized;
    unsigned char *blockBase;
    int blockOffset;
    struct StackAllocRecord *record;
    volatile struct StackAlloc *alloc;

    payload[0] = x;
    payload[1] = y;
    payload[2] = 1.0f / (z * z);
    alloc = (volatile struct StackAlloc *)boneHandleAlloc;
    savedInitialized = alloc->initialized;
    alloc->initialized = 0;
    if (alloc->used + 0x2c > alloc->capacity) {
        int capacity = alloc->capacity;
        Abend_Panic(lbl_80346798, alloc->name, 0x24, capacity / 1024);
        record = 0;
    } else {
        blockOffset = (int)alloc->buffer;
        blockBase = (unsigned char *)alloc->used;
        blockBase += blockOffset;
        *(int *)blockBase = 1;
        record = (struct StackAllocRecord *)(blockBase + 4);
        *(int *)((int)alloc->buffer + alloc->used + 0x28) = 0x24;
        alloc->used += 0x2c;
    }
    record->kind = 7;
    record->index = 1;
    record->count = 1;
    record->elemType = 0;
    record->next = 0;
    record->status = savedInitialized;
    memcpy(record->data, payload, 0xc);
    return record;
}
extern void *memset(void *, int, unsigned int);
#pragma opt_propagation off
#pragma scheduling on
void fn_802DAA18(register void *arg0) {
    extern void *lbl_8055FE60;
    extern char lbl_80346798[];
    extern void fn_802E317C(char *, ...);
    extern int memcpy(void *, const void *, unsigned int);
    unsigned char sp8[0x3C0];
    void *var_r31 = arg0;
    struct StackAlloc *ctx = (struct StackAlloc *)boneHandleAlloc;
    struct StackAllocRecord *entry;
    struct StackAllocRecord *var_r29;
    int *allocPtr;
    char *format;
    void *name;
    int size;

    lbl_8055FE60 = var_r31;
    if (var_r31 == 0) {
        entry = (struct StackAllocRecord *)ctx->current;
        if ((unsigned int)entry + 0x10000 == 0xFFFF) {
            memset(sp8, 0, 0x3C0);
            ctx->initialized = 0;
            var_r31 = (void *)1;
            if (*(volatile int *)&ctx->used + 0x3E0 > *(volatile int *)&ctx->capacity) {
                format = lbl_80346798;
                name = ctx->name;
                fn_802E317C(format, name, 0x3D8, (size = *(volatile int *)&ctx->capacity) / 0x400);
                var_r29 = 0;
            } else {
                allocPtr = (int *)(*(volatile unsigned char **)&ctx->buffer + *(volatile int *)&ctx->used);
                *allocPtr++ = (int)var_r31;
                var_r29 = (struct StackAllocRecord *)allocPtr;
                *(int *)(*(volatile unsigned char **)&ctx->buffer + *(volatile int *)&ctx->used + 0x3DC) = 0x3D8;
                ctx->used += 0x3E0;
            }
            var_r29->kind = 7;
            var_r29->index = 0;
            var_r29->count = 0x50;
            var_r29->elemType = 0;
            var_r29->next = 0;
            var_r29->status = (unsigned char)var_r31;
            memcpy(var_r29->data, sp8, 0x3C0);
            ctx->current = var_r29;
        }
    }
    var_r31 = ctx->current;
    entry = (struct StackAllocRecord *)var_r31;
    if (entry->elemType == 0) {
        ((void (*)(void *, void *, int))ctx->copyVec3)(
            *(void **)((unsigned char *)entry + 4), entry->data, entry->count);
    } else {
        ((void (*)(void *, void *, int))ctx->copyMtx)(
            *(void **)((unsigned char *)entry + 4), entry->data, entry->count);
    }
    var_r29 = (struct StackAllocRecord *)entry->next;
    if (var_r29 != 0) {
        ((void (*)(void *, void *, int))ctx->copyInt)(
            *(void **)var_r29, (unsigned char *)var_r29 + 8, *(int *)((unsigned char *)var_r29 + 4));
    }
    ctx->status = entry->status;
}
void fn_802DABA4(const float *arg0) {
    float sp[12];
    float s1 = 10.0f;
    float s2 = -10.0f;
    float a0 = arg0[0], a1 = arg0[1], a2 = arg0[2];
    float a3 = arg0[3], a4 = arg0[4], a5 = arg0[5];
    float p0 = a0 * s1, p1 = a1 * s1, p2 = a2 * s1;
    float p3 = a0 * s2, p4 = a1 * s2, p5 = a2 * s2;
    float p6 = a3 * s1, p7 = a4 * s1, p8 = a5 * s1;
    float p9 = a3 * s2, p10 = a4 * s2, p11 = a5 * s2;
    sp[0] = p0; sp[1] = p1; sp[2] = p2;
    sp[3] = p3; sp[4] = p4; sp[5] = p5;
    sp[6] = p6; sp[7] = p7; sp[8] = p8;
    sp[9] = p9; sp[10] = p10; sp[11] = p11;
    fn_802DAA18(fn_802DA704(0x4C, sp, 4));
}

/* Mark the global BoneHandleAlloc stack allocator as initialized. */ /* Mark the global BoneHandleAlloc stack allocator as initialized. */ /* Mark the global BoneHandleAlloc stack allocator as initialized by setting its initialized flag to 1. */ void fn_802DAC54(void) {
    /* Mark the BoneHandleAlloc stack allocator as initialized. */
    ((struct StackAlloc *)boneHandleAlloc)->initialized = 1;
}

/* Return the BoneHandleAlloc stack allocator's status byte (0 = not ready). */
/* Return the BoneHandleAlloc stack allocator's status byte (0 = not ready); callers use it to choose a draw variant. */ unsigned char fn_802DAC64(void) {
    return ((struct StackAlloc *)boneHandleAlloc)->status;
}
