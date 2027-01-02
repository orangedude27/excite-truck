// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* The "IdealLineRes" resource (magic 'ILIN', the "ideal:"/"idealres:" messages)
 * keeps a singly-linked list of typed extension records, first at +0x24.
 * byteSwapIdealResExt endian-swaps one record by type; deformIdealLineExtPoints, findIdealExtTimingExt and
 * getNextRoadObjectExt look records of a given type up in that list. */
struct IdealResExt {
    unsigned int type;         /* +0x00 enum IdealResExtType */
    struct IdealResExt *next;  /* +0x04 next record, 0 at the end of the list */
};

enum IdealResExtType {
    /* two words at +0x08/+0x0C; the float at +0x0C is a base timing
     * (getIdealExtTiming) -- byteSwapIdealResTimingExt swaps them */
    IDEAL_EXT_TIMING = 0,
    IDEAL_EXT_POINT = 1,        /* vec3 at +0x08 -- byteSwapIdealResType1 */
    IDEAL_EXT_ROAD_OBJECTS = 2, /* int count at +0x08, float spacing at +0x10,
                                 * count 8-byte {s16 item; s16 radius; s32 path
                                 * index} records at +0x14 -- byteSwapRoadObjectsExt */
    IDEAL_EXT_MATRIX = 3        /* int size at +0x08, size*size words at +0x0C
                                 * -- byteSwapIdealResMatrixExt */
};

#define IDEAL_RES_EXT_LIST 0x24  /* IdealLineRes: first extension record */

#pragma use_lmw_stmw off
#pragma scheduling invalid_target
#pragma cplusplus on
/* Reorders the bytes of one node of the 0x38-byte structure loaded by byteSwapIdealLineResource:
 * first the four bytes of each 32-bit word are reversed (0x00..0x2F), then the
 * 0x10..0x33 region is byte-swapped with its mirrored counterpart in a fixed
 * pattern (0x10<->0x29, 0x11<->0x2C, ... 0x28<->0x2B). */
/* Fix the byte order of one 0x38-byte node loaded by byteSwapIdealLineResource: reverse the four bytes of every word in 0x00..0x2F, then swap the 0x10..0x33 region with its mirrored counterpart in a fixed pattern. */ extern "C" void byteSwapLoadedNode(void *arg0, int arg_sp0) {
    volatile int sp18, sp14, sp10, spC, sp8;
    volatile unsigned char *bytes = (volatile unsigned char *)arg0;
    register unsigned int temp_r0, temp_r0_2, temp_r0_4, temp_r0_5, temp_r0_3;
    register unsigned int swap_t;
    register unsigned int temp_r14 asm("r14"), temp_r4 asm("r4"), temp_r5 asm("r5"), temp_r6 asm("r6"), temp_r7 asm("r7"), temp_r8 asm("r8"), temp_r9 asm("r9"), temp_r10 asm("r10"), temp_r11 asm("r11"), temp_r12 asm("r12"), temp_r31 asm("r31"), temp_r30 asm("r30"), temp_r29 asm("r29"), temp_r28 asm("r28"), temp_r27 asm("r27"), temp_r26 asm("r26"), temp_r25 asm("r25"), temp_r24 asm("r24"), temp_r23 asm("r23"), temp_r22 asm("r22"), temp_r21 asm("r21"), temp_r20 asm("r20"), temp_r19 asm("r19"), temp_r18 asm("r18"), temp_r17 asm("r17"), temp_r16 asm("r16"), temp_r15 asm("r15");
    swap_t=bytes[0]; bytes[0]=bytes[3]; bytes[3]=swap_t;
    swap_t=bytes[1]; bytes[1]=bytes[2]; bytes[2]=swap_t;
    swap_t=bytes[4]; bytes[4]=bytes[7]; bytes[7]=swap_t;
    swap_t=bytes[5]; bytes[5]=bytes[6]; bytes[6]=swap_t;
    swap_t=bytes[8]; bytes[8]=bytes[11]; bytes[11]=swap_t;
    swap_t=bytes[9]; bytes[9]=bytes[10]; bytes[10]=swap_t;
    swap_t=bytes[12]; bytes[12]=bytes[15]; bytes[15]=swap_t;
    swap_t=bytes[13]; bytes[13]=bytes[14]; bytes[14]=swap_t;
    temp_r0=bytes[0x2a]; temp_r17=bytes[0x29]; sp18=temp_r0;
    temp_r0_2=bytes[0x2f]; temp_r24=bytes[0x2c]; sp8=temp_r0_2;
    temp_r0_3=bytes[0x2e]; temp_r16=bytes[0x2d]; spC=temp_r0_3;
    temp_r0_4=bytes[0x33]; temp_r23=bytes[0x30]; sp10=temp_r0_4;
    temp_r0_5=bytes[0x32]; temp_r15=bytes[0x31]; sp14=temp_r0_5;
    temp_r0=sp18;
    temp_r30=bytes[0x10]; temp_r31=bytes[0x13]; bytes[0x29]=temp_r0;
    temp_r0_2=sp8;
    temp_r22=bytes[0x11]; temp_r12=bytes[0x12]; bytes[0x2c]=temp_r0_2;
    temp_r0_3=spC;
    temp_r29=bytes[0x18]; temp_r11=bytes[0x1b]; bytes[0x2d]=temp_r0_3;
    temp_r0_4=sp10;
    temp_r21=bytes[0x19]; temp_r10=bytes[0x1a]; bytes[0x30]=temp_r0_4;
    temp_r14=sp14;
    temp_r28=bytes[0x1c]; temp_r9=bytes[0x1f]; temp_r20=bytes[0x1d]; temp_r8=bytes[0x1e];
    temp_r27=bytes[0x20]; temp_r7=bytes[0x23]; temp_r19=bytes[0x21]; temp_r6=bytes[0x22];
    temp_r26=bytes[0x24]; temp_r5=bytes[0x27]; temp_r18=bytes[0x25]; temp_r4=bytes[0x26];
    temp_r25=bytes[0x28]; temp_r0_5=bytes[0x2b];
    bytes[0x10]=temp_r31; bytes[0x13]=temp_r30;
    bytes[0x11]=temp_r12; bytes[0x12]=temp_r22;
    bytes[0x18]=temp_r11; bytes[0x1b]=temp_r29;
    bytes[0x19]=temp_r10; bytes[0x1a]=temp_r21;
    bytes[0x1c]=temp_r9; bytes[0x1f]=temp_r28;
    bytes[0x1d]=temp_r8; bytes[0x1e]=temp_r20;
    bytes[0x20]=temp_r7; bytes[0x23]=temp_r27;
    bytes[0x21]=temp_r6; bytes[0x22]=temp_r19;
    bytes[0x24]=temp_r5; bytes[0x27]=temp_r26;
    bytes[0x25]=temp_r4; bytes[0x26]=temp_r18;
    bytes[0x28]=temp_r0_5; bytes[0x2b]=temp_r25;
    bytes[0x2a]=temp_r17; bytes[0x2f]=temp_r24;
    bytes[0x2e]=temp_r16; bytes[0x33]=temp_r23;
    bytes[0x31]=temp_r14; bytes[0x32]=temp_r15;
}
#pragma cplusplus reset
#pragma scheduling on
#pragma use_lmw_stmw on
static inline void Swap32_801381B4(unsigned char *p) {
    unsigned char a = p[0];
    unsigned char b = p[1];
    p[0] = p[3];
    p[3] = a;
    p[1] = p[2];
    p[2] = b;
}
/* No-op stub: the original function has an empty body (its target is a bare `blr`),
 * but callers such as noopIdealLineSwap still tail-call it. */
