// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern unsigned int gBootOptionMask;
extern int strlen(const char *);
extern int strncmp(const char *, const char *, unsigned int);
extern unsigned char __current_locale[];
#pragma use_lmw_stmw off
char *findWordStartMatch(const char *s, const char *needle)
{
  register const char *nd = needle;
  register char *p = (char *) s;
  register void *tableRoot;
  register char *result = 0;
  register unsigned char byte;
  register int c;
  register int flag;
  unsigned char *new_var;
  const unsigned short *table;
  byte = strlen(nd);
  tableRoot = *((void **) (__current_locale + 0x38));
  goto candidate;
  main_loop:
  p++;

  candidate:
  byte = *p;

  if (((signed char) byte) == 0)
  {
    c = (signed char) byte;
    goto try_match;
  }
  flag = 0;
  if (((signed char) byte) < 0)
  {
    goto first_set;
  }
  if ((byte ^ 0) < 0x100)
  {
    goto first_check;
  }
  new_var = ((unsigned char *) tableRoot) + 8;
  first_set:
  flag = 1;

  first_check:
  if (flag != 0)
  {
    flag = 0;
    goto first_done;
  }

  table = *((const unsigned short **) new_var);
  flag = table[c] & 0x100;
  first_done:
  if (flag != 0)
  {
    goto main_loop;
  }

  try_match:
  if (strncmp(p, nd, byte) == 0)
  {
    result = p;
    goto done;
  }

  if (((signed char) byte) == 0)
  {
    goto done;
  }
  goto scan_loop;
  scan_advance:
  p++;

  scan_loop:
  byte = *p;

  c = (signed char) byte;
  if (c == 0)
  {
    goto candidate;
  }
  flag = 0;
  if (c < 0)
  {
    goto second_set;
  }
  if (c < 0x100)
  {
    goto second_check;
  }
  second_set:
  flag = 1;

  second_check:
  if (flag)
  {
    flag = 0;
    goto second_done;
  }

  table = *((const unsigned short **) new_var);
  flag = table[c] & 0x100;
  second_done:
  if (flag)
  {
    goto candidate;
  }

  goto scan_advance;
  done:
  return result;

}
#pragma use_lmw_stmw reset
extern unsigned char lbl_802FD528[];
extern char *findWordStartMatch(const char *, const char *);
extern unsigned char lbl_802FD528[];
extern char *findWordStartMatch(const char *, const char *);
#pragma scheduling invalid_target
#pragma optimize_for_size on
#pragma use_lmw_stmw off
#pragma unroll off
/* Parse the boot/command-line option string `bootOptions` against the option table
 * at lbl_802FD528 ({const char *name; unsigned mask; handler}): set each matched
 * option's bit in gBootOptionMask, and for options with a handler copy the text
 * after "name:" into a 256-byte buffer (validating characters against the locale's
 * 0x100 table) and call the handler. Bits 0x20/0x24 imply bit 0 at the end. */
