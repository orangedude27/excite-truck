int binarySearchTable(int key, int table, unsigned int count, unsigned int elementSize, int (*compare)()) {
    /* Binary-searches the sorted table at table (count entries of elementSize
     * bytes) for the entry matching key, using compare; returns the entry
     * pointer, table itself on the first probe, or 0. */
    int *entry;
    unsigned int low;
    unsigned int high;
    unsigned int mid;
    int result;
    if (key == 0 || table == 0 || count == 0 || elementSize == 0 || compare == 0)
        return 0;
    result = compare();
    if (result == 0)
        return table;
    if (result < 0)
        return 0;
    high = count - 1;
    low = 1;
    while (low <= high) {
        mid = (low + high) >> 1;
        entry = (int *)(table + elementSize * mid);
        result = compare(key, entry);
        if (result == 0)
            return (int)entry;
        if (result < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return 0;
}