/* No-op stub in the ideal-resource byte-swap family; callers tail-call it as an empty swap step. */ void noopByteSwapStub(void) {

}

#pragma dont_inline on
/* Byte-swaps the two 32-bit fields at offsets 0x08 and 0x0C of an IDEAL_EXT_TIMING record. */
/* Byte-swap the two 32-bit fields at offsets 0x08 and 0x0C of an IDEAL_EXT_TIMING record. */ void byteSwapIdealResTimingExt(void *record) {
    unsigned char *bytes = (unsigned char *)record;
    unsigned char byte8;
    unsigned char byteC;
    unsigned char byte9;
    unsigned char byteD;
    byte8 = bytes[8];
    byte9 = bytes[9];
    byteC = bytes[0xc];
    byteD = bytes[0xd];
    bytes[8] = bytes[0xb];
    bytes[0xb] = byte8;
    bytes[9] = bytes[0xa];
    bytes[0xa] = byte9;
    bytes[0xc] = bytes[0xf];
    bytes[0xf] = byteC;
    bytes[0xd] = bytes[0xe];
    bytes[0xe] = byteD;
}
#pragma dont_inline reset

/* Endian-fix for idealres record type 1: byte-swap three consecutive 32-bit words (12 bytes) in place. */ void byteSwapIdealResType1(void *data) {
    /* Byte-swaps three consecutive 32-bit words (12 bytes) in place. */
    unsigned char byte0;
    unsigned char byte4;
    unsigned char byte8;
    unsigned char byte1;
    unsigned char byte5;
    unsigned char byte9;
    byte0 = ((unsigned char *)data)[0];
    byte1 = ((unsigned char *)data)[1];
    byte4 = ((unsigned char *)data)[4];
    byte5 = ((unsigned char *)data)[5];
    byte8 = ((unsigned char *)data)[8];
    byte9 = ((unsigned char *)data)[9];
    ((unsigned char *)data)[0] = ((unsigned char *)data)[3];
    ((unsigned char *)data)[3] = byte0;
    ((unsigned char *)data)[1] = ((unsigned char *)data)[2];
    ((unsigned char *)data)[2] = byte1;
    ((unsigned char *)data)[4] = ((unsigned char *)data)[7];
    ((unsigned char *)data)[7] = byte4;
    ((unsigned char *)data)[5] = ((unsigned char *)data)[6];
    ((unsigned char *)data)[6] = byte5;
    ((unsigned char *)data)[8] = ((unsigned char *)data)[0xb];
    ((unsigned char *)data)[0xb] = byte8;
    ((unsigned char *)data)[9] = ((unsigned char *)data)[0xa];
    ((unsigned char *)data)[0xa] = byte9;
}

