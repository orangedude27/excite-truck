// memcard — memory-card saves ("memcard: writing file", mcs_data).
// Recovered TU window 0x802E6B50..0x802E72B0 (see docs/attribution_analysis.md).
// Static-init thunk registerStaticDtorRecord8055FFB8 (+ .ctors slot 0x802ED608) remains in
// auto/text_802E72B0_.c pending a promotion pass.
extern void *memcpy(void *, const void *, unsigned long);
extern int lbl_8055FFC8;
/* The buffer printed as "%s" by the "chunk: %s (%x) %d bytes" log: the 4-byte
 * chunk ID followed by a NUL.  The symbol itself is a project placeholder. */
#define chunkIdString lbl_8055FFC8
extern unsigned char gMemCardChunkTable[];
extern int gMemCardChunkCount;
extern unsigned char gMemCardReady;
extern unsigned char gMemCardError;
extern void *memset(void *, int, unsigned long);
extern void *writeMemCardSaveImage(void);
extern int Abend_Log(const char *, ...);
extern char memcardChunkLogFormat[];
extern int lbl_8055D200;
extern void *taggedMemAlloc(void *, int);
extern void freeRingAllocBlock(void *);
extern unsigned int computeCRC32(void *, int);
extern void *nandBeginWrite(int, void *, int);
extern int getMemCardSaveImageSize(void);
extern int findMemCardChunk(unsigned int, unsigned int, int);
extern int rmemcardReadFile(void *, void *, int);
extern unsigned int sBadChunkFormatMsg[];
void resetMemCardChunks(void) {
    #pragma scheduling invalid_target
    /* Clear all registered save chunk records and reset the memory-card
       status flags: chunk count to zero, ready true, error false. */
    memset(gMemCardChunkTable, 0, 0xC8);
    gMemCardChunkCount = 0;
    gMemCardReady = 1;
    gMemCardError = 0;
}
#pragma scheduling on
/* Memory-card module shutdown hook, the counterpart of resetMemCardChunks (run from the
 * NAND-save teardown NandSaveShutdown).  The module owns no allocation, so there is
 * nothing to release here. */
/* Memory-card module shutdown hook (counterpart of resetMemCardChunks); the module owns no allocation, so nothing is released. */ void MemCardShutdown(void) {}

/* Formats a 4-byte memcard chunk ID (e.g. 'MCSH') as a NUL-terminated string
 * in the static chunkIdString buffer, for the "chunk: %s" registration log. */
/* Format a 4-byte memcard chunk ID (e.g. 'MCSH') as a NUL-terminated string in the static chunkIdString buffer, for the "chunk: %s" registration log. */ void *MemcardFormatChunkId(int chunkId) {
    int id = chunkId;
    ((unsigned char *)&chunkIdString)[4] = 0;
    memcpy(&chunkIdString, &id, 4);
    return &chunkIdString;
}

#pragma dont_inline on
extern void Abend_Panic(const char *, ...);
extern char memcardCookieDupPanicFormat[];
#pragma dont_inline on
#pragma scheduling invalid_target
#pragma push
#pragma use_lmw_stmw off
/* Register a memcard chunk record: log its id/type/size, then panic (Abend_Panic
 * aborts) if a record with this cookie id is already in the table; otherwise append
 * a new 0x14-byte record {id, type, addr, size, callback} and bump the record count. */
/* Register a memcard chunk record {id,type,addr,size,callback} in the table; panic if the cookie id is duplicated. */ void MemcardRegisterChunk(unsigned int cookieId, unsigned int recordType, unsigned int recordAddr, unsigned int recordSize, unsigned int recordCallback) {
    #define gChunkTable gMemCardChunkTable
    #define gChunkCount gMemCardChunkCount
    unsigned char *chunk;
    int index;
    int count;

    Abend_Log(memcardChunkLogFormat, MemcardFormatChunkId(cookieId), recordType, recordSize);
    chunk = gChunkTable;
    index = 0;
    goto loop_check;
loop_body:
    if (cookieId == *(unsigned int *)chunk)
        Abend_Panic(memcardCookieDupPanicFormat, cookieId);
    chunk += 0x14;
    index++;
loop_check:
    if (index < gChunkCount)
        goto loop_body;

    count = gChunkCount;
    chunk = gChunkTable + count * 0x14;
    *(unsigned int *)(chunk + 0) = cookieId;
    *(unsigned int *)(chunk + 4) = recordType;
    *(unsigned int *)(chunk + 8) = recordAddr;
    *(unsigned int *)(chunk + 0xC) = recordSize;
    gChunkCount = count + 1;
    *(unsigned int *)(chunk + 0x10) = recordCallback;
    #undef gChunkCount
    #undef gChunkTable
}
#pragma pop
#pragma scheduling on
#pragma dont_inline off

/* No-op second memory-card hook: called with flag 1 at the start of the save
 * flow (beginSaveGameFlow), between memCardPreReadHook and the MCSH load loadMemCardSaveData. */
/* No-op second memory-card hook: called with flag 1 at the start of the save flow (beginSaveGameFlow), between memCardPreReadHook and loadMemCardSaveData. */ void memCardSyncHook(void) {}

