# Options settings: the BOPT file format, the option table and typed readers

The game's settings live in one table, `optionsTable`, allocated by [optionsInit](../src/auto/text_80133010_.c "[[optionsInit]]") and filled from a "BOPT"-tagged resource file (the "version 2" text file shipped as `default.opt`, written back out to the memory card as `options.dat`).

## File format

[readOptionsFile](../src/auto/text_80133010_.c "[[readOptionsFile]]") reads the file line by line (via [readOptionLine](../src/auto/text_80133010_.c "[[readOptionLine]]")):

- a first line `version 2` is required unless the caller passes `ignoreVersion`;
- `[SECTION]` lines switch section with [optionSectionFromName](../src/auto/text_80133010_.c "[[optionSectionFromName]]") (17 known sections in `sOptionSectionNames`, listed in the `OptionSection` enum: global, gx, ai, multi, sound, game, physics, trkedit, control, control1-3, player0-3, player_career);
- `;`, `#` and empty lines are skipped;
- any other line is `key value`: the text after the first space is stored under the current section and key, with its int, float and true/false readings computed by [optionStringToInt](../src/auto/text_80133010_.c "[[optionStringToInt]]"), [optionStringToFloat](../src/auto/text_80133010_.c "[[optionStringToFloat]]") and [optionStringToBool](../src/auto/text_80133010_.c "[[optionStringToBool]]") (each trims leading whitespace with [skipLeadingWhitespace](../src/auto/text_80133010_.c "[[skipLeadingWhitespace]]"); a digit/`-`/`.` start means `atoi`/`atof`, otherwise the string counts as a 0/1 bool, `"yes"` included).

`readOptionsFile` only stores options whose section matches its `wantSection` argument (`OPTIONS_SECTION_NONE` = every section). Returns 0 when the file cannot be read or has the wrong version.

## The table

Each option is an `OptionEntry` (0x38 bytes): the value as written in `text[0x10]`, its key in `name[0x14]`, plus cached `intValue`/`floatValue`/`boolValue` and a `valueType` tag (file / bool / int / string / float). [findOrAddOption](../src/auto/text_80133010_.c "[[findOrAddOption]]") looks an entry up by section + key (locale collation via `strcollThunk`) and appends a zeroed one when missing, so a reader can always pass its own default.

Typed access follows one pattern — read, or seed the caller's default on a miss:

- [LoadFloatOption](../src/auto/text_80133010_.c "[[LoadFloatOption]]"), [LoadIntOptionValue](../src/auto/text_80133010_.c "[[LoadIntOptionValue]]"), [LoadBoolOptionValue](../src/auto/text_80133010_.c "[[LoadBoolOptionValue]]"), [LoadStringOption](../src/auto/text_80133010_.c "[[LoadStringOption]]") — readers;
- [setFloatOption](../src/auto/text_80133010_.c "[[setFloatOption]]"), [setIntOption](../src/auto/text_80133010_.c "[[setIntOption]]"), [setBoolOption](../src/auto/text_80133010_.c "[[setBoolOption]]"), [setStringOption](../src/auto/text_80133010_.c "[[setStringOption]]") — writers that refresh all cached readings and the text form.

## Save / reload

`optionsInit` registers the table with the memory-card system as record `'OPTs'` with [optionsRecordCallback](../src/auto/text_80133010_.c "[[optionsRecordCallback]]") as its call-back. After a load, up to 8 entries held back in a staging buffer (same section+key) are copied back over the table, and every module that registered a reload call-back with [registerReloadCallback](../src/auto/text_80133010_.c "[[registerReloadCallback]]") (slot table `reloadCallbackSlots`, freed by [releaseCallbackSlot](../src/auto/text_80133010_.c "[[releaseCallbackSlot]]"), checked at shutdown by [shutdownOptionsTable](../src/auto/text_80133010_.c "[[shutdownOptionsTable]]")) is run so it re-reads its options. Before a save, [sortOptionTable](../src/auto/text_80133010_.c "[[sortOptionTable]]") orders entries by section then key ([compareOptionEntries](../src/auto/text_80133010_.c "[[compareOptionEntries]]")) so the record writes out deterministically. [removeOptionEntry](../src/auto/text_80133010_.c "[[removeOptionEntry]]") deletes a whole section's entries (called from [identClearedCallback](../src/auto/text_80133010_.c "[[identClearedCallback]]")).
