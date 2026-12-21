// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int sEntryCount;
extern int sEntryCapacity;
struct Entry { int first; int second; int value; };
extern struct Entry sEntryTable[];
extern void fn_80128668(void *);
/* Deleting destructor for the global entry object: zeroes its three words, frees it through the ring allocator when shouldDelete > 0, and returns the object. */ void *deleteEntryObject(void *object, int shouldDelete) {
    /* Reset the object's three 32-bit fields to 0, then free it when
     * shouldDelete > 0 (deleting-destructor style helper). */
    if (object != 0) {
        if (object != 0) {
            ((int *)object)[0] = 0;
            ((int *)object)[1] = 0;
            ((int *)object)[2] = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(object);
    }
    return object;
}

/* Deleting destructor for the global object registered at lbl_804386A8+0x0C by initGlobalObjectLists: clears the object's three words and, when shouldDelete > 0, releases it through the C++ delete entry (MemFreeRing(ptr, 3)). */ void *destroyRegisteredGlobal(void *self, int shouldDelete) {
    /* Reset the object's three 32-bit fields to 0, then free it when
     * shouldDelete > 0 (deleting-destructor style helper). */
    if (self != 0) {
        if (self != 0) {
            ((int *)self)[0] = 0;
            ((int *)self)[1] = 0;
            ((int *)self)[2] = 0;
        }
        if (shouldDelete > 0)
            fn_80128668(self);
    }
    return self;
}

/* Reset the global key/value entry registry (table sEntryTable, live count sEntryCount) used by findEntryValue/addEntry/removeEntryByValue: zero the entry count and its companion counter sEntryCapacity. Called once while initializing the physics module. */
/* Resets the global entry registry: clears the live entry count and its capacity counter. */ void resetEntryRegistry(void) {
    sEntryCount = 0;
    sEntryCapacity = 0;
}

/* No-op stub. */
/* No-op hook called during physics module teardown (shutdownPhysicsModule). */ void noopPhysicsShutdownHook(void) {

}

#pragma scheduling invalid_target
/* Look up the global entry registry for an entry whose (first, second) key pair
   matches, returning its value, or 0 if no entry matches. */
/* Look up sEntryTable for an entry whose (first, second) key pair matches; return its value, or 0 if none. */ int findEntryValue(int first, int second) {
    struct Entry *entry = sEntryTable;
    int count = sEntryCount;
    int i;
    for (i = 0; i < count; entry++, i++) {
        if (first == entry->first && second == entry->second)
            return sEntryTable[i].value;
    }
    return 0;
}
#pragma scheduling on
/* Append an entry to the global registry (sEntryTable) pairing object with its (key, subKey) lookup pair (stored in the entry's first/second fields), then advance the live count. */ void addEntry(int object, int key, int subKey)
{
    sEntryTable[sEntryCount].second = subKey;
    sEntryTable[sEntryCount].first = key;
    sEntryTable[sEntryCount].value = object;
    sEntryCount++;
}
/* Remove the first entry whose value matches, swapping the last entry into the vacated slot. */ void removeEntryByValue(unsigned int arg0)
{
  int i;
  int count;
  struct Entry *entry = sEntryTable;
  struct Entry *base = entry;
  for (i = 0; i < (count = sEntryCount);)
  {
    if (((unsigned int) entry->value) == arg0)
    {
      int off;
      off = (count - 1) * 12;
      count--;
      sEntryCount = count;
      entry->first = *((int *) (((char *) base) + off));
      entry->second = *((int *) ((((char *) base) + off) + 4));
      entry->value = *((int *) ((((char *) base) + off) + 8));
    }
    else
    {
      entry++;
      i++;
    }
  }

}