#pragma use_lmw_stmw off
int loadMemCardSaveData(void)
{
  char *messages = memcardChunkLogFormat;
  unsigned char *allocation;
  int size;
  int payloadSize;
  unsigned char flags[10];
  int success;
  int readError;
  int i;
  int __repair_phase_i;
  unsigned char *dataIt;
  int result;
  unsigned char *desc;
  unsigned char *descIt;
  unsigned char *slot;
  unsigned char *flagIt;
  void (*callback)(int);
  size = getMemCardSaveImageSize();
  payloadSize = size - 0x20D0;
  allocation = (unsigned char *) taggedMemAlloc(messages + 0x40, size);
  memset(allocation, 0, 0x20D0);
  memset(allocation + 0x20D0, 0, payloadSize);
  flags[0] = 0; flags[1] = 0; flags[2] = 0; flags[3] = 0; flags[4] = 0;
  flags[5] = 0; flags[6] = 0; flags[7] = 0; flags[8] = 0; flags[9] = 0;
  success = 0;
  readError = 0;
  if (rmemcardReadFile((void *) lbl_8055D200, allocation, size) == 0)
  {
    Abend_Log(messages + 0x50);
    readError = 1;
  }
  else
  {
    size = *((int *) (allocation + 0x204C));
    if (size != payloadSize)
    {
      Abend_Log(messages + 0x68, size, payloadSize);
    }
    else
      if (((((*((unsigned int *) (allocation + 0x2040))) != 0x4D435348) || ((*((unsigned int *) (allocation + 0x2044))) != 4)) || ((*((unsigned int *) (allocation + 0x2048))) != 0x20D0)) || (((unsigned int) size) != ((unsigned int) payloadSize)))
    {
      Abend_Log(messages + 0x88);
      Abend_Log(messages + 0xB0, *((unsigned int *) (allocation + 0x2040)), *((unsigned int *) (allocation + 0x2044)), *((unsigned int *) (allocation + 0x2048)), *((unsigned int *) (allocation + 0x204C)));
      Abend_Log(messages + 0xC4, payloadSize);
    }
    else
    {
      result = ((unsigned int (*)(void *)) computeCRC32)(allocation + 0x20D0);
      if (result != (*((unsigned int *) (allocation + 0x2050))))
      {
        Abend_Log(messages + 0xD4, result);
      }
      else
      {
        desc = allocation + 0x2058;
        descIt = desc;
        dataIt = allocation + 0x20D0;
        success = 1;
        i = 0;
        goto first_check;
        first_body:
        if (findMemCardChunk(*((unsigned int *) (descIt + 0)), *((unsigned int *) (descIt + 4)), *((int *) (descIt + 8))) < 0)
        {
          success = 0;
        }

        descIt += 0xC;
        i++;
        first_check:
        if (i < (*((int *) (allocation + 0x2054))))
        {
          goto first_body;
        }

        if (success != 0)
        {
          descIt = desc;
          i = 0;
          goto second_check;
          second_body:
          __repair_phase_i = findMemCardChunk(*((unsigned int *) (descIt + 0)), *((unsigned int *) (descIt + 4)), *((int *) (descIt + 8)));

          if (__repair_phase_i >= 0)
          {
            (&flags[0])[__repair_phase_i] = 1;
            slot = gMemCardChunkTable + (__repair_phase_i * 0x14);
            callback = *((void (**)(int)) (slot + 0x10));
            if (callback != 0)
            {
              callback(0);
            }
            memcpy(*((void **) (slot + 8)), dataIt, *((unsigned int *) (slot + 0xC)));
            callback = *((void (**)(int)) (slot + 0x10));
            if (callback != 0)
            {
              callback(1);
            }
          }
          else
          {
            success = 0;
          }
          {
            unsigned int amount = *((unsigned int *) (descIt + 8));
            i++;
            descIt += 0xC;
            dataIt += amount;
          }
          second_check:
          if (i < (*((int *) (allocation + 0x2054))))
          {
            goto second_body;
          }

        }
      }
    }
  }
  freeRingAllocBlock(allocation);
  if (success == 0)
  {
    int anyMissing = 0;
    int scanCount;
    flagIt = flags;
    scanCount = gMemCardChunkCount;
    while (scanCount > 0)
    {
      if ((*flagIt) == 0)
      {
        anyMissing = 1;
      }
      flagIt++;
      scanCount--;
    }

    if (anyMissing != 0)
    {
      slot = gMemCardChunkTable;
      __repair_phase_i = 0;
      while (__repair_phase_i < gMemCardChunkCount)
      {
        callback = *((void (**)(int)) (slot + 0x10));
        if (callback != 0)
        {
          callback(2);
        }
        slot += 0x14;
        __repair_phase_i++;
      }

    }
    if (readError == 0)
    {
      Abend_Log(messages + 0xF8);
    }
    else
    {
      writeMemCardSaveImage();
    }
  }
  return 0;
}
extern char lbl_8034D6B8[];
extern char lbl_8034D784[];
#pragma push
#pragma use_lmw_stmw off
/* Build a memory-card save image in MCSH format from the registered 0x14-byte save
 * entries (gMemCardChunkTable): lay out the header, copy each chunk's payload, compute the
 * header checksum, write the image through the NAND save helper, then free it. */
