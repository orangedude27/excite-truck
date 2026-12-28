# Untrimmed auto units in the 0x80034194 DSP/DVD dump break the whole-game link

# Two linked auto units carry a whole dump

The 0x80034194-0x8003A45C region (DSP task code + DVD error handling) was split into four auto units, and two of them still carry the *entire* original dump in their source, not just their own functions:

| source | unit .text range | state |
|---|---|---|
| `src/auto/text_80034194.c` | 0x80034194-0x80035C64 | 26/60 matched, **not linked** |
| `src/auto/text_800375A8.c` | 0x800375A8-0x8003773C (1 function, [onDiscHeaderReadComplete](../src/auto/text_800375A8.c "[[onDiscHeaderReadComplete]]")) | 1/1 matched, **linked** |
| `src/auto/text_80039424.c` | 0x80039424-0x8003998C (5 functions, [dvdCancelAll](../src/auto/text_80039424.c "[[dvdCancelAll]]"), [cbForCancel](../src/auto/text_80039424.c "[[cbForCancel]]"), ...) | 5/5 matched, **linked** |
| `src/auto/text_80039F3C.c` | 0x80039F3C-0x8003A45C (10 matched of 29, [\_\_DVDStoreErrorCode](../src/auto/text_80039F3C.c "[[__DVDStoreErrorCode]]"), ...) | **linked**, trimmed |

`text_800375A8.c` (~3600 lines) and `text_80039424.c` (~3630 lines) are near-identical copies of the same dump: identical bodies at identical line numbers, e.g. [DVDConvertEntrynumToPath](../src/auto/text_80034194.c "[[DVDConvertEntrynumToPath]]") at lines 1048/1048, [onBootDataReadComplete](../src/auto/text_80034194.c "[[onBootDataReadComplete]]") at 1308/1308, [dvdCancelAll](../src/auto/text_80039424.c "[[dvdCancelAll]]") at 3393/3392, `__DSP_boot_task` at 601/601. Because both units are linked, every symbol in the dump is defined twice and mwldeppc aborts with

```
multiply-defined: '__DVDHandleFatalCommandResult' in text_80039424.o
multiply-defined: 'fn_80035C64' in text_80039424.o
multiply-defined: '__DVDHandleError' in text_80039424.o   (and more, then "too many link errors")
```

# The correct shape is the trimmed unit

`text_80039F3C.c` is the same kind of auto unit but contains only the functions its own `.text` range owns (1285 lines); it links fine even with unmatched functions. So the fix is to reduce each of the two untrimmed files to the functions inside its own range, exactly like `text_80039F3C.c`, and drop the rest of the dump.

This is a source/build configuration fix, not a decompilation fix — it cannot be done from inside the judged-edit tools, because `edit_file`/`polish_function`/`make_readable` verify the *whole game* link, and a single-file trim still leaves the other file duplicating that file's own functions. Both trims (plus any other remaining duplicate family such as `usb_donor.o` / `btu_hcif.o` vs the auto text units) have to land together before the link succeeds.

# Consequence while the link fails

Every judged edit on a linked unit is rejected with "with your edit the game no longer builds byte for byte", listing these multiply-defined symbols. Readability work (comments, renames done via `polish_function`/`make_readable`) on linked units is blocked project-wide until the dump units are trimmed and the link is green again.