void parseBootOptions(const char *bootOptions) {
    register unsigned int *entry;
    register char *result;
    register const char *name;
    register unsigned char *input;
    register unsigned char *localeBase;
    register unsigned int clearCount = 0x20;
    char buffer[256];
    register unsigned int *clear;
    register char *src;
    register int count;
    register char *dst;
    unsigned int i;
    register int c;
    int flag;
    void *tableRoot;
    const unsigned short *table;
    unsigned int *temp;
    gBootOptionMask = 0;
    temp = (unsigned int *)lbl_802FD528;
    entry = temp;
    input = (unsigned char *)bootOptions;
    localeBase = __current_locale;
    while (entry[0] != 0) {
        result = findWordStartMatch((const char *)input, (const char *)entry[0]);
        if (result != 0) {
            gBootOptionMask |= entry[1];
            if (entry[2] != 0) {
                clear = (unsigned int *)((char *)buffer - 4);
                for (i = 0; i < clearCount; i++) {
                    clear[1] = 0;
                    clear += 2;
                    clear[0] = 0;
                }
                name = (const char *)entry[0];
                if (result[strlen(name)] == ':') {
                    src = result + strlen(name);
                    dst = buffer;
                    count = 0x100;
                    src++;
                    goto copy_chars;
copy_limit:
                    count--;
                    if (count > 0)
                        goto copy_chars;
                    dst[-1] = 0;
                    goto copy_done;
copy_chars:
                    c = (unsigned char)*src++;
                    *dst++ = (char)c;
                    if ((signed char)c != 0)
                        goto copy_limit;
copy_done:
                    dst = buffer;
                    tableRoot = *(void **)(localeBase + 0x38);
                    goto scan_read;
scan_next:
                    dst++;
scan_read:
                    c = (signed char)*dst;
                    if (c == 0)
                        goto scan_stop;
                    flag = 0;
                    if (c < 0)
                        goto invalid_char;
                    if (c < 0x100)
                        goto valid_char;
invalid_char:
                    flag = 1;
valid_char:
                    if (flag != 0) {
                        flag = 0;
                        goto checked_char;
                    }
                    table = *(const unsigned short **)((char *)tableRoot + 8);
                    flag = table[c] & 0x100;
checked_char:
                    if (flag == 0)
                        goto scan_next;
scan_stop:
                    *dst = 0;
                }
                ((void (*)(char *))entry[2])(buffer);
            }
        }
        entry += 3;
    }
    if (gBootOptionMask & 0x24)
        gBootOptionMask |= 1;
}
/* Return bit 0 of the locale/language flag word assembled by parseBootOptions. */
/* True when boot-option flag bit 0 (the direct-to-track/debug-seed option) is set by parseBootOptions. */ int isDirectToTrackOptionSet(void) { return gBootOptionMask & 1; }

/* True when the "-model_test" boot option (gBootOptionMask bit 1) is set. */ int isModelTestOptionSet(void) {
    /* Return bit 1 of the parsed command-line option mask: the "-model_test" flag set by parseBootOptions. */
    return (gBootOptionMask >> 1) & 1;
}

/* True when the "-pa_test" boot option (gBootOptionMask bit 2) is set by parseBootOptions. */
int isPaHintOptionSet(void) { return (gBootOptionMask >> 2) & 1; }

/* Return bit 3 of the startup-option flag word built by parseBootOptions: nonzero when the "-no_sound" switch is active. */
int isNoSoundOptionSet(void) { return (gBootOptionMask >> 3) & 1; }

/* Return bit 6 of the locale/language flag word assembled by parseBootOptions. */
/* True when the GX test boot option (gBootOptionMask bit 6) is set. */ int isGxTestOptionSet(void) { return (gBootOptionMask >> 6) & 1; }

/* Return bit 7 of the locale/language flag word assembled by parseBootOptions. */
/* True when the "-profile" boot option (gBootOptionMask bit 7) is set. */ int isProfileOptionSet(void) { return (gBootOptionMask >> 7) & 1; }

/* Return bit 8 of the locale/language flag word assembled by parseBootOptions. */
/* True when the "-car_image" boot option (gBootOptionMask bit 8) is set by parseBootOptions. */ int isCarImageOptionSet(void) { return (gBootOptionMask >> 8) & 1; }

/* Return bit 12 of the locale/language flag word assembled by parseBootOptions. */
/* True when the "-car_icon" boot option (gBootOptionMask bit 12) is set by parseBootOptions. */ int isCarIconOptionSet(void) { return (gBootOptionMask >> 12) & 1; }

/* Return bit 9 of the locale/language flag word assembled by parseBootOptions. */
/* True when the "-widescreen" boot option (gBootOptionMask bit 9) is set by parseBootOptions. */ int isWidescreenOptionSet(void) { return (gBootOptionMask >> 9) & 1; }

/* Return bit 10 of the locale/language flag word assembled by parseBootOptions. */
/* True when the "-e3_demo" boot option (gBootOptionMask bit 10, 0x400) is set by parseBootOptions; runMenuLoopFrame then enters E3/kiosk demo mode instead of the regular attract demo. */ int isE3DemoOptionSet(void) { return (gBootOptionMask >> 10) & 1; }

