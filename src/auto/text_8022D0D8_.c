// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

/* Reset a double-NUL-terminated string list to empty by writing its two NUL terminators. */ void clearStringList(void* list) {
    /* Reset a double-NUL-terminated string list to empty by writing its two NUL terminators. */
    ((signed char*)list)[1] = 0;
    ((signed char*)list)[0] = 0;
}

extern unsigned int strlen(const char *);
#pragma push
#pragma scheduling invalid_target
/* Append suffix past the first entry of a double-NUL-terminated string list, clamped to capacity. */ void appendSuffixToStringList(unsigned char *buffer, int capacity, unsigned char *suffix) {
    unsigned char *cursor = buffer;
    int remaining = capacity;
    int copyRemaining;
    unsigned char *write;
    int len;
    /* Append suffix to the end of a double-NUL-terminated buffer within capacity. */
    while ((signed char)*cursor != 0) {
        do {
            cursor++;
            remaining--;
        } while ((signed char)*cursor != 0);
        cursor++;
        remaining--;
    }
    if (remaining > 0) {
        write = cursor;
        copyRemaining = remaining;
        while ((signed char)(*write++ = *suffix++) != 0) {
            if (--copyRemaining <= 0) {
                write[-1] = 0;
                break;
            }
        }
        len = strlen((const char *)cursor) + 1;
        remaining -= len;
        if (remaining >= 1) {
            cursor[len] = 0;
        } else {
            *(cursor + len - 2) = 0;
        }
    }
}
#pragma pop
/* Count the NUL-terminated strings in a double-NUL-terminated string list (stops at the empty string that ends the list). */
int countStringListEntries(unsigned char *list) {
    int count;
    unsigned char *cursor;
    unsigned char c;

    cursor = list;
    count = 0;
    do {
        count += 1;
    loop_2:
        c = *cursor;
        cursor += 1;
        if ((signed char)c != 0) {
            goto loop_2;
        }
    } while ((signed char)*cursor != 0);
    return count;
}