/* Endian-fix one IDEAL_EXT_ROAD_OBJECTS (type 2) record: swap the count word at
 * +0x08 (which the loop then reads back), the words at +0x0C and +0x10, and then
 * every one of the count 8-byte {s16 item; s16 radius; s32 path index} entries
 * that follow at +0x14. */
void byteSwapRoadObjectsExt(void *arg0) {
    unsigned char *base = (unsigned char *)arg0;
    unsigned char byte8, byteC, byte10;
    unsigned char *entry;
    unsigned char byte9, byteD, byte11;
    unsigned char low, high;
    int index;
    entry = base + 0x14;
    index = 0;
    byte8 = base[8];
    byte9 = base[9];
    byteC = base[0xc];
    byteD = base[0xd];
    byte10 = base[0x10];
    byte11 = base[0x11];
    base[8] = base[0xb];
    base[0xb] = byte8;
    base[9] = base[0xa];
    base[0xa] = byte9;
    base[0xc] = base[0xf];
    base[0xf] = byteC;
    base[0xd] = base[0xe];
    base[0xe] = byteD;
    base[0x10] = base[0x13];
    base[0x13] = byte10;
    base[0x11] = base[0x12];
    base[0x12] = byte11;
    while (index < *(int *)(base + 8)) {
        high = entry[0];
        index++;
        low = entry[1];
        entry[0] = low;
        entry[1] = high;
        low = entry[2];
        high = entry[3];
        entry[2] = high;
        entry[3] = low;
        high = entry[4];
        low = entry[7];
        entry[4] = low;
        entry[7] = high;
        high = entry[5];
        low = entry[6];
        entry[5] = low;
        entry[6] = high;
        entry += 8;
    }
}

/* In-place byte swap of an ideal-resource type-3 (square matrix) extension record: reverses the 32-bit side length at +0x8 first, then each of its size*size 32-bit matrix entries at +0xC. */ void byteSwapIdealResMatrixExt(void *extRecord) {
    /* idealres ext type 3 (square-matrix extension): byte-swap the record in
       place.  The 32-bit side length at +0x8 is swapped first (so the loop
       bound is read in this machine's byte order), then each of the
       size*size 32-bit entries of the matrix at +0xC is swapped. */
    struct IdealResMatrixExt {
        unsigned int type;    /* +0x00 extension type, swapped by the caller */
        unsigned int field_4; /* +0x04 */
        int size;             /* +0x08 matrix side length, swapped just below */
        unsigned int values;  /* +0x0C size*size 32-bit entries follow it */
    };
    struct IdealResMatrixExt *matrix = (struct IdealResMatrixExt *)extRecord;
    unsigned char *record = (unsigned char *)extRecord;
    unsigned char t0 = record[8];
    unsigned char *entry = record + 0xC;
    unsigned char t1 = record[9];
    int i;
    unsigned char t2;
    record[8] = record[11];
    record[11] = t0;
    record[9] = record[10];
    record[10] = t1;
    for (i = 0; i < matrix->size * matrix->size; i++) {
        t0 = entry[0];
        t2 = entry[3];
        entry[0] = t2;
        entry[3] = t0;
        t0 = entry[1];
        t2 = entry[2];
        entry[1] = t2;
        entry[2] = t0;
        entry += 4;
    }
}

void byteSwapIdealResTimingExt(void *);
void byteSwapIdealResType1(void *);
void byteSwapRoadObjectsExt(void *);
void byteSwapIdealResMatrixExt(void *);
extern char s_idealResUnhandledExtTypeMessage[];
void Abend_Panic(char *, ...);
#pragma dont_inline byteSwapIdealResTimingExt
#pragma dont_inline byteSwapIdealResType1
#pragma dont_inline byteSwapRoadObjectsExt
#pragma dont_inline byteSwapIdealResMatrixExt
/* Endian-fix an idealres ext record: swap its 4-byte type field, then dispatch to the type-specific swap routine and panic on an unknown type. */ void byteSwapIdealResExt(void *arg0) {
    /* Byte-swap the 4-byte type field at the start of an "idealres" record,
       then dispatch to the type-specific endian-fix routine; panic on an
       unhandled ext type. */
    unsigned char byte0 = *((unsigned char *)arg0);
    unsigned char byte1 = *((unsigned char *)arg0 + 1);
    *((unsigned char *)arg0) = *((unsigned char *)arg0 + 3);
    *((unsigned char *)arg0 + 3) = byte0;
    *((unsigned char *)arg0 + 1) = *((unsigned char *)arg0 + 2);
    *((unsigned char *)arg0 + 2) = byte1;
    {
        int type = *(int *)arg0;
        switch (type) {
        case 0: ((void (*)(void *, int))byteSwapIdealResTimingExt)(arg0, type); break;
        case 1: ((void (*)(void *, int))byteSwapIdealResType1)((char *)arg0 + 8, type); break;
        case 2: ((void (*)(void *, int))byteSwapRoadObjectsExt)(arg0, type); break;
        case 3: ((void (*)(void *, int))byteSwapIdealResMatrixExt)(arg0, type); break;
        default: Abend_Panic(s_idealResUnhandledExtTypeMessage); break;
        }
    }
}