void *writeMemCardSaveImage(void) {
    register unsigned char *saveEntry;
    register unsigned char *descriptor;
    register int entryIndex;
    register int imageSize = getMemCardSaveImageSize();
    register unsigned char *saveImage;
    register unsigned char *dataDest;
    unsigned int entrySize;
    void (*entryCallback)(int);
    void *writeResult;
    saveImage = (unsigned char *)taggedMemAlloc(lbl_8034D6B8, imageSize);
    memset(saveImage, 0, 0x20D0);
    *(unsigned int *)(saveImage + 0x2040) = 0x4D435348; /* 'MCSH' */
    *(unsigned int *)(saveImage + 0x2044) = 4;
    *(unsigned int *)(saveImage + 0x2048) = 0x20D0;
    *(unsigned int *)(saveImage + 0x204C) = imageSize - 0x20D0;
    *(unsigned int *)(saveImage + 0x2054) = gMemCardChunkCount;
    memset(saveImage + 0x20D0, 0, imageSize - 0x20D0);
    dataDest = saveImage + 0x20D0;
    saveEntry = gMemCardChunkTable;
    descriptor = saveImage + 0x2058;
    entryIndex = 0;
    goto loop_check;
loop_body:
    *(unsigned int *)(descriptor + 0) = *(unsigned int *)(saveEntry + 0);
    *(unsigned int *)(descriptor + 4) = *(unsigned int *)(saveEntry + 4);
    *(unsigned int *)(descriptor + 8) = *(unsigned int *)(saveEntry + 0xC);
    entryCallback = *(void (**)(int))(saveEntry + 0x10);
    if (entryCallback != 0)
        entryCallback(3);
    memcpy(dataDest, *(void **)(saveEntry + 8), *(unsigned int *)(saveEntry + 0xC));
    entryCallback = *(void (**)(int))(saveEntry + 0x10);
    if (entryCallback != 0)
        entryCallback(4);
    entrySize = *(unsigned int *)(saveEntry + 0xC);
    entryIndex++;
    dataDest += entrySize;
    saveEntry += 0x14;
    descriptor += 0xC;
loop_check:
    if (entryIndex < gMemCardChunkCount)
        goto loop_body;
    *(unsigned int *)(saveImage + 0x2050) =
        computeCRC32(saveImage + 0x20D0, *(unsigned int *)(saveImage + 0x204C));
    Abend_Log(lbl_8034D784, (imageSize + 0x1FFF) / 0x2000, imageSize);
    writeResult = nandBeginWrite(lbl_8055D200, saveImage, imageSize);
    freeRingAllocBlock(saveImage);
    return writeResult;
}
#pragma pop

/* Public "save now" entry point: builds the MCSH memory-card image from the
 * registered save records and writes it to the card (writeMemCardSaveImage). */
/* Public "save now" entry point: builds the MCSH memory-card image from the registered save records and writes it via writeMemCardSaveImage. */ void saveGameNow(void) { writeMemCardSaveImage(); }

/* Hook run before every read of the save image from the memory card (with
 * loadMemCardSaveData) and once during bootstrap: there is nothing to flush or cancel
 * before a read in this build, so it does nothing. */
/* Memory-card module shutdown hook (counterpart of resetMemCardChunks); the module owns no allocation, so nothing is released. */ void memCardPreReadHook(void) {}

#pragma scheduling reset
/* Return the memory-card save image size: the 0x20D0-byte header plus the data
 * size of every registered chunk, rounded up to a 0x2000-byte block boundary. */
int getMemCardSaveImageSize(void) {
    struct Chunk { unsigned char pad[0xC]; int dataSize; unsigned char tail[4]; };
    int total = 0x20D0;
    int i;
    for (i = 0; i < gMemCardChunkCount; i++) {
        total += ((struct Chunk *)gMemCardChunkTable)[i].dataSize;
    }
    return (total + 0x1FFF) & 0xFFFFE000;
}
/* Find the index of the memory-card chunk entry matching (chunkId, chunkFormat,
 * chunkSize); if the id matches but the format or size differs, log a "bad chunk
 * format" message and return -1. */
int findMemCardChunk(unsigned int chunkId, unsigned int chunkFormat, int chunkSize) {
    unsigned char *chunkEntry = gMemCardChunkTable;
    int chunkCount = gMemCardChunkCount;
    int chunkIndex = 0;
    while (chunkCount > 0) {
        if (*(unsigned int *)chunkEntry == chunkId) {
            if (*(unsigned int *)(chunkEntry + 4) != chunkFormat || *(int *)(chunkEntry + 0xC) != chunkSize) {
                Abend_Log((const char *)sBadChunkFormatMsg, chunkId);
                return -1;
            }
            return chunkIndex;
        }
        chunkEntry += 0x14;
        chunkIndex++;
        chunkCount--;
    }
    return -1;
}

#pragma scheduling on

