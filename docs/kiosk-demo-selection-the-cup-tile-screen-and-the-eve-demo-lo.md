# Kiosk demo selection: the cup tile screen and the EVE demo lookup

# Kiosk demo selection: the cup tile screen and the EVE demo lookup

The kiosk/E3 boot loop [runKioskDemoSelection](../src/auto/text_80246938_.c "[[runKioskDemoSelection]]") (src/auto/text_80246938_.c) picks which
demo race to run and starts it. It is the only caller of the cup-select screen
[runCupTileSelectScreen](../src/auto/text_80246938_.c "[[runCupTileSelectScreen]]").

## Flow

1. **Init.** Saves the music volume, sets `gDemoRunning`, resets control scheme, pad
   states, key history and menu selection state.
2. **Logo + attract loop.** Shows the Nintendo/Monster/Dolby logos, then
   [showKioskText](../src/auto/text_80246938_.c "[[showKioskText]]"). When the player cancels (-0xEA), the loop checks whether an
   attract movie resource exists; with none it fades the music out
   ([fadeOutMusic](../src/auto/text_80246938_.c "[[fadeOutMusic]]")) and retries the logo pass.
3. **Cup tile screen.** [runCupTileSelectScreen](../src/auto/text_80246938_.c "[[runCupTileSelectScreen]]") builds one
   `cupTileWidget`: the highlight model `tile_cup_s.art`, the plain model
   `tile_cup.art`, the track strip image `e3_trks.img` and a font label, then runs the
   generic descriptor menu `runDescriptorUiFlow(menuHeader, -999, -999, 1)` with a menu
   header copied from `e3TrackMenuTemplate` and a footer from `gMenuFooter`. Result -2
   (selected) returns the widget's chosen index; -0xEA restarts the logo mover and
   returns -1; anything else returns -1. All art and the label are released afterwards
   (the standalone destructor [destroyCupTileWidget](../src/auto/text_80246938_.c "[[destroyCupTileWidget]]") does the same for the widget).
4. **Drawing.** The widget's draw method [drawCupTiles](../src/auto/text_80246938_.c "[[drawCupTiles]]") lays out the slots 300 px
   apart, eases the scroll offset toward the chosen index by 5% per frame, draws the
   highlight art for the selected slot and the plain art otherwise, tints unselected art
   and text grey (0xC0202020), and labels slot 0 "FIJI" and slot 1 "MEXICO" — the two
   E3 demo tracks.
5. **Demo lookup.** Back in the kiosk loop, the chosen index is matched against the
   `demo_idx` parameter of each EVE record's demo subobject
   (`getEveRecord`/`getEveRecordCount`); the matching record's `song_id` is read and
   `gameDoEvent(rootIndex, 0)` starts the demo, then `startLogoMover`, clear the song
   and `gDemoRunning` finish the session.