extern void noopIdealLineSwap();
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma ppc_psq_save off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma scheduling invalid_target
void byteSwapIdealLineResource(void *arg0)
{
  volatile unsigned char *v = (volatile unsigned char *) arg0;
  unsigned char *base = (unsigned char *) arg0;
  int mode;
  unsigned char *p = base + 0x30;
  unsigned char *r;
  unsigned char *node;
  unsigned char t0;
    unsigned char __repair_t0_1;
  unsigned char t1;
  unsigned char t2;
  unsigned char t3;
  unsigned char t4;
  unsigned char t5;
  unsigned char t6;
  unsigned char t7;
  unsigned char t8;
  unsigned char t9;
  unsigned char t10;
  unsigned char t11;
  int found;
  t0 = v[0];
  mode = 0;
  t1 = v[1];
  t4 = v[4];
  t2 = v[2];
  t3 = v[3];
  t5 = v[5];
  t7 = v[7];
  t6 = v[6];
  v[0] = t3;
  v[1] = t2;
  v[3] = t0;
  v[2] = t1;
  v[4] = t7;
  v[7] = t4;
  v[5] = t6;
  v[6] = t5;
  __repair_t0_1 = v[8];
  t1 = v[0xb];
  v[8] = t1;
  v[0xb] = __repair_t0_1;
  t0 = v[9];
  t1 = v[0xa];
  v[9] = t1;
  v[0xa] = t0;
  t0 = v[0xc];
  t1 = v[0xf];
  v[0xc] = t1;
  v[0xf] = t0;
  t0 = v[0xd];
  t1 = v[0xe];
  v[0xd] = t1;
  v[0xe] = t0;
  t0 = v[0x10];
  t1 = v[0x13];
  v[0x10] = t1;
  v[0x13] = t0;
  t0 = v[0x11];
  found = (((((((((((v[0x12] & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF); t1 = found & 0xFFFF;
  v[0x11] = t1;
  v[0x12] = t0;
  t0 = v[0x14];
  t1 = v[0x17];
  t2 = v[0x15];
  t3 = v[0x16];
  t4 = v[0x18];
  t10 = v[0x2d];
  t6 = v[0x19];
  t8 = v[0x2c];
  t5 = v[0x1b];
  t7 = v[0x1a];
  t9 = v[0x2f];
  t11 = v[0x2e];
  v[0x14] = t1;
  v[0x17] = t0;
  v[0x15] = t3;
  v[0x16] = t2;
  v[0x18] = t5;
  v[0x1b] = t4;
  v[0x19] = t7;
  v[0x1a] = t6;
  v[0x2c] = t9;
  v[0x2f] = t8;
  v[0x2d] = t11;
  v[0x2e] = t10;
  for (; mode < (*((int *) (base + 0x2c))); mode++)
  {
    t0 = p[0];
    t1 = (0, p[3]);
    p[0] = t1;
    p[3] = t0;
    t0 = p[1];
    t1 = p[2];
    p[1] = t1;
    p[2] = t0;
    p += 4;
  }

  r = base;
  for (mode = 0; mode < (*((int *) (base + 0x2c))); mode++)
  {
    unsigned char *t = base + (*((int *) (r + 0x30)));
    r += 4;
    t0 = t[0];
    t1 = t[3] & 0xFFFFFFFF;
    t[0] = t1;
    t[3] = t0;
    t0 = t[1];
    t1 = t[2];
    t[1] = t1;
    t[2] = t0;
    *((int *) t) = (*((int *) t)) + ((int) base);
  }

  noopIdealLineSwap(base + 0x1C);
  noopIdealLineSwap(base + 0x20);
  byteSwapLoadedNode(*((void **) (base + 0x1C)), (int) base);
  for (mode = 0; mode < 3; mode++)
  {
    found = 0;
    node = *((unsigned char **) ((*((unsigned char **) (base + 0x1C))) + 0x14));
    while (node != (*((unsigned char **) (base + 0x1C))))
    {
      if (node[0x34] == mode)
      {
        found = 1;
        do { do { do { byteSwapLoadedNode(node, (int) base); } while (0); } while (0); } while (0);
      }
      else
        if (found != 0)
      {
        if (1)
        {
          break;
        }
      }
      node = *((unsigned char **) (node + 0x14));
    }

  }

  node = *((unsigned char **) (base + 0x20));
  if (node != 0)
  {
    while (node[0x34] == 3)
    {
      byteSwapLoadedNode(node, (int) base);
      node = *((unsigned char **) (node + 0x14));
    }

  }
  node = *((unsigned char **) (p - 0xC));
  while (node != 0)
  {
    byteSwapIdealResExt(node);
    node = *((unsigned char **) (node + 4));
  }

}
#pragma scheduling on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma ppc_psq_save on
#pragma pop

#pragma dont_inline on
/* Node in a line's circular list: +0x10 is the index/priority, +0x14 the next link. */
struct LineNode {
    char pad0[0x10];
    int index;                 /* +0x10 */
    struct LineNode *next;     /* +0x14 */
    char pad18[0x14];
    float metric;              /* +0x2C */
};

/* No-op endian-swap wrapper: called on the ideal-line pointer fields at +0x1C
 * and +0x20 during resource byte-swapping, it only tail-calls the empty
 * byteSwapIdealResNoop stub, leaving the pointer unchanged. */
/* No-op byte-swap hook: called on the ideal-line pointer fields at +0x1C and +0x20 during resource byte-swapping, it only tail-calls the empty noopByteSwapStub, leaving the pointer unchanged. */ void noopIdealLineSwap(void) {
    noopByteSwapStub();
}
#pragma dont_inline reset
/* A node in the circular line-node ring.  findHighestIndexNode/findLowestIndexNode scan the
   ring (terminated when next wraps back to the starting node) for the
   greatest/least path index at +0x10. */
struct IndexedLineNode {
    char pad[0x10];
    unsigned int index;             /* +0x10 path index */
    struct IndexedLineNode *next;   /* +0x14 next node in the ring */
};

/* Return the node with the highest index/priority in a line's circular node list. */ void *findHighestIndexNode(void *arg0) {
    struct LineNode *node;
    struct LineNode *best;

    /* Return the node with the highest index/priority in the circular list. */
    node = ((struct LineNode *)arg0)->next;
    best = (struct LineNode *)arg0;
    while (node != (struct LineNode *)arg0) {
        if ((unsigned int)node->index > (unsigned int)best->index) {
            best = node;
        }
        node = node->next;
    }
    return best;
}

/* Return the ring node with the smallest path index, using sentinel as the ring's start/end node. */ void *findLowestIndexNode(void *sentinel) {
    /* Return the node with the smallest path index in the circular line-node
       ring, using arg0 as the sentinel that ends the scan. */
    struct IndexedLineNode *node;
    struct IndexedLineNode *best;

    node = ((struct IndexedLineNode *)sentinel)->next;
    best = (struct IndexedLineNode *)sentinel;
    while (node != sentinel) {
        if (node->index < best->index) {
            best = node;
        }
        node = node->next;
    }
    return best;
}

void freeNewArrayBlock(void *);
void destroySubobject(void *, int);
void initLineSampler(void *, int, int);
void updatePathFollower(void *, void *, void *, int, int);
void fn_80136068(void *, void *, int);
void *findHighestIndexNode(void *);
void *findLowestIndexNode(void *);
#pragma scheduling invalid_target
#pragma dont_inline on
void recomputeLineNodeLayout(void *lineObject, int resource) {
    /* Recompute each line node's metric (+0x2C) and path index (+0x10) by
       sampling the ideal line, then renumber the ring: the node with the lowest
       index becomes 0 and a running maximum is propagated around from it.
       Finally frees the sampler's scratch buffer and destroys the sampler. */
    char work[0x70];
    int value;
    int runningMax;
    struct LineNode *node;
    struct LineNode *head;

    initLineSampler(work, 1, resource);
    head = *(struct LineNode **)((char *)lineObject + 0x1C);
    updatePathFollower(work, head, (char *)head + 8, 0, 0);
    node = *(struct LineNode **)((char *)lineObject + 0x1C);
    do {
        fn_80136068(work, node, 0);
        node->metric = *(float *)(work + 0x40);
        node->index = *(int *)((char *)*(void **)(work + 4) + 0x10);
        node = node->next;
    } while (node != *(struct LineNode **)((char *)lineObject + 0x1C));
    node = findHighestIndexNode(node);
    head = findLowestIndexNode(node); /* the lowest-index node becomes the new start */
    head->index = 0;
    node = head;
    runningMax = 0;
    do {
        value = node->index;
        if (runningMax > value) {
            value = runningMax;
        }
        node->index = value;
        runningMax = value;
        node = node->next;
    } while (node != head);
    if (*(void **)(work + 0x50) != 0) freeNewArrayBlock(*(void **)(work + 0x50));
    *(void **)(work + 0x50) = 0;
    destroySubobject(work, 0);
}
#pragma dont_inline reset
#pragma scheduling on
void recomputeLineNodeLayout();
int deformIdealLineAtPoint(void *, float, float, float);
void applyIdealLineExtPoint(void *, float *);
#pragma dont_inline deformIdealLineExtPoints
#pragma dont_inline computeIdealLineWeight
/* Apply every deformation listed by an IdealLineRes: walk the entry list at object+0x24 and pass each type-1 (IDEAL_EXT_POINT) entry's vec3 at entry+8 to deformIdealLineAtPoint. */ void deformIdealLineExtPoints(void *idealLine) {
    /* Walk the object's entry list at +0x24; for each type-1 entry, apply its vec3 at +0x8 via applyIdealLineExtPoint. */
    void *extPoint;

    extPoint = *(void **)((char *)idealLine + 0x24);
    while (extPoint != 0) {
        if (*(unsigned int *)extPoint == 1) {
            applyIdealLineExtPoint(idealLine, (float *)((char *)extPoint + 8));
        }
        extPoint = *(void **)((char *)extPoint + 4);
    }
}

extern float lbl_80561398, lbl_8056139C, lbl_805613A0, lbl_805613A4, lbl_805613A8, lbl_805613AC;
extern float __fabsf(float);
extern double __fabs(double);
/* Compute a wrapped smoothstep-like falloff weight from a center over a radius. */
float computeIdealLineWeight(float position, float period, float center, float radius) {
    /* Wrapped-distance falloff weight: takes the signed arc distance from
     * `center`, wraps it to the nearer side of the periodic line (half a
     * period), then smoothsteps it down over `radius` -- 1 at the center,
     * 0 at the radius edge, clamped to [0, 1] (the -1/1 early-outs are dead
     * after the clamp). */
    float delta = position - center;
    float weight;
    float t;
    if ((float)__fabs((double)delta) > period / 2.0f) {
        float adjust = delta > 0.0f ? 1.0f : -1.0f;
        delta -= period * adjust;
    }
    t = 1.0f;
    weight = t - (float)__fabs((double)delta) / radius;
    t = (t < weight) ? t : weight;  /* min(1, 1 - |delta|/radius) */
    t = (t > 0.0f) ? t : 0.0f;     /* clamp to [0, 1] */
    if (t < -1.0f) return -1.0f;
    if (t > 1.0f) return 1.0f;
    if (t > 0.0f) {
        weight = -2.0f * t;
        delta = 3.0f * t;
        weight *= t;
        delta *= t;
        weight = t * weight;
        return weight + delta;     /* 3t^2 - 2t^3: smoothstep up toward the center */
    }
    weight = -2.0f * t;
    delta = 3.0f * t;
    weight *= t;
    delta *= t;
    weight = t * weight;
    return weight - delta;         /* mirrored branch; t is 0 here so this returns 0 */
}

extern float lbl_805613B0, lbl_805613B4;
extern double mslSqrt(double);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma dont_inline on
/* Deforms the ideal-line node loop for one IDEAL_EXT_POINT record: its vec3 gives
 * (pushTime, center arc length, radius). Each substep of at most 0.02 moves every node
 * whose wrapped arc-length falloff weight (computeIdealLineWeight over period line->period)
 * is positive sideways by weight*step, along the perpendicular of the average direction of
 * the node and its predecessor, accumulating the pushed total in node->pushed. Directions
 * and cumulative arc lengths are then recomputed (node->dirX/dirY unit direction to the next
 * node, node->distance arc length, node->segLen next-segment length); if any segment
 * collapses below 0.5 the deformation aborts. Returns 1 if the full pushTime elapsed without
 * a collapse, 0 otherwise. */
int deformIdealLineAtPoint(void *object, float pushTime, float center, float radius)
{
  struct Vec2
  {
    float x;
    float y;
  } tmp[3];
  struct LineNode
  {
    float x;                 /* +0x00 current position */
    float y;                 /* +0x04 */
    float dirX;              /* +0x08 unit direction to the next node */
    float dirY;              /* +0x0C */
    char pad10[4];
    struct LineNode *next;   /* +0x14 */
    float segLen;            /* +0x18 length of the next segment */
    float distance;          /* +0x1C arc length along the line */
    char pad20[0x0C];
    float pushed;            /* +0x2C accumulated sideways push */
  };
  struct Line
  {
    char pad0[8];
    float period;            /* +0x08 arc-length period of the falloff */
    char padC[0x10];
    struct LineNode *head;   /* +0x1C first node of the circular list */
  };
  struct Line *line = (struct Line *) object;
  struct LineNode *node;
  int collapsed = 0;
  struct LineNode *prev;
  struct LineNode *cur;
  struct LineNode *next;
  float step;
  float elapsed;
  float arcLen;
  float period;
  float segDy;
  float segLen;
  float invLen;
  elapsed = 0.0f;
  do
  {
    step = pushTime - elapsed;
    step = (step < 0.02f) ? (step) : (0.02f);
    prev = line->head;
    period = line->period;
    node = prev->next;
    do
    {
      float weight = computeIdealLineWeight(node->distance, period, center, radius);
      if (weight > 0.0f)
      {
        {
          float dy = node->dirY - prev->dirY;
          float dx = node->dirX - prev->dirX;
          tmp[1].y = prev->dirY + (0.5f * dy);
          tmp[1].x = prev->dirX + (0.5f * dx);
        }
        {
          double dd = *((double *) (&tmp[1]));
          *((double *) (&tmp[2])) = dd;
        }
        {
          float oldx = tmp[2].x;
          tmp[2].x = tmp[2].y;
          tmp[2].y = -oldx;
          node->pushed += weight * step;
          node->x += tmp[2].x * (weight * step);
          node->y += tmp[2].y * (weight * step);
        }
      }
      cur = line->head;
      prev = node;
      node = node->next;
    }
    while (prev != cur);
    arcLen = 0.0f;
    do
    {
      next = cur->next;
      cur->dirX = next->x - cur->x;
      segDy = next->y - cur->y;
      cur->dirY = segDy;
      segLen = (float) mslSqrt((double) ((cur->dirX * cur->dirX) + (segDy * segDy)));
      if (0.01f > segLen)
      {
        segLen = 0.01f;
      }
      invLen = 1.0f / segLen;
      cur->dirX *= invLen;
      cur->dirY *= invLen;
      cur->distance = arcLen;
      next = cur->next;
      {
        float px;
        float py;
        py = cur->y - next->y;
        px = cur->x - next->x;
        tmp[0].y = py;
        tmp[0].x = px;
        cur->segLen = (float) mslSqrt((double) ((px * px) + (py * py)));
      }
      if (cur->segLen < 0.5f)
      {
        collapsed = 1;
      }
      segLen = cur->segLen;
      cur = cur->next;
      arcLen += segLen;
    }
    while ((cur != line->head) && (collapsed == 0));
    elapsed += step;
  }
  while ((elapsed < pushTime) && (collapsed == 0));
  return collapsed == 0;
}
#pragma pop

extern float lbl_805613A4;
#pragma push
#pragma processor 750
int fn_801388F4(void *arg0) {
    struct V { float x; float y; } v;
    void *p;
    float t;
    float prod1, prod2, sum;
    int result;
    v = *(struct V *)((char *)arg0 + 8);
    p = *(void **)((char *)arg0 + 0x14);
    t = (float)(-(double)v.x);
    prod2 = t * *(float *)((char *)p + 0xC);
    prod1 = v.y * *(float *)((char *)p + 8);
    v.x = v.y;
    v.y = t;
    sum = prod1 + prod2;
    result = 0;
    if (sum < 0.0f) result = 1;
    return result;
}
#pragma pop
/* Forwards an object and the three components of a vec3 (an IDEAL_EXT_POINT's
 * data at +0x8) to deformIdealLineAtPoint, which applies them to the object's line nodes. */
/* Forwards an object and an IDEAL_EXT_POINT's vec3 (pushTime, center, radius) to deformIdealLineAtPoint. */ void applyIdealLineExtPoint(void *line, float *point) { deformIdealLineAtPoint(line, point[0], point[1], point[2]); }

/* The two 32-bit words at the start of an IdealLineRes ('ILIN') resource.
 * They are byte-swapped in place when the resource came from a big-endian
 * file; the loader accepts ilsegSize 0x3C and resSize 0x30. */
typedef struct IdealLineHeader {
    unsigned int resSize;    /* +0x00, expected IDEAL_RES_RES_SIZE */
    unsigned int ilsegSize;  /* +0x04, expected IDEAL_RES_ILSEG_SIZE */
} IdealLineHeader;

/* Scratch area filled in by the resource manager while loading an IdealLineRes. */
typedef struct IdealResLoadInfo {
    unsigned char firstLoad;   /* +0x00 set on the first load of the resource */
    unsigned char swapEndian;  /* +0x01 set when the loaded bytes must be swapped */
    unsigned char pad[2];
    IdealLineHeader header;    /* +0x04 parsed (and possibly swapped) header words */
    int valid;                 /* +0x0C non-zero if the load succeeded */
    unsigned int version;      /* +0x10 resource version, expected IDEAL_RES_VERSION */
} IdealResLoadInfo;

#define IDEAL_RES_TAG 0x494C494E    /* 'ILIN' */
#define IDEAL_RES_VERSION 0x1E
#define IDEAL_RES_ILSEG_SIZE 0x3C
#define IDEAL_RES_RES_SIZE 0x30

#define sIdealSizeMismatchMsg lbl_8032BF20
#define sIdealBadVersionMsg lbl_8032BF70

extern void *getResourceData(int, int, unsigned int *, int *, void **, unsigned char *);
extern void releaseResource(void *);
extern void byteSwapIdealLineResource(void *);
extern void deformIdealLineExtPoints(void *);
extern int lookupLineInfo(int resourceName);
extern void Abend_Log(char *, ...);
extern char lbl_8032BF20[];
extern char lbl_8032BF70[];
#pragma dont_inline on
/* RealName: LoadIdealLineRes */
/* Load and validate the IdealLineRes ('ILIN') resource named `resourceName`:
 * check its version and header words, byte-swap it in place when needed, file
 * its name in the object cache and store the resulting handle at +0x28.
 * On any failed check the resource is released and 0 is returned. */
/* Load and validate the named 'ILIN' ideal-line resource: check version and header sizes, byte-swap in place when needed, cache its name/handle at +0x28, or release it and return 0 on any failed check. */ void *loadIdealLineResource(int resourceName) {
    IdealResLoadInfo info;
    void *res;
    int accepted;

    res = getResourceData(resourceName, IDEAL_RES_TAG, &info.version, &info.valid, (void **)&info.firstLoad, &info.swapEndian);
    if (res != 0) {
        accepted = 0;
        if (info.valid != 0) {
            if (info.version == IDEAL_RES_VERSION) {
                unsigned int ilsegSize = ((volatile unsigned int *)res)[1];
                unsigned int resSize = ((volatile unsigned int *)res)[0];
                info.header.ilsegSize = ilsegSize;
                info.header.resSize = resSize;
                if (info.swapEndian) {
                    unsigned char *p = (unsigned char *)&info.header.ilsegSize;
                    unsigned char *q = (unsigned char *)&info.header.resSize;
                    unsigned char waTmp0, wbTmp0, waTmp1, wbTmp1;
                    waTmp0 = p[0]; p[0] = p[3]; p[3] = waTmp0;
                    waTmp1 = p[1]; p[1] = p[2]; p[2] = waTmp1;
                    wbTmp0 = q[0]; q[0] = q[3]; q[3] = wbTmp0;
                    wbTmp1 = q[1]; q[1] = q[2]; q[2] = wbTmp1;
                }
                if (info.header.ilsegSize == IDEAL_RES_ILSEG_SIZE && info.header.resSize == IDEAL_RES_RES_SIZE) {
                    if (info.swapEndian) {
                        byteSwapIdealLineResource(res);
                        deformIdealLineExtPoints(res);
                    }
                    *(int *)((char *)res + 0x28) = lookupLineInfo(resourceName);
                    accepted = 1;
                } else {
                    Abend_Log(sIdealSizeMismatchMsg, info.header.ilsegSize, IDEAL_RES_ILSEG_SIZE, info.header.resSize, IDEAL_RES_RES_SIZE, info.swapEndian);
                }
            } else {
                Abend_Log(sIdealBadVersionMsg, info.version, IDEAL_RES_VERSION);
            }
        }
        if (!accepted) {
            releaseResource(res);
            res = 0;
        }
    }
    return res;
}
#pragma dont_inline reset

/* RealName: ReleaseCachedObjectRef_80138AD8 */
/* Release one cached-object reference: drop the cache-table ref (freeing at zero), releaseResource the object, and clear the slot. */ void releaseCachedObjectRef(void **objectSlot) {
    /* Release one reference to a cached object, free it, and clear the slot. */
    void *object = *objectSlot;
    CacheTable_releaseResource(*(int *)((char *)object + 0x28), object);
    releaseResource(*objectSlot);
    *objectSlot = 0;
}

/* Find the first IDEAL_EXT_TIMING extension record in the racing-line resource's list. */
/* Find the first timing extension record (type 0) in the IdealLineRes extension list, or 0 when there is none. */ void *findIdealExtTimingExt(void *res) {
    struct IdealResExt *ext = *(struct IdealResExt **)((char *)res + IDEAL_RES_EXT_LIST);
    void *result = 0;
    while (ext) {
        if (ext->type == IDEAL_EXT_TIMING) {
            result = ext;
            break;
        }
        ext = ext->next;
    }
    return result;
}

/* First road-object extension record (type 2) of the racing-line resource
 * `res`, or the next one after the record `prev` -- pass 0 to start at the
 * resource's own extension list.  Callers walk every one of them with
 * `for (ext = getNextRoadObjectExt(res, 0); ext; ext = getNextRoadObjectExt(res, ext))`.
 * Returns 0 when the list runs out. */
/* Return the next road-object (type 2) extension record after `prev` in the IdealLineRes list, or 0 when it runs out. */ void *getNextRoadObjectExt(void *res, void *prev) {
    struct IdealResExt *result;
    struct IdealResExt *ext;
    ext = prev != 0 ? ((struct IdealResExt *)prev)->next : 0;
    result = 0;
    ext = ext != 0 ? ext : *(struct IdealResExt **)((char *)res + IDEAL_RES_EXT_LIST);
    while (ext != 0) {
        if (ext->type == IDEAL_EXT_ROAD_OBJECTS) {
            result = ext;
            break;
        }
        ext = ext->next;
    }
    return result;
}

void recomputeLineLayoutIfChanged(void *resource, void *token) {
    /* Recompute the line node layout (recomputeLineNodeLayout) only when the two
       forwarded values differ; both are passed unchanged in registers to that
       tail call. */
    if (resource != token) {
        recomputeLineNodeLayout(resource, token);
    }
}

