# VF path splitting: drive prefix, tokens and wildcards

The Revolution SDK's VFiPF path layer stores paths in `PF_STR` buffers and walks them token by token. Two small wrappers expose the drive/directory split used by the file-system code:

- [vfPathSplitDriveAndName](../src/revolution/VF/pf_path_donor.c "[[vfPathSplitDriveAndName]]") (`fn_800B36C4` at 0x800B36C4) is a two-instruction wrapper around [VFiPFPATH\_SplitDriveAndName](../src/auto/text_800AC4AC.cpp "[[VFiPFPATH_SplitDriveAndName]]") that passes `allowWildcards = 0`: `'*'`/`'?'` in the path are rejected.
- [vfPathSplitDriveAndNameAllowWildcards](../src/auto/text_800B36CC.cpp "[[vfPathSplitDriveAndNameAllowWildcards]]") is the twin that passes `1`, so wildcard patterns split cleanly.

Callers use both as three-argument functions; the wrappers hardcode the fourth flag.

`VFiPFPATH_SplitDriveAndName(path, outDir, outName, allowWildcards)`:

1. Re-initializes `outDir` (and `outName` when non-null) with the character encoding taken from `path` (`getStrPosCode`) and clears both to the empty string.
2. If the path starts with a drive prefix, it compares the first character against `':'` (`sColonChar`) and, when it matches, moves the string position past the two-character `X:` prefix.
3. Iterates the remaining path with [VFiPFPATH\_GetNextTokenOfPath](../src/revolution/VF/pf_path_donor.c "[[VFiPFPATH_GetNextTokenOfPath]]"), keeping the last token whose end offset is within the path length ([pathTokenStrLen](../src/revolution/VF/pf_str_donor.c "[[pathTokenStrLen]]") measures tokens). A first token that is empty, or a token that runs past the end, fails with result `2`.
4. Writes the directory extent (start offset plus the end of the directory portion) into `outDir` and copies the final token word-for-word into `outName`.

So for a path like `SD:\data\file.bin`, `outDir` receives `SD:\data\` and `outName` receives `file.bin` (as a `PF_STR`), and the wildcard flag decides whether `*`/`?` characters abort the split with an error instead of being treated as literal token characters.

The SDK alias header maps the old name: `#define VFiPFPATH_SplitPath vfPathSplitDriveAndName` (include/rvl_sdk/RVL_SDK/revolution/vf/vf_et_aliases.h).
