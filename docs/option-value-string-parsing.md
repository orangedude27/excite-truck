# Option value string parsing

# Option value string parsing

Options are stored as text; when the option system reads a value it converts the
string to a number with a small chain of helpers (all in the options unit near
[optionStringToInt](../src/auto/text_80133010_.c "[[optionStringToInt]]")):

- [skipLeadingWhitespace](../src/auto/text_80133010_.c "[[skipLeadingWhitespace]]") advances past characters the active locale's ctype
  map flags as space (mask `0x100`), stopping at NUL or the first non-space
  character.
- [optionStringToInt](../src/auto/text_80133010_.c "[[optionStringToInt]]") trims the string, and if it starts with a digit or `-`
  parses it with `atoi`; any other text is handed to `optionStringToBool` and
  its 0/1 result is returned.
- [optionStringToBool](../src/auto/text_80133010_.c "[[optionStringToBool]]") returns nonzero when the trimmed string is a nonzero
  integer (ctype digit mask `8`) or the word "yes" (case-insensitive
  `stricmp` against `sOptionYes`).

The ctype tables come from the locale component at `__current_locale + 0x38`
(the same trick `opt_isdigit` uses). The callers `setStringOption` and
`readOptionsFile` feed option-file text through these helpers.

Note the locale dependence: whitespace and digit recognition follow the current
locale's ctype map, not ASCII alone.
