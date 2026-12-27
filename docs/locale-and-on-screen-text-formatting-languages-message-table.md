# Locale and on-screen text formatting: languages, message table, number/time/ordinal formatting

# Locale and on-screen text formatting

This unit (`src/auto/text_8012FAB8_.c`) is the game's Locale module plus the
helpers that turn numbers and times into the text the HUD draws.

## Languages and message loading

Two languages are supported (`localeLanguages`: English `usenglish.res`,
Japanese `japanese.res`, each a 12-byte entry: resource archive name, display
name, flag art). [setLanguage](../src/auto/text_8012FAB8_.c "[[setLanguage]]") picks one by numeric index (via `atoi`) or by
matching the name against the table, storing the result in
`currentLanguageIndex`.

[initializeLocaleFormat](../src/auto/text_8012FAB8_.c "[[initializeLocaleFormat]]") loads the current language, then copies seven
number-format records (each: scale factor, short suffix, long suffix) plus a
comma-decimal flag from the loaded resource into the runtime format block at
`gLocaleInfo`, and sets the decimal separator to `,` or `.` from that flag.

[loadLanguageResource](../src/auto/text_8012FAB8_.c "[[loadLanguageResource]]") releases any loaded archive ([releaseCurrentLocale](../src/auto/text_8012FAB8_.c "[[releaseCurrentLocale]]")),
queues the language's resource set, pulls the `LANG` table out of the string
pool's resource area, copies it into the locale data block
(`sLocaleDataBlock`, whose `msgTable` pointer at +4 then points at the copied
table), byte-swapping it when it arrived big-endian (`status == 1`), and
finally calls [refreshMessageCache](../src/auto/text_8012FAB8_.c "[[refreshMessageCache]]"). [shutdownLocaleData](../src/auto/text_8012FAB8_.c "[[shutdownLocaleData]]") reverses
everything.

## Message lookup and the lazy cache

[findLocaleMessageText](../src/auto/text_8012FAB8_.c "[[findLocaleMessageText]]") scans the loaded table (count at `+0x40`, key/value
pairs of 8 bytes at `+0x44`/`+0x48`) with `stricmp` and returns the message id
or 0. [getLocalizedText](../src/auto/text_8012FAB8_.c "[[getLocalizedText]]") wraps it, substituting the literal `"???"`
(`lbl_80559B00`) for a miss; [lookupMessageId](../src/auto/text_8012FAB8_.c "[[lookupMessageId]]") returns the raw id so callers
can test key existence.

UI strings are cached lazily: [initLocalizedMessage](../src/auto/text_8012FAB8_.c "[[initLocalizedMessage]]") starts an entry with the
key, a null text and stamp `~cacheGeneration`; [resolveLocalizedMessage](../src/auto/text_8012FAB8_.c "[[resolveLocalizedMessage]]")
fills in the text (or falls back to the raw key) and stamps it with the current
generation; [bumpCacheGeneration](../src/auto/text_8012FAB8_.c "[[bumpCacheGeneration]]") invalidates every entry at once (on language
change). [refreshMessageCache](../src/auto/text_8012FAB8_.c "[[refreshMessageCache]]") resolves the fixed set of cache slots into the
`messageStrings` pool.

## Number formatting

[formatIntWithCommas](../src/auto/text_8012FAB8_.c "[[formatIntWithCommas]]") writes an integer as comma-grouped decimal into a
buffer, laying digits out backwards from one past the field end, a comma every
three digits, `-` when negative, a NUL at offset 1 and control byte 1 at the
field start (the renderer's "number follows" marker). [formatGroupedInt](../src/auto/text_8012FAB8_.c "[[formatGroupedInt]]") is
a tail-call thunk to it; [formatScoreText](../src/auto/text_8012FAB8_.c "[[formatScoreText]]") uses it for scores below 1000 and
falls back to the localized `"Locale:OUT_OF_BOUNDS_SCORE"` string above that.

[formatLocaleNumber](../src/auto/text_8012FAB8_.c "[[formatLocaleNumber]]") (body `fn_801305C4`) formats a float scaled by the
current language's format record, appending the record's short or long unit
suffix per `suffixKind`. [writeTextNumber](../src/auto/text_8012FAB8_.c "[[writeTextNumber]]") emits control code `0x01` plus a
plain decimal via `boundedSprintf`. [formatOrdinalText](../src/auto/text_8012FAB8_.c "[[formatOrdinalText]]") renders "21st"-style
text: [getOrdinalText](../src/auto/text_8012FAB8_.c "[[getOrdinalText]]") returns the localized suffix (values 10–19 use
`"Ordinal:TENTH"`, otherwise the last digit's key), and the caller skips its
leading digit because the strings carry the number first.

## Time formatting

[formatTime](../src/auto/text_8012FAB8_.c "[[formatTime]]") formats seconds at a precision level (0=hours .. 4=hundredths),
building an intermediate string with `boundedSprintf` and the `time_append*`
helpers, then mapping each separator character through the 13-entry
`sTimeSepTable` so separators localize per language. The invalid-time sentinel
(`-sTimeInvalidSentinel`) prints the localized empty string
(`sEmptyTimeStringKey`). [formatTenthsTime](../src/auto/text_8012FAB8_.c "[[formatTenthsTime]]") is the level-3 wrapper.
[localizeDecimalSeparator](../src/auto/text_8012FAB8_.c "[[localizeDecimalSeparator]]") replaces every `.` in existing text with the
active locale's decimal separator.

## Oddity

[localeUnXlator](../src/auto/text_8012FAB8_.c "[[localeUnXlator]]") (nw4hbm's reverse translator) panics first —
"LocaleUnXlator - really shouldn't use this in non-DEBUG mode" — so its bounded
copy is dead code in this build.
