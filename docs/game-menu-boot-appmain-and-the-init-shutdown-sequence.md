# Game-menu boot: AppMain and the init/shutdown sequence

# Game-menu boot: AppMain and the init/shutdown sequence (main/game/game_menu_init)

The whole front-end bootstrap lives in `main/game/game_menu_init`. `main()` (kernel.c) first runs
[scanBootArguments](../src/game/game_menu_init.c "[[scanBootArguments]]") on the boot argument string, then calls [AppMain](../src/game/game_menu_init.c "[[AppMain]]").

## scanBootArguments

Hands the argument string to the option-table parser (`parseBootOptions`, table of name/flag/handler
entries), then scans for `-interlude` / `/interlude` and sets the interlude-mode flag when found; it
also compares a `res:` prefix whose result is unused. Always returns 1, so boot continues either way.

## AppMain

[AppMain](../src/game/game_menu_init.c "[[AppMain]]") brings up the frame hook (`beginFrameHook`), the random/resource subsystems
(`initRandomAndResources`) and the menu subsystems ([InitGameMenuSubsystems](../src/game/game_menu_init.c "[[InitGameMenuSubsystems]]")), logs the entry, then
dispatches on the boot-option flags: GX test mode, model test, PA event-menu probe
([ProbeEventMenus](../src/game/game_menu_init.c "[[ProbeEventMenus]]") — builds `PA_Eve%d` names until one fails to resolve), direct-to-track
([startDirectToTrackMenu](../src/game/game_menu_init.c "[[startDirectToTrackMenu]]")), or otherwise the normal menu loop (`runMenuLoopFrame`). Afterwards it
runs [ShutdownGameMenuSubsystems](../src/game/game_menu_init.c "[[ShutdownGameMenuSubsystems]]"), `shutdownRandomAndResources` and `endFrameHook`.

## InitGameMenuSubsystems order

1. timestamp, [LoadInitTableResources](../src/game/game_menu_init.c "[[LoadInitTableResources]]") (queues TOC loads for the startup resource-set table:
   genesis.res, common.res, race.res, uibig.res, ghostcar.res, hobbyset.res, part.res, mcbanner.res),
   wait for the first named resource, options init, video mode, task pumps.
2. sound system, UI renderer, locale formatting, NAND-save interface, memory-card pre-read hook.
3. progress-message reset + [PostProgressMessage](../src/auto/text_80012384_.c "[[PostProgressMessage]]") (the loading message; see the
   "Progress/loading message and screen fade" page), more waits, art-set records, league
   tables, driver/vehicle data, two `advanceProgressMessage` steps with pumps, white
   texture/sphere model.
4. race-event subsystem, ident-info, stat system, achievements, AX DSP init callback, career-results
   chunk, track-music buffer, reputation record, unlocks.
5. UI mode-1 init, the NAND-save callback registrations, key-history clear, and finally
   [seedRngFromStartupCalendar](../src/game/game_menu_init.c "[[seedRngFromStartupCalendar]]") (re-seeds RNG slot 6 from the console clock — see the
   "RNG: seven subtract-with-borrow state blocks" page).

[ShutdownGameMenuSubsystems](../src/game/game_menu_init.c "[[ShutdownGameMenuSubsystems]]") tears the same subsystems down in the reverse order, ending with
[ReleaseInitTableResources](../src/game/game_menu_init.c "[[ReleaseInitTableResources]]"). Many of the registered callbacks are empty no-op stubs in this build.

## Menu-entry resolution

The 32-byte global selection string (written by [setSelectionString](../src/game/game_menu_init.c "[[setSelectionString]]"), which truncates with a NUL
rather than overflowing) selects what to launch: a `$`/`@` prefix looks up a contest entry by
contestant name ([findContestEntryByName](../src/game/game_menu_init.c "[[findContestEntryByName]]") — scans every event's entries, contestant object at
+0x20 of each contest entry), a bare track name goes through [findEventByTrackName](../src/game/game_menu_init.c "[[findEventByTrackName]]"), and an
empty selection resolves the unit's menu name through [findEventByName](../src/game/game_menu_init.c "[[findEventByName]]"). All three scan the event
table (records of 0x88 bytes: index +0x00, league +0x04, track name +0x08, entry count +0x70, menu
name +0x28) case-insensitively; a match starts the music and runs the event (`gameDoEvent`).

[getVirtualValue](../src/game/game_menu_init.c "[[getVirtualValue]]") is the unit's virtual-object helper: when the object reports ready it returns
`getValue(argument)`, else the fallback.

## Static init

[initGameMenuDefaults](../src/game/game_menu_init.c "[[initGameMenuDefaults]]") (the unit's .ctors shape) chains its destructor record onto the global dtor
list, stores the locale entry id in the init table, clears the menu-selection block header
(word 1 = 0x7B) and writes the 0xFFFF0000 / 0x7F000000 default flag pairs.
