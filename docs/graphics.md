# Graphics

How the game draws: its graphics libraries, the formats of its images and models, and the functions that put them on screen.

## Libraries

Code for graphics that came with the console's SDK or another library.

| Library | Version | Functions | Code | Recognised by |
| --- | --- | --- | --- | --- |
| SDK |  | 1: [VIGetTvFormat](../src/revolution/VI/vi.c "[[VIGetTvFormat]]") | 96 bytes | Its functions |

## Formats

Recognised in the game file. A tentative one looks right but nothing in the game's code confirms it yet.

ROM Explorer can't read this project's game image, so its data hasn't been looked at.

## The game's functions

The game's own code for graphics, and why each function is listed. A reason is a lead, not proof of what the function does.

| Address | Function | What it does | Why it's here | Based on |
| --- | --- | --- | --- | --- |
| `0x800053CC` | [drawPadDebugMarker](../src/auto/text_800053CC_.c "[[drawPadDebugMarker]]") |  | Its name | Matched C |
| `0x80005930` | [drawAllPlayerHuds](../src/auto/text_800056C8.c "[[drawAllPlayerHuds]]") |  | Its name | Matched C |
| `0x80005B74` | [drawPaTimingHint](../src/auto/text_800056C8.c "[[drawPaTimingHint]]") |  | Its name | Matched C |
| `0x800064A8` | [drawAwardsScreen](../src/auto/text_800056C8.c "[[drawAwardsScreen]]") |  | Its name | Matched C |
| `0x800066B4` | [drawSelectionMenu](../src/auto/text_800056C8.c "[[drawSelectionMenu]]") |  | Its name | Not matched yet |
| `0x80006B18` | [drawAwardsList](../src/auto/text_800056C8.c "[[drawAwardsList]]") |  | Its name | Matched C |
| `0x80006D30` | [drawResetPrompt](../src/auto/text_800056C8.c "[[drawResetPrompt]]") |  | Its name | Matched C |
| `0x80007898` | [drawContinuePrompt](../src/auto/text_800056C8.c "[[drawContinuePrompt]]") |  | Its name | Matched C |
| `0x8000B288` | [dispatchAndDrawPopup](../src/auto/text_8000AC98_.c "[[dispatchAndDrawPopup]]") |  | Its name | Matched C |
| `0x8000B2AC` | [renderGameFrame](../src/auto/text_8000AC98_.c "[[renderGameFrame]]") |  | Its name | Matched C |
| `0x8000C5CC` | [drawDemoOverlayScreen](../src/auto/text_8000AC98_.c "[[drawDemoOverlayScreen]]") |  | Its name | Matched C |
| `0x8000C964` | [drawPauseMenuAlternate](../src/auto/text_8000C7CC_.c "[[drawPauseMenuAlternate]]") |  | Its name | Not matched yet |
| `0x8000CD24` | [drawPauseMenuAudioPanel](../src/auto/text_8000C7CC_.c "[[drawPauseMenuAudioPanel]]") |  | Its name | Matched C |
| `0x8000D1DC` | [drawPauseMenuMain](../src/auto/text_8000C7CC_.c "[[drawPauseMenuMain]]") |  | Its name | Not matched yet |
| `0x8000DFD8` | [drawHudBarRow](../src/auto/text_8000DFA8_.c "[[drawHudBarRow]]") |  | Its name | Matched C |
| `0x8000E15C` | [drawHudList1Bar](../src/auto/text_8000DFA8_.c "[[drawHudList1Bar]]") |  | Its name | Matched C |
| `0x8000E3B4` | [drawLeftHudList](../src/auto/text_8000DFA8_.c "[[drawLeftHudList]]") |  | Its name | Not matched yet |
| `0x8000E874` | [drawRightHudList](../src/auto/text_8000DFA8_.c "[[drawRightHudList]]") |  | Its name | Not matched yet |
| `0x8000EF74` | [drawCenterHudList](../src/auto/text_8000DFA8_.c "[[drawCenterHudList]]") |  | Its name | Not matched yet |
| `0x8000F4F0` | [drawRaceCountdown](../src/auto/text_8000DFA8_.c "[[drawRaceCountdown]]") |  | Its name | Matched C |
| `0x8000FBE4` | [drawCountdownTimer](../src/auto/text_8000DFA8_.c "[[drawCountdownTimer]]") |  | Its name | Matched C |
| `0x8000FBE8` | [drawContinuePromptBacking](../src/auto/text_8000DFA8_.c "[[drawContinuePromptBacking]]") |  | Its name | Matched C |
| `0x8000FC8C` | [drawValueBanner](../src/auto/text_8000DFA8_.c "[[drawValueBanner]]") |  | Its name | Matched C |
| `0x8000FDF0` | [drawInterludeBanner](../src/auto/text_8000DFA8_.c "[[drawInterludeBanner]]") |  | Its name | Matched C |
| `0x8000FF88` | [drawScaledText](../src/auto/text_8000DFA8_.c "[[drawScaledText]]") |  | Its name | Matched C |
| `0x80010074` | [drawShadowedText](../src/auto/text_8000DFA8_.c "[[drawShadowedText]]") |  | Its name | Matched C |
| `0x80010188` | [drawUITextf](../src/auto/text_8000DFA8_.c "[[drawUITextf]]") |  | Its name | Matched C |
| `0x8001027C` | [drawDashHelperText](../src/auto/text_8000DFA8_.c "[[drawDashHelperText]]") |  | Its name | Matched C |
| `0x800103B8` | [drawWordWrappedText](../src/auto/text_8000DFA8_.c "[[drawWordWrappedText]]") |  | Its name | Matched C |
| `0x800104B0` | [drawBigTextf](../src/auto/text_8000DFA8_.c "[[drawBigTextf]]") |  | Its name | Matched C |
| `0x800105A0` | [drawUiLabel](../src/auto/text_8000DFA8_.c "[[drawUiLabel]]") |  | Its name | Matched C |
| `0x80010724` | [drawEventMessage](../src/auto/text_8000DFA8_.c "[[drawEventMessage]]") |  | Its name | Matched C |
| `0x800109E4` | [drawSolidQuad](../src/auto/text_8000DFA8_.c "[[drawSolidQuad]]") |  | Its name | Matched C |
| `0x80010A50` | [drawGradientQuad](../src/auto/text_8000DFA8_.c "[[drawGradientQuad]]") |  | Its name | Matched C |
| `0x80010B74` | [beginQuadDrawBatch](../src/auto/text_8000DFA8_.c "[[beginQuadDrawBatch]]") |  | Its name | Matched C |
| `0x80010B7C` | [restoreNormalRenderMode](../src/auto/text_8000DFA8_.c "[[restoreNormalRenderMode]]") |  | Its name | Matched C |
| `0x80010E94` | [drawPictureAt](../src/auto/text_8000DFA8_.c "[[drawPictureAt]]") |  | Its name | Matched C |
| `0x8001123C` | [drawAllHudLists](../src/auto/text_8000DFA8_.c "[[drawAllHudLists]]") |  | Its name | Matched C |
| `0x80011278` | [drawUiFrameAlt](../src/auto/text_8000DFA8_.c "[[drawUiFrameAlt]]") |  | Its name | Matched C |
| `0x80011280` | [drawUiFrameAt](../src/auto/text_8000DFA8_.c "[[drawUiFrameAt]]") |  | Its name | Not matched yet |
| `0x80011630` | [drawScreenSpaceQuads](../src/auto/text_8000DFA8_.c "[[drawScreenSpaceQuads]]") |  | Its name | Not matched yet |
| `0x80011A2C` | [flushQueuedDrawing](../src/auto/text_8000DFA8_.c "[[flushQueuedDrawing]]") |  | Its name | Matched C |
| `0x800123EC` | [drawScreenFade](../src/auto/text_80012384_.c "[[drawScreenFade]]") |  | Its name | Matched C |
| `0x80012624` | [callDrawScreenFade](../src/auto/text_80012384_.c "[[callDrawScreenFade]]") |  | Its name | Matched C |
| `0x80013EDC` | [drawLapInfoHudRow](../src/auto/text_80013BD0_.c "[[drawLapInfoHudRow]]") |  | Its name | Matched C |
| `0x800151DC` | [drawRaceWarnings](../src/auto/text_80013BD0_.c "[[drawRaceWarnings]]") |  | Its name | Matched C |
| `0x80015364` | [drawCarProgressBars](../src/auto/text_80013BD0_.c "[[drawCarProgressBars]]") |  | Its name | Matched C |
| `0x800154B8` | [drawRaceStandings](../src/auto/text_80013BD0_.c "[[drawRaceStandings]]") |  | Its name | Matched C |
| `0x80015658` | [drawCountsHud](../src/auto/text_80013BD0_.c "[[drawCountsHud]]") |  | Its name | Matched C |
| `0x80015770` | [drawRotatedScreenQuad](../src/auto/text_80013BD0_.c "[[drawRotatedScreenQuad]]") |  | Its name | Not matched yet |
| `0x80019C68` | [TruckDraw\_createRecord](../src/auto/text_80019BBC_.c "[[TruckDraw_createRecord]]") |  | Its name | Matched C |
| `0x8001A04C` | [TruckDraw\_destroyRecord](../src/auto/text_80019BBC_.c "[[TruckDraw_destroyRecord]]") |  | Its name | Matched C |
| `0x8001B478` | [drawTrackMarkerPath](../src/auto/text_80019BBC_.c "[[drawTrackMarkerPath]]") |  | Its name | Not matched yet |
| `0x8001B754` | [drawTrackMarkers](../src/auto/text_80019BBC_.c "[[drawTrackMarkers]]") |  | Its name | Matched C |
| `0x8001B7BC` | [bakeTrackMarkerTexture](../src/auto/text_80019BBC_.c "[[bakeTrackMarkerTexture]]") |  | Its name | Matched C |
| `0x8001E9B4` | [drawLapTitle](../src/auto/text_8001DA5C.cpp "[[drawLapTitle]]") |  | Its name | Matched C |
| `0x8001FF34` | [drawTipsLoadingText](../src/auto/text_8001FD7C_.c "[[drawTipsLoadingText]]") |  | Its name | Matched C |
| `0x80020860` | [drawLoadbackPicture](../src/auto/text_8001FD7C_.c "[[drawLoadbackPicture]]") |  | Its name | Matched C |
| `0x800209A0` | [drawTipsOverlay](../src/auto/text_8001FD7C_.c "[[drawTipsOverlay]]") |  | Its name | Not matched yet |
| `0x8003DB9C` | [\_\_GXDefaultTexRegionCallback](../src/revolution/GX/GXInit.c "[[__GXDefaultTexRegionCallback]]") |  | Its name | Matched C |
| `0x8003DC90` | [\_\_GXDefaultTlutRegionCallback](../src/revolution/GX/GXInit.c "[[__GXDefaultTlutRegionCallback]]") |  | Its name | Matched C |
| `0x800404E8` | [GXSetTexCoordGen2](../src/revolution/GX/GXAttr.c "[[GXSetTexCoordGen2]]") |  | Its name | Matched C |
| `0x80040710` | [GXSetNumTexGens](../src/revolution/GX/GXAttr.c "[[GXSetNumTexGens]]") |  | Its name | Matched C |
| `0x80040C1C` | [GXSetDrawSync](../src/auto/text_80040734.c "[[GXSetDrawSync]]") |  | Its name | Matched C |
| `0x80040CB4` | [GXSetDrawSyncCallback](../src/auto/text_80040734.c "[[GXSetDrawSyncCallback]]") |  | Its name | Matched C |
| `0x800415A0` | [GXEnableTexOffsets](../src/auto/text_80040734.c "[[GXEnableTexOffsets]]") |  | Its name | Matched C |
| `0x80041638` | [GXDrawCylinder](../src/auto/text_80040734.c "[[GXDrawCylinder]]") |  | Its name | Matched C |
| `0x800417B0` | [GXSetTexCopySrc](../src/revolution/GX/GXFrameBuf.c "[[GXSetTexCopySrc]]") |  | Its name | Matched C |
| `0x80041814` | [GXSetTexCopyDst](../src/revolution/GX/GXFrameBuf.c "[[GXSetTexCopyDst]]") |  | Its name | Matched C |
| `0x80042020` | [GXCopyTex](../src/revolution/GX/GXFrameBuf.c "[[GXCopyTex]]") |  | Its name | Matched C |
| `0x800425D8` | [GXGetTexBufferSize](../src/auto/text_800421B0.c "[[GXGetTexBufferSize]]") |  | Its name | Matched C |
| `0x800427BC` | [GXInitTexObj](../src/auto/text_800421B0.c "[[GXInitTexObj]]") |  | Its name | Not matched yet |
| `0x800429C8` | [GXInitTexObjCI](../src/auto/text_800421B0.c "[[GXInitTexObjCI]]") |  | Its name | Matched C |
| `0x80042A10` | [GXInitTexObjLOD](../src/auto/text_800421B0.c "[[GXInitTexObjLOD]]") |  | Its name | Matched C |
| `0x80042B14` | [GXInitTexObjWrapMode](../src/auto/text_800421B0.c "[[GXInitTexObjWrapMode]]") |  | Its name | Matched C |
| `0x80042B28` | [GXInitTexObjTlut](../src/auto/text_800421B0.c "[[GXInitTexObjTlut]]") |  | Its name | Matched C |
| `0x80042B30` | [GXInitTexObjFilter](../src/auto/text_800421B0.c "[[GXInitTexObjFilter]]") |  | Its name | Matched C |
| `0x80042B58` | [GXGetTexObjWidth](../src/auto/text_800421B0.c "[[GXGetTexObjWidth]]") |  | Its name | Matched C |
| `0x80042B60` | [GXGetTexObjHeight](../src/auto/text_800421B0.c "[[GXGetTexObjHeight]]") |  | Its name | Matched C |
| `0x80042B68` | [GXGetTexObjFmt](../src/auto/text_800421B0.c "[[GXGetTexObjFmt]]") |  | Its name | Matched C |
| `0x80042B74` | [GXGetTexObjWrapS](../src/auto/text_800421B0.c "[[GXGetTexObjWrapS]]") |  | Its name | Matched C |
| `0x80042B88` | [GXGetTexObjWrapT](../src/auto/text_800421B0.c "[[GXGetTexObjWrapT]]") |  | Its name | Matched C |
| `0x80042B9C` | [GXGetTexObjMipMap](../src/auto/text_800421B0.c "[[GXGetTexObjMipMap]]") |  | Its name | Matched C |
| `0x80042BA4` | [GXGetTexObjLODAll](../src/auto/text_800421B0.c "[[GXGetTexObjLODAll]]") |  | Its name | Matched C |
| `0x80042BB0` | [GXGetTexObjWrap\_Internal](../src/auto/text_800421B0.c "[[GXGetTexObjWrap_Internal]]") |  | Its name | Matched C |
| `0x80042BBC` | [GXGetTexObjAll](../src/auto/text_800421B0.c "[[GXGetTexObjAll]]") |  | Its name | Matched C |
| `0x80042BC8` | [GXLoadTexObjPreLoaded](../src/auto/text_800421B0.c "[[GXLoadTexObjPreLoaded]]") |  | Its name | Matched C |
| `0x80042D2C` | [GXLoadTexObj](../src/auto/text_800421B0.c "[[GXLoadTexObj]]") |  | Its name | Matched C |
| `0x80042D80` | [GXInitTlutObj](../src/auto/text_800421B0.c "[[GXInitTlutObj]]") |  | Its name | Matched C |
| `0x80042DA8` | [GXGetTexObjTlut](../src/auto/text_800421B0.c "[[GXGetTexObjTlut]]") |  | Its name | Matched C |
| `0x80042DB0` | [GXLoadTlut](../src/auto/text_800421B0.c "[[GXLoadTlut]]") |  | Its name | Matched C |
| `0x80042E44` | [GXInitTexCacheRegion](../src/auto/text_800421B0.c "[[GXInitTexCacheRegion]]") |  | Its name | Matched C |
| `0x80042EF8` | [GXInitTlutRegion](../src/auto/text_800421B0.c "[[GXInitTlutRegion]]") |  | Its name | Matched C |
| `0x80042F18` | [GXInvalidateTexAll](../src/auto/text_800421B0.c "[[GXInvalidateTexAll]]") |  | Its name | Matched C |
| `0x80042F60` | [GXSetTexRegionCallback](../src/auto/text_800421B0.c "[[GXSetTexRegionCallback]]") |  | Its name | Matched C |
| `0x80042F74` | [GXSetTlutRegionCallback](../src/auto/text_800421B0.c "[[GXSetTlutRegionCallback]]") |  | Its name | Matched C |
| `0x80043018` | [\_\_GXSetSUTexRegs](../src/auto/text_800421B0.c "[[__GXSetSUTexRegs]]") |  | Its name | Matched C |
| `0x8004353C` | [GXSetIndTexMtx](../src/revolution/GX/GXBump.c "[[GXSetIndTexMtx]]") |  | Its name | Matched C |
| `0x80043690` | [GXSetIndTexCoordScale](../src/revolution/GX/GXBump.c "[[GXSetIndTexCoordScale]]") |  | Its name | Matched C |
| `0x80043794` | [GXSetIndTexOrder](../src/revolution/GX/GXBump.c "[[GXSetIndTexOrder]]") |  | Its name | Matched C |
| `0x800438FC` | [\_\_GXFlushTextureState](../src/revolution/GX/GXBump.c "[[__GXFlushTextureState]]") |  | Its name | Matched C |
| `0x80043D94` | [GXSetZTexture](../src/revolution/GX/GXTev.c "[[GXSetZTexture]]") |  | Its name | Matched C |
| `0x80044930` | [GXLoadTexMtxImm](../src/revolution/GX/GXTransform.c "[[GXLoadTexMtxImm]]") |  | Its name | Matched C |
| `0x800449E4` | [\_\_GXSetViewport](../src/revolution/GX/GXTransform.c "[[__GXSetViewport]]") |  | Its name | Matched C |
| `0x80044A74` | [GXSetViewportJitter](../src/revolution/GX/GXTransform.c "[[GXSetViewportJitter]]") |  | Its name | Matched C |
| `0x80044AB0` | [GXSetViewport](../src/revolution/GX/GXTransform.c "[[GXSetViewport]]") |  | Its name | Matched C |
| `0x80050CD0` | [OSGetFontTexture](../src/auto/text_8004ED84.c "[[OSGetFontTexture]]") |  | Its name | Matched C |
| `0x800C6610` | [drawHomeButtonOverlay](../src/auto/text_800B72EC.cpp "[[drawHomeButtonOverlay]]") |  | Its name | Matched C |
| `0x800C776C` | [setPaneManagerDrawInfo](../src/auto/text_800B72EC.cpp "[[setPaneManagerDrawInfo]]") |  | Its name | Matched C |
| `0x800CF554` | [drawColoredLine](../src/auto/text_800CEB30.cpp "[[drawColoredLine]]") |  | Its name | Matched C |
| `0x800CFE88` | [draw\_\_Q310homebutton3gui7ManagerFv\_800CFE88](../src/auto/text_800CEB30.cpp "[[draw__Q310homebutton3gui7ManagerFv_800CFE88]]") |  | Its name | Matched C |
| `0x800D0814` | [getPaneManagerDrawInfo](../src/auto/text_800CEB30.cpp "[[getPaneManagerDrawInfo]]") |  | Its name | Matched C |
| `0x800D081C` | [draw\_\_Q310homebutton3gui13PaneComponentFv](../src/auto/text_800CEB30.cpp "[[draw__Q310homebutton3gui13PaneComponentFv]]") |  | Its name | Matched C |
| `0x800D24D4` | `DoDrawConsole___Q26nw4hbm2dbFPQ46nw4hbm2db6detail11ConsoleHeadPQ36nw4hbm2ut17TextWriterBase<c>` |  | Its name | Matched C |
| `0x800D2670` | [Console\_DrawDirect\_\_Q26nw4hbm2dbFPQ46nw4hbm2db6detail11ConsoleHead](../src/revolution/HBM/nw4hbm/db/db_console.cpp "[[Console_DrawDirect__Q26nw4hbm2dbFPQ46nw4hbm2db6detail11ConsoleHead]]") |  | Its name | Matched C |
| `0x800D2FDC` | [DirectPrint\_DrawString\_\_Q26nw4hbm2dbFiibPCce](../src/revolution/HBM/nw4hbm/db/db_directPrint.cpp "[[DirectPrint_DrawString__Q26nw4hbm2dbFiibPCce]]") |  | Its name | Matched C |
| `0x800D30E8` | [DrawStringToXfb\_\_\_Q26nw4hbm2dbFiiPCcbb](../src/revolution/HBM/nw4hbm/db/db_directPrint.cpp "[[DrawStringToXfb___Q26nw4hbm2dbFiiPCcbb]]") |  | Its name | Matched C |
| `0x800D3260` | [DrawStringLineToXfb\_\_\_Q26nw4hbm2dbFiiPCci](../src/revolution/HBM/nw4hbm/db/db_directPrint.cpp "[[DrawStringLineToXfb___Q26nw4hbm2dbFiiPCci]]") |  | Its name | Matched C |
| `0x800D337C` | [DrawCharToXfb\_\_\_Q26nw4hbm2dbFiii](../src/revolution/HBM/nw4hbm/db/db_directPrint.cpp "[[DrawCharToXfb___Q26nw4hbm2dbFiii]]") |  | Its name | Matched C |
| `0x800D3634` | [DirectPrint\_SetupFB\_\_Q36nw4hbm2db6detailFPC16\_GXRenderModeObj](../src/revolution/HBM/nw4hbm/db/db_directPrint.cpp "[[DirectPrint_SetupFB__Q36nw4hbm2db6detailFPC16_GXRenderModeObj]]") |  | Its name | Matched C |
| `0x800D5840` | [DrawSelf\_\_Q36nw4hbm3lyt8BoundingFRCQ36nw4hbm3lyt8DrawInfo](../src/auto/text_800D4F98.cpp "[[DrawSelf__Q36nw4hbm3lyt8BoundingFRCQ36nw4hbm3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800D5978` | [initTexCoordAry](../src/auto/text_800D58C4.cpp "[[initTexCoordAry]]") |  | Its name | Matched C |
| `0x800D598C` | [freeTexCoordAry](../src/auto/text_800D58C4.cpp "[[freeTexCoordAry]]") |  | Its name | Matched C |
| `0x800D59D8` | [Reserve\_\_Q46nw4hbm3lyt6detail11TexCoordAryFUc](../src/auto/text_800D58C4.cpp "[[Reserve__Q46nw4hbm3lyt6detail11TexCoordAryFUc]]") |  | Its name | Matched C |
| `0x800D5A7C` | [SetSize\_\_Q46nw4hbm3lyt6detail11TexCoordAryFUc](../src/auto/text_800D58C4.cpp "[[SetSize__Q46nw4hbm3lyt6detail11TexCoordAryFUc]]") |  | Its name | Matched C |
| `0x800D5B68` | [copyTexCoordAry](../src/auto/text_800D58C4.cpp "[[copyTexCoordAry]]") |  | Its name | Matched C |
| `0x800D5E00` | [DrawQuad\_\_Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4\_CQ34nw4r4math4VEC2PCQ34nw4r2ut5Color](../src/auto/text_800D58C4.cpp "[[DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5Color]]") |  | Its name | Matched C |
| `0x800D6360` | [DrawQuad\_\_Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4\_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc](../src/auto/text_800D58C4.cpp "[[DrawQuad__Q34nw4r3lyt6detailFRCQ34nw4r4math4VEC2RCQ34nw4r3lyt4SizeUcPA4_CQ34nw4r4math4VEC2PCQ34nw4r2ut5ColorUc]]") |  | Its name | Matched C |
| `0x800D6458` | [DrawLine\_\_Q36nw4hbm3lyt6detailFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt4SizeQ36nw4hbm2ut5Color](../src/auto/text_800D58C4.cpp "[[DrawLine__Q36nw4hbm3lyt6detailFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt4SizeQ36nw4hbm2ut5Color]]") |  | Its name | Not matched yet |
| `0x800D6608` | [InitGXTexObjFromTPL\_\_Q36nw4hbm3lyt6detailFP9\_GXTexObjP10TPLPaletteUl](../src/auto/text_800D58C4.cpp "[[InitGXTexObjFromTPL__Q36nw4hbm3lyt6detailFP9_GXTexObjP10TPLPaletteUl]]") |  | Its name | Matched C |
| `0x800D6744` | [\_\_ct\_\_Q34nw4r3lyt8DrawInfoFv](../src/auto/text_800D58C4.cpp "[[__ct__Q34nw4r3lyt8DrawInfoFv]]") |  | Its name | Matched C |
| `0x800D7718` | [CalculateMtx\_\_Q36nw4hbm3lyt6LayoutFRCQ36nw4hbm3lyt8DrawInfo](../src/revolution/HBM/nw4hbm/lyt/lyt_layout.cpp "[[CalculateMtx__Q36nw4hbm3lyt6LayoutFRCQ36nw4hbm3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800D7738` | [Draw\_\_Q36nw4hbm3lyt6LayoutFRCQ36nw4hbm3lyt8DrawInfo](../src/revolution/HBM/nw4hbm/lyt/lyt_layout.cpp "[[Draw__Q36nw4hbm3lyt6LayoutFRCQ36nw4hbm3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800D7C54` | [CalcTextureMtx\_\_26@unnamed@lyt\_material\_cpp@FPQ36nw4hbm4math5MTX34RCQ36nw4hbm3lyt6TexSRT](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[CalcTextureMtx__26@unnamed@lyt_material_cpp@FPQ36nw4hbm4math5MTX34RCQ36nw4hbm3lyt6TexSRT]]") |  | Its name | Matched C |
| `0x800D7D5C` | [SetIndTexMtx\_\_26@unnamed@lyt\_material\_cpp@F14\_GXIndTexMtxIDPA3\_Cf](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[SetIndTexMtx__26@unnamed@lyt_material_cpp@F14_GXIndTexMtxIDPA3_Cf]]") |  | Its name | Matched C |
| `0x800D8720` | [GetTexMapNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexMapNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") |  | Its name | Matched C |
| `0x800D872C` | [GetTexSRTNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexSRTNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") |  | Its name | Matched C |
| `0x800D8738` | [GetTexCoordGenNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexCoordGenNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") |  | Its name | Matched C |
| `0x800D8780` | [GetIndTexSRTNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetIndTexSRTNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") |  | Its name | Matched C |
| `0x800D878C` | [GetIndTexStageNum\_\_Q36nw4hbm3lyt19MaterialResourceNumCFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetIndTexStageNum__Q36nw4hbm3lyt19MaterialResourceNumCFv]]") |  | Its name | Matched C |
| `0x800D87A4` | [\_\_as\_\_Q36nw4hbm3lyt11TexCoordGenFRCQ36nw4hbm3lyt11TexCoordGen](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[__as__Q36nw4hbm3lyt11TexCoordGenFRCQ36nw4hbm3lyt11TexCoordGen]]") |  | Its name | Matched C |
| `0x800D8840` | [\_\_as\_\_Q36nw4hbm3lyt6TexSRTFRCQ36nw4hbm3lyt6TexSRT](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[__as__Q36nw4hbm3lyt6TexSRTFRCQ36nw4hbm3lyt6TexSRT]]") |  | Its name | Matched C |
| `0x800D899C` | `ConvertOffsToPtr<Q46nw4hbm3lyt3res6TexMap>__Q36nw4hbm3lyt6detailFPCvUi_PCQ46nw4hbm3lyt3res6TexMap` |  | Its name | Matched C |
| `0x800D89A4` | `ConvertOffsToPtr<Q36nw4hbm3lyt6TexSRT>__Q36nw4hbm3lyt6detailFPCvUi_PCQ36nw4hbm3lyt6TexSRT` |  | Its name | Matched C |
| `0x800D89AC` | `ConvertOffsToPtr<Q36nw4hbm3lyt11TexCoordGen>__Q36nw4hbm3lyt6detailFPCvUi_PCQ36nw4hbm3lyt11TexCoordGen` |  | Its name | Matched C |
| `0x800D89B4` | `ConvertOffsToPtr<Q46nw4hbm3lyt3res7Texture>__Q36nw4hbm3lyt6detailFPCvUi_PCQ46nw4hbm3lyt3res7Texture` |  | Its name | Matched C |
| `0x800D9328` | [GetTexMapAry\_\_Q36nw4hbm3lyt8MaterialFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexMapAry__Q36nw4hbm3lyt8MaterialFv]]") |  | Its name | Matched C |
| `0x800D9330` | [GetTexSRTAry\_\_Q36nw4hbm3lyt8MaterialFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexSRTAry__Q36nw4hbm3lyt8MaterialFv]]") |  | Its name | Matched C |
| `0x800D9344` | [GetTexCoordGenAry\_\_Q36nw4hbm3lyt8MaterialFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTexCoordGenAry__Q36nw4hbm3lyt8MaterialFv]]") |  | Its name | Matched C |
| `0x800D94CC` | [GetIndTexSRTAry\_\_Q36nw4hbm3lyt8MaterialFv](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetIndTexSRTAry__Q36nw4hbm3lyt8MaterialFv]]") |  | Its name | Matched C |
| `0x800D9590` | [SetTextureNum\_\_Q36nw4hbm3lyt8MaterialFUc](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[SetTextureNum__Q36nw4hbm3lyt8MaterialFUc]]") |  | Its name | Matched C |
| `0x800D966C` | [SetTexCoordGenNum\_\_Q36nw4hbm3lyt8MaterialFUc](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[SetTexCoordGenNum__Q36nw4hbm3lyt8MaterialFUc]]") |  | Its name | Matched C |
| `0x800D9CBC` | [SetTexture\_\_Q36nw4hbm3lyt8MaterialFUcP10TPLPalette](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[SetTexture__Q36nw4hbm3lyt8MaterialFUcP10TPLPalette]]") |  | Its name | Matched C |
| `0x800D9D40` | [SetTextureNoWrap\_\_Q36nw4hbm3lyt8MaterialFUcP10TPLPalette](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[SetTextureNoWrap__Q36nw4hbm3lyt8MaterialFUcP10TPLPalette]]") |  | Its name | Matched C |
| `0x800D9DF8` | [SetTexture\_\_Q36nw4hbm3lyt8MaterialFUcRC9\_GXTexObj](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[SetTexture__Q36nw4hbm3lyt8MaterialFUcRC9_GXTexObj]]") |  | Its name | Matched C |
| `0x800DB234` | [GetTextureSize\_\_Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc](../src/revolution/HBM/nw4hbm/lyt/lyt_material.cpp "[[GetTextureSize__Q36nw4hbm3lyt6detailFPQ36nw4hbm3lyt8MaterialUc]]") |  | Its name | Matched C |
| `0x800DBAF0` | [CalculateMtx\_\_Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo](../src/revolution/HBM/nw4hbm/lyt/lyt_pane.cpp "[[CalculateMtx__Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800DBE0C` | [Draw\_\_Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo](../src/revolution/HBM/nw4hbm/lyt/lyt_pane.cpp "[[Draw__Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800DBEB0` | [DrawSelf\_\_Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo](../src/revolution/HBM/nw4hbm/lyt/lyt_pane.cpp "[[DrawSelf__Q36nw4hbm3lyt4PaneFRCQ36nw4hbm3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800DC4F0` | [LoadMtx\_\_Q34nw4r3lyt4PaneFRCQ34nw4r3lyt8DrawInfo](../src/auto/text_800DC204.cpp "[[LoadMtx__Q34nw4r3lyt4PaneFRCQ34nw4r3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800DC918` | [pictureSetTextureFromTpl](../src/auto/text_800DC6F0.cpp "[[pictureSetTextureFromTpl]]") |  | Its name | Matched C |
| `0x800DC964` | [Append\_\_Q36nw4hbm3lyt7PictureFRC9\_GXTexObj](../src/auto/text_800DC6F0.cpp "[[Append__Q36nw4hbm3lyt7PictureFRC9_GXTexObj]]") |  | Its name | Matched C |
| `0x800DCD20` | [DrawSelf\_\_Q36nw4hbm3lyt7PictureFRCQ36nw4hbm3lyt8DrawInfo](../src/auto/text_800DC6F0.cpp "[[DrawSelf__Q36nw4hbm3lyt7PictureFRCQ36nw4hbm3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800DD70C` | [DrawSelf\_\_Q36nw4hbm3lyt7TextBoxFRCQ36nw4hbm3lyt8DrawInfo](../src/revolution/HBM/nw4hbm/lyt/lyt_textBox.cpp "[[DrawSelf__Q36nw4hbm3lyt7TextBoxFRCQ36nw4hbm3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800E0434` | [DrawSelf\_\_Q36nw4hbm3lyt6WindowFRCQ36nw4hbm3lyt8DrawInfo](../src/auto/text_800E0238.cpp "[[DrawSelf__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm3lyt8DrawInfo]]") |  | Its name | Matched C |
| `0x800E0684` | [DrawContent\_\_Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt15WindowFrameSizeUc](../src/revolution/HBM/nw4hbm/lyt/lyt_window_2.cpp "[[DrawContent__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2RCQ36nw4hbm3lyt15WindowFrameSizeUc]]") |  | Its name | Matched C |
| `0x800E0798` | [DrawFrame\_\_Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2RCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc](../src/revolution/HBM/nw4hbm/lyt/lyt_window_2.cpp "[[DrawFrame__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2RCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc]]") |  | Its name | Matched C |
| `0x800E0D68` | [DrawFrame4\_\_Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc](../src/revolution/HBM/nw4hbm/lyt/lyt_window_2.cpp "[[DrawFrame4__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc]]") |  | Its name | Matched C |
| `0x800E14E0` | [DrawFrame8\_\_Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc](../src/revolution/HBM/nw4hbm/lyt/lyt_window_2.cpp "[[DrawFrame8__Q36nw4hbm3lyt6WindowFRCQ36nw4hbm4math4VEC2PCQ46nw4hbm3lyt6Window5FrameRCQ36nw4hbm3lyt15WindowFrameSizeUc]]") |  | Its name | Matched C |
| `0x8010A344` | [GetTextureFormat\_\_Q46nw4hbm2ut6detail11ResFontBaseCFv](../src/revolution/HBM/nw4hbm/ut/ut_ResFontBase.cpp "[[GetTextureFormat__Q46nw4hbm2ut6detail11ResFontBaseCFv]]") |  | Its name | Matched C |
| `0x8011BC48` | [binkFreeFrameTexture](../src/auto/text_801166C8_.c "[[binkFreeFrameTexture]]") |  | Its name | Matched C |
| `0x80139B70` | [pointInPolygon](../src/auto/text_8013990C_.c "[[pointInPolygon]]") |  | Its name | Not matched yet |
| `0x8013CB90` | [renderRectToTopLeft](../src/auto/text_8013CB10.cpp "[[renderRectToTopLeft]]") |  | Its name | Matched C |
| `0x8013F09C` | [zoneHudPlayerDrawThunk](../src/auto/text_8013CB10.cpp "[[zoneHudPlayerDrawThunk]]") |  | Its name | Matched C |
| `0x8013F0A0` | [drawZoneHudGauge](../src/auto/text_8013CB10.cpp "[[drawZoneHudGauge]]") |  | Its name | Matched C |
| `0x8013FAC4` | [drawGateStarArt](../src/auto/text_8013CB10.cpp "[[drawGateStarArt]]") |  | Its name | Matched C |
| `0x80140A6C` | [drawZoneHudPlayer](../src/auto/text_8013CB10.cpp "[[drawZoneHudPlayer]]") |  | Its name | Matched C |
| `0x801414A4` | [loadZoneEffectTextures](../src/auto/text_8013CB10.cpp "[[loadZoneEffectTextures]]") |  | Its name | Matched C |
| `0x80141558` | [drawPointBillboards](../src/auto/text_8013CB10.cpp "[[drawPointBillboards]]") |  | Its name | Matched C |
| `0x801436E0` | [drawScoreHudInfoPanels](../src/auto/text_8013CB10.cpp "[[drawScoreHudInfoPanels]]") |  | Its name | Matched C |
| `0x80145B94` | [drawTextEntry](../src/auto/text_80144F40.cpp "[[drawTextEntry]]") |  | Its name | Matched C |
| `0x80145C08` | [drawBigTextEntry](../src/auto/text_80144F40.cpp "[[drawBigTextEntry]]") |  | Its name | Matched C |
| `0x80145C7C` | [drawTextEntryRaw](../src/auto/text_80144F40.cpp "[[drawTextEntryRaw]]") |  | Its name | Matched C |
| `0x80145CF4` | [drawArtEntry](../src/auto/text_80144F40.cpp "[[drawArtEntry]]") |  | Its name | Matched C |
| `0x801470B0` | [drawScreenQuad](../src/auto/text_80144F40.cpp "[[drawScreenQuad]]") |  | Its name | Matched C |
| `0x80147314` | [hudDrawEntryText](../src/auto/text_80144F40.cpp "[[hudDrawEntryText]]") |  | Its name | Matched C |
| `0x801476C4` | [drawEntryText](../src/auto/text_80144F40.cpp "[[drawEntryText]]") |  | Its name | Matched C |
| `0x801476D8` | [drawArtPanel](../src/auto/text_80144F40.cpp "[[drawArtPanel]]") |  | Its name | Matched C |
| `0x8014784C` | [hudDrawWidgetPair](../src/auto/text_80144F40.cpp "[[hudDrawWidgetPair]]") |  | Its name | Matched C |
| `0x801478E0` | [hudDrawWidgetWithArtSet](../src/auto/text_80144F40.cpp "[[hudDrawWidgetWithArtSet]]") |  | Its name | Matched C |
| `0x80147940` | [hudDrawWidgetArt](../src/auto/text_80144F40.cpp "[[hudDrawWidgetArt]]") |  | Its name | Matched C |
| `0x80147ABC` | [hudDrawFormatted](../src/auto/text_80144F40.cpp "[[hudDrawFormatted]]") |  | Its name | Matched C |
| `0x80147BD0` | [drawLerpedIcon](../src/auto/text_80144F40.cpp "[[drawLerpedIcon]]") |  | Its name | Matched C |
| `0x80147DC0` | [interpolateDrawStyle](../src/auto/text_80144F40.cpp "[[interpolateDrawStyle]]") |  | Its name | Not matched yet |
| `0x80147F30` | [drawScreenSpaceLines](../src/auto/text_80144F40.cpp "[[drawScreenSpaceLines]]") |  | Its name | Matched C |
| `0x80147FF0` | [drawUiFrame](../src/auto/text_80144F40.cpp "[[drawUiFrame]]") |  | Its name | Matched C |
| `0x80148070` | [drawUiFrameArtSet](../src/auto/text_80144F40.cpp "[[drawUiFrameArtSet]]") |  | Its name | Matched C |
| `0x80148100` | [drawPaneQuad](../src/auto/text_80144F40.cpp "[[drawPaneQuad]]") |  | Its name | Matched C |
| `0x80149210` | [advancePaletteColorIndex](../src/auto/text_801491B8_.c "[[advancePaletteColorIndex]]") |  | Its name | Matched C |
| `0x80149234` | [getPaletteColor](../src/auto/text_801491B8_.c "[[getPaletteColor]]") |  | Its name | Matched C |
| `0x8014935C` | [advancePaletteColorIndexB](../src/auto/text_801491B8_.c "[[advancePaletteColorIndexB]]") |  | Its name | Matched C |
| `0x80149380` | [getPaletteColorB](../src/auto/text_801491B8_.c "[[getPaletteColorB]]") |  | Its name | Matched C |
| `0x8014C7B4` | [copyDrawDesc](../src/auto/text_801491B8_.c "[[copyDrawDesc]]") |  | Its name | Matched C |
| `0x8014C978` | [copyDrawRectDescriptor](../src/auto/text_801491B8_.c "[[copyDrawRectDescriptor]]") |  | Its name | Matched C |
| `0x8014E7D8` | [noopPopupDrawStub](../src/auto/text_801491B8_.c "[[noopPopupDrawStub]]") |  | Its name | Matched C |
| `0x80151A40` | [drawPuddleBeams](../src/auto/text_801491B8_.c "[[drawPuddleBeams]]") |  | Its name | Matched C |
| `0x80151C98` | [drawHiScoreTargetEntry](../src/auto/text_801491B8_.c "[[drawHiScoreTargetEntry]]") |  | Its name | Matched C |
| `0x80151E60` | [drawTargetModelInstances](../src/auto/text_801491B8_.c "[[drawTargetModelInstances]]") |  | Its name | Matched C |
| `0x80153900` | [drawPlayerRaceEntry](../src/auto/text_801491B8_.c "[[drawPlayerRaceEntry]]") |  | Its name | Matched C |
| `0x801539C0` | [drawPlayerScoreEntry](../src/auto/text_801491B8_.c "[[drawPlayerScoreEntry]]") |  | Its name | Matched C |
| `0x8015DD9C` | [drawBonusTrackerLine](../src/auto/text_80157278.cpp "[[drawBonusTrackerLine]]") |  | Its name | Matched C |
| `0x8015E9A4` | [broadcastDrawToDisplay](../src/auto/text_80157278.cpp "[[broadcastDrawToDisplay]]") |  | Its name | Matched C |
| `0x80161438` | [drawPopupFrameAndMessage](../src/auto/text_80160C8C_.c "[[drawPopupFrameAndMessage]]") |  | Its name | Matched C |
| `0x80161A70` | [drawCurrentContestSubTask](../src/auto/text_80160C8C_.c "[[drawCurrentContestSubTask]]") |  | Its name | Matched C |
| `0x80161AEC` | [drawChallengeSubtasks](../src/auto/text_80160C8C_.c "[[drawChallengeSubtasks]]") |  | Its name | Matched C |
| `0x80162800` | [drawTutorialTimer](../src/auto/text_80160C8C_.c "[[drawTutorialTimer]]") |  | Its name | Matched C |
| `0x801628E8` | [drawContinueText](../src/auto/text_80160C8C_.c "[[drawContinueText]]") |  | Its name | Matched C |
| `0x801631E0` | [drawTimerHud](../src/auto/text_80160C8C_.c "[[drawTimerHud]]") |  | Its name | Matched C |
| `0x801632C8` | [drawTutorialResultsBanner](../src/auto/text_80160C8C_.c "[[drawTutorialResultsBanner]]") |  | Its name | Matched C |
| `0x80163C38` | [drawCountdownTimerHud](../src/auto/text_80160C8C_.c "[[drawCountdownTimerHud]]") |  | Its name | Matched C |
| `0x80163D34` | [drawTutorialHud](../src/auto/text_80160C8C_.c "[[drawTutorialHud]]") |  | Its name | Matched C |
| `0x80164510` | [drawEntryBeams](../src/auto/text_80160C8C_.c "[[drawEntryBeams]]") |  | Its name | Matched C |
| `0x8016524C` | [drawChallengeLevelSelectMenu](../src/auto/text_80160C8C_.c "[[drawChallengeLevelSelectMenu]]") |  | Its name | Matched C |
| `0x8016A438` | [drawFadingRecordEntries](../src/auto/text_8016A0AC_.c "[[drawFadingRecordEntries]]") |  | Its name | Not matched yet |
| `0x8016D5B8` | [buildRingGemRenderObjects](../src/auto/text_8016B79C_.c "[[buildRingGemRenderObjects]]") |  | Its name | Matched C |
| `0x8016E328` | [drawCrushHudInfoPanels](../src/auto/text_8016B79C_.c "[[drawCrushHudInfoPanels]]") |  | Its name | Matched C |
| `0x8016FD60` | [copyUiDrawRecord](../src/auto/text_8016B79C_.c "[[copyUiDrawRecord]]") |  | Its name | Matched C |
| `0x8017188C` | [drawInterludeBanners](../src/auto/text_80171698_.c "[[drawInterludeBanners]]") |  | Its name | Matched C |
| `0x8017248C` | [drawTargetMarker](../src/auto/text_80171D10_.c "[[drawTargetMarker]]") |  | Its name | Matched C |
| `0x80174794` | [drawOpponentTargetMarkers](../src/auto/text_80171D10_.c "[[drawOpponentTargetMarkers]]") |  | Its name | Matched C |
| `0x8018A654` | [loadCarRenderResources](../src/auto/text_8018185C_.c "[[loadCarRenderResources]]") |  | Its name | Not matched yet |
| `0x8018A6F4` | [releaseCarRenderResources](../src/auto/text_8018185C_.c "[[releaseCarRenderResources]]") |  | Its name | Matched C |
| `0x8018BDEC` | [drawTexturePatternWireframe](../src/auto/text_8018185C_.c "[[drawTexturePatternWireframe]]") |  | Its name | Matched C |
| `0x8018BF44` | [initDefaultModelDrawFlags](../src/auto/text_8018185C_.c "[[initDefaultModelDrawFlags]]") |  | Its name | Matched C |
| `0x8019F248` | [drawShapeBeamSphere](../src/auto/text_80198F14.cpp "[[drawShapeBeamSphere]]") |  | Its name | Matched C |
| `0x801A17B8` | [debugDrawCapsule](../src/auto/text_80198F14.cpp "[[debugDrawCapsule]]") |  | Its name | Matched C |
| `0x801A1CA0` | [debugDrawCapsuleAxes](../src/auto/text_80198F14.cpp "[[debugDrawCapsuleAxes]]") |  | Its name | Matched C |
| `0x801A22A4` | [debugDrawObjectTransform](../src/auto/text_80198F14.cpp "[[debugDrawObjectTransform]]") |  | Its name | Matched C |
| `0x801A2CAC` | [drawChildBeamSphereSingleRadius](../src/auto/text_80198F14.cpp "[[drawChildBeamSphereSingleRadius]]") |  | Its name | Matched C |
| `0x801A3174` | [drawChildBeamSphere](../src/auto/text_80198F14.cpp "[[drawChildBeamSphere]]") |  | Its name | Matched C |
| `0x801A3190` | [initPolyShape](../src/auto/text_80198F14.cpp "[[initPolyShape]]") |  | Its name | Not matched yet |
| `0x801A3BE0` | [debugDrawPolyBeams](../src/auto/text_80198F14.cpp "[[debugDrawPolyBeams]]") |  | Its name | Matched C |
| `0x801A3DAC` | [initMeshShape](../src/auto/text_80198F14.cpp "[[initMeshShape]]") |  | Its name | Not matched yet |
| `0x801A3F5C` | [initInlineMeshShape](../src/auto/text_80198F14.cpp "[[initInlineMeshShape]]") |  | Its name | Matched C |
| `0x801A44C4` | [debugDrawMeshWireframe](../src/auto/text_80198F14.cpp "[[debugDrawMeshWireframe]]") |  | Its name | Matched C |
| `0x801A4E28` | [initTrackMesh](../src/auto/text_80198F14.cpp "[[initTrackMesh]]") |  | Its name | Matched C |
| `0x801A4E54` | [releaseTrackMesh](../src/auto/text_80198F14.cpp "[[releaseTrackMesh]]") |  | Its name | Matched C |
| `0x801A4E88` | [rayCastTrackMesh](../src/auto/text_80198F14.cpp "[[rayCastTrackMesh]]") |  | Its name | Matched C |
| `0x801ACF94` | [emitFenceRopeMeshEvents](../src/auto/text_801A9660_.c "[[emitFenceRopeMeshEvents]]") |  | Its name | Matched C |
| `0x801AD5F0` | [emitFenceRopeMeshEventsThunk](../src/auto/text_801A9660_.c "[[emitFenceRopeMeshEventsThunk]]") |  | Its name | Matched C |
| `0x801B64B4` | [handleWorldEventDraw](../src/auto/text_801B64B4_.c "[[handleWorldEventDraw]]") |  | Its name | Not matched yet |
| `0x801B6604` | [registerWorldEventDebugDrawHandler](../src/auto/text_801B64B4_.c "[[registerWorldEventDebugDrawHandler]]") |  | Its name | Matched C |
| `0x801B8820` | [drawArenaMaster](../src/auto/text_801B81E0_.c "[[drawArenaMaster]]") |  | Its name | Matched C |
| `0x801B8834` | [drawTorchEffects](../src/auto/text_801B81E0_.c "[[drawTorchEffects]]") |  | Its name | Matched C |
| `0x801B8874` | [drawAwardsStep](../src/auto/text_801B81E0_.c "[[drawAwardsStep]]") |  | Its name | Matched C |
| `0x801C11C0` | [\_\_dt\_\_Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv](../src/auto/text_801C109C.cpp "[[__dt__Q216J2DAnmTexPattern27J2DAnmTexPatternTIMGPointerFv]]") |  | Its name | Matched C |
| `0x801C1C7C` | [destroyTexPatternAnimation](../src/auto/text_801C109C.cpp "[[destroyTexPatternAnimation]]") |  | Its name | Matched C |
| `0x801C2BDC` | [extractPolyShapeData](../src/auto/text_801C109C.cpp "[[extractPolyShapeData]]") |  | Its name | Matched C |
| `0x801C2BF8` | [drawMeshWireframe](../src/auto/text_801C109C.cpp "[[drawMeshWireframe]]") |  | Its name | Matched C |
| `0x801C94B8` | [drawOverlayTextUp3Alias](../src/auto/text_801C2F58_.c "[[drawOverlayTextUp3Alias]]") |  | Its name | Matched C |
| `0x801C94BC` | [drawScreenRectThunk](../src/auto/text_801C2F58_.c "[[drawScreenRectThunk]]") |  | Its name | Matched C |
| `0x801C94C0` | [drawDebugConsoleLine](../src/auto/text_801C2F58_.c "[[drawDebugConsoleLine]]") |  | Its name | Matched C |
| `0x801C9830` | [noopTextFieldDraw](../src/auto/text_801C2F58_.c "[[noopTextFieldDraw]]") |  | Its name | Matched C |
| `0x801CA1C4` | [drawEntryDetails](../src/auto/text_801C2F58_.c "[[drawEntryDetails]]") |  | Its name | Matched C |
| `0x801CA5A8` | [drawTimelineSelectionDetails](../src/auto/text_801C2F58_.c "[[drawTimelineSelectionDetails]]") |  | Its name | Matched C |
| `0x801CF080` | [queryMeshPointsNear](../src/auto/text_801CF080_.c "[[queryMeshPointsNear]]") |  | Its name | Not matched yet |
| `0x801CF828` | [MeshRayCast\_801CF828](../src/auto/text_801CF080_.c "[[MeshRayCast_801CF828]]") |  | Its name | Matched C |
| `0x801CFA48` | [swapMeshBytes](../src/auto/text_801CF080_.c "[[swapMeshBytes]]") |  | Its name | Not matched yet |
| `0x801CFEAC` | [loadTrackMesh](../src/auto/text_801CF080_.c "[[loadTrackMesh]]") |  | Its name | Matched C |
| `0x801CFF18` | [drawMeshWireframeBeams](../src/auto/text_801CF080_.c "[[drawMeshWireframeBeams]]") |  | Its name | Matched C |
| `0x801D1C68` | [relocateCarMesh](../src/auto/text_801D1C68_.c "[[relocateCarMesh]]") |  | Its name | Not matched yet |
| `0x801D2008` | [loadCarMesh](../src/auto/text_801D1C68_.c "[[loadCarMesh]]") |  | Its name | Matched C |
| `0x801D21B4` | [releaseCarMeshResource](../src/auto/text_801D1C68_.c "[[releaseCarMeshResource]]") |  | Its name | Matched C |
| `0x801D490C` | [drawRaceHudMessage](../src/auto/text_801D4734_.c "[[drawRaceHudMessage]]") |  | Its name | Matched C |
| `0x801D9B58` | [drawMorphMapScene](../src/auto/text_801D9090_.c "[[drawMorphMapScene]]") |  | Its name | Matched C |
| `0x801DE890` | [drawPopupExtras](../src/auto/text_801DE7E8_.c "[[drawPopupExtras]]") |  | Its name | Not matched yet |
| `0x801DF110` | [drawPopup](../src/auto/text_801DE7E8_.c "[[drawPopup]]") |  | Its name | Matched C |
| `0x801DFE44` | [drawArtPanelWithDefaultColor](../src/auto/text_801DF678_.c "[[drawArtPanelWithDefaultColor]]") |  | Its name | Matched C |
| `0x801DFE50` | [drawArtPanelDefaultColor](../src/auto/text_801DF678_.c "[[drawArtPanelDefaultColor]]") |  | Its name | Matched C |
| `0x801DFEB8` | [drawArtPanelThroughObject](../src/auto/text_801DF678_.c "[[drawArtPanelThroughObject]]") |  | Its name | Matched C |
| `0x801DFFB4` | [drawWhiteoutFlash](../src/auto/text_801DF678_.c "[[drawWhiteoutFlash]]") |  | Its name | Matched C |
| `0x801E1384` | [drawBoostArea](../src/auto/text_801E0710_.c "[[drawBoostArea]]") |  | Its name | Not matched yet |
| `0x801E370C` | [drawTransformAxisFrame](../src/auto/text_801E3640_.c "[[drawTransformAxisFrame]]") |  | Its name | Matched C |
| `0x801E3C04` | [initWhiteTextureAndSphereModel](../src/auto/text_801E3640_.c "[[initWhiteTextureAndSphereModel]]") |  | Its name | Matched C |
| `0x801E3C88` | [releaseWhiteTextureAndSphereModel](../src/auto/text_801E3640_.c "[[releaseWhiteTextureAndSphereModel]]") |  | Its name | Matched C |
| `0x801E3FC8` | [drawSphereAt](../src/auto/text_801E3640_.c "[[drawSphereAt]]") |  | Its name | Matched C |
| `0x801E4040` | [drawGradientBeam](../src/auto/text_801E3640_.c "[[drawGradientBeam]]") |  | Its name | Not matched yet |
| `0x801E41D8` | [drawSolidBeam](../src/auto/text_801E3640_.c "[[drawSolidBeam]]") |  | Its name | Matched C |
| `0x801E43BC` | [drawFrameAxes](../src/auto/text_801E3640_.c "[[drawFrameAxes]]") |  | Its name | Matched C |
| `0x801E44F4` | [debugDrawScaledTransformAxes](../src/auto/text_801E3640_.c "[[debugDrawScaledTransformAxes]]") |  | Its name | Matched C |
| `0x801E45CC` | [drawDebugPanel](../src/auto/text_801E45CC_.c "[[drawDebugPanel]]") |  | Its name | Matched C |
| `0x801E4BEC` | [drawFormattedText](../src/auto/text_801E4A2C_.c "[[drawFormattedText]]") |  | Its name | Matched C |
| `0x801E4DBC` | [drawCountedTextLine](../src/auto/text_801E4A2C_.c "[[drawCountedTextLine]]") |  | Its name | Matched C |
| `0x801E4E44` | [flushMeshBatch](../src/auto/text_801E4E44_.c "[[flushMeshBatch]]") |  | Its name | Matched C |
| `0x801E4F20` | [beginMeshPass](../src/auto/text_801E4E44_.c "[[beginMeshPass]]") |  | Its name | Matched C |
| `0x801E4F3C` | [addMeshVertex](../src/auto/text_801E4E44_.c "[[addMeshVertex]]") |  | Its name | Matched C |
| `0x801E4FF4` | [endMeshPass](../src/auto/text_801E4E44_.c "[[endMeshPass]]") |  | Its name | Matched C |
| `0x801E5370` | [beginMeshPassMode3](../src/auto/text_801E4E44_.c "[[beginMeshPassMode3]]") |  | Its name | Matched C |
| `0x801E58FC` | [endMeshPassMode3](../src/auto/text_801E4E44_.c "[[endMeshPassMode3]]") |  | Its name | Matched C |
| `0x801E75C8` | [drawAnimNodeModel](../src/auto/text_801E68D4_.c "[[drawAnimNodeModel]]") |  | Its name | Matched C |
| `0x801E76A8` | [initGenericDrawList](../src/auto/text_801E76A8_.c "[[initGenericDrawList]]") |  | Its name | Matched C |
| `0x801E7730` | [dtGenericDrawList](../src/auto/text_801E76A8_.c "[[dtGenericDrawList]]") |  | Its name | Matched C |
| `0x801E7790` | [addDrawListVertex](../src/auto/text_801E76A8_.c "[[addDrawListVertex]]") |  | Its name | Matched C |
| `0x801E7828` | [drawGenericDrawList](../src/auto/text_801E76A8_.c "[[drawGenericDrawList]]") |  | Its name | Matched C |
| `0x801E7840` | [createGenericDrawList](../src/auto/text_801E76A8_.c "[[createGenericDrawList]]") |  | Its name | Matched C |
| `0x801E7888` | [deleteGenericDrawListThunk](../src/auto/text_801E76A8_.c "[[deleteGenericDrawListThunk]]") |  | Its name | Matched C |
| `0x801E7890` | [addDrawListVertexThunk](../src/auto/text_801E76A8_.c "[[addDrawListVertexThunk]]") |  | Its name | Matched C |
| `0x801E7894` | [drawGenericDrawListThunk](../src/auto/text_801E76A8_.c "[[drawGenericDrawListThunk]]") |  | Its name | Matched C |
| `0x801E8148` | [drawSceneObjects](../src/auto/text_801E78D8_.c "[[drawSceneObjects]]") |  | Its name | Matched C |
| `0x801E8410` | [drawPlayerScene](../src/auto/text_801E78D8_.c "[[drawPlayerScene]]") |  | Its name | Matched C |
| `0x801E8718` | [getPlayerDrawListSlot](../src/auto/text_801E78D8_.c "[[getPlayerDrawListSlot]]") |  | Its name | Matched C |
| `0x801E88B4` | [getPlayerViewportRect](../src/auto/text_801E78D8_.c "[[getPlayerViewportRect]]") |  | Its name | Matched C |
| `0x801E95DC` | [drawCourseModel](../src/auto/text_801E78D8_.c "[[drawCourseModel]]") |  | Its name | Matched C |
| `0x801EAD5C` | [drawModelInstanceWithObjectTransform](../src/auto/text_801EAB2C_.c "[[drawModelInstanceWithObjectTransform]]") |  | Its name | Matched C |
| `0x801EB128` | [resetRenderScaleFactors](../src/auto/text_801EAFD4_.c "[[resetRenderScaleFactors]]") |  | Its name | Matched C |
| `0x801EBEF4` | [setRenderScaleXSquared](../src/auto/text_801EAFD4_.c "[[setRenderScaleXSquared]]") |  | Its name | Matched C |
| `0x801EBF00` | [drawWeatherLayer](../src/auto/text_801EAFD4_.c "[[drawWeatherLayer]]") |  | Its name | Matched C |
| `0x801EC1D4` | [initSavedRenderStateLights](../src/auto/text_801EC1D4_.c "[[initSavedRenderStateLights]]") |  | Its name | Matched C |
| `0x801EC1F8` | [getSavedRenderState](../src/auto/text_801EC1D4_.c "[[getSavedRenderState]]") |  | Its name | Matched C |
| `0x801EC750` | [constructVehicleRenderObject](../src/auto/text_801EC1D4_.c "[[constructVehicleRenderObject]]") |  | Its name | Not matched yet |
| `0x801EC9CC` | [destroyVehicleRenderObject](../src/auto/text_801EC1D4_.c "[[destroyVehicleRenderObject]]") |  | Its name | Matched C |
| `0x801ECC70` | [applyOwnerDrawScaleToRender](../src/auto/text_801EC1D4_.c "[[applyOwnerDrawScaleToRender]]") |  | Its name | Matched C |
| `0x801ECCE0` | [drawVehiclesForPass](../src/auto/text_801EC1D4_.c "[[drawVehiclesForPass]]") |  | Its name | Matched C |
| `0x801ECFE0` | [drawVehicleParts](../src/auto/text_801EC1D4_.c "[[drawVehicleParts]]") |  | Its name | Matched C |
| `0x801ED2D0` | [drawVehicleWheels](../src/auto/text_801EC1D4_.c "[[drawVehicleWheels]]") |  | Its name | Matched C |
| `0x801ED354` | [drawPlayerVehicle](../src/auto/text_801EC1D4_.c "[[drawPlayerVehicle]]") |  | Its name | Matched C |
| `0x801ED46C` | [drawLeftoverVehicleParts](../src/auto/text_801EC1D4_.c "[[drawLeftoverVehicleParts]]") |  | Its name | Matched C |
| `0x801ED68C` | [drawVehiclesPlainPass](../src/auto/text_801EC1D4_.c "[[drawVehiclesPlainPass]]") |  | Its name | Matched C |
| `0x801ED694` | [drawVehiclesEffectPass](../src/auto/text_801EC1D4_.c "[[drawVehiclesEffectPass]]") |  | Its name | Matched C |
| `0x801ED69C` | [drawPlayerInteriorView](../src/auto/text_801EC1D4_.c "[[drawPlayerInteriorView]]") |  | Its name | Matched C |
| `0x801ED718` | [drawVehicleInteriorView](../src/auto/text_801EC1D4_.c "[[drawVehicleInteriorView]]") |  | Its name | Not matched yet |
| `0x801EE0C8` | [getRenderObjectModel](../src/auto/text_801EC1D4_.c "[[getRenderObjectModel]]") |  | Its name | Matched C |
| `0x801EE0D0` | [getRenderObjectWheelTireRadius](../src/auto/text_801EC1D4_.c "[[getRenderObjectWheelTireRadius]]") |  | Its name | Matched C |
| `0x801EE0E0` | [initVehicleRenderConfig](../src/auto/text_801EC1D4_.c "[[initVehicleRenderConfig]]") |  | Its name | Matched C |
| `0x801EEC68` | [releaseVehicleRenderModel](../src/auto/text_801EC1D4_.c "[[releaseVehicleRenderModel]]") |  | Its name | Matched C |
| `0x801EEEB0` | [constructHeapVehicleRenderObject](../src/auto/text_801EC1D4_.c "[[constructHeapVehicleRenderObject]]") |  | Its name | Matched C |
| `0x801EEEEC` | [\_\_dt\_\_HeapVehicleRenderObject](../src/auto/text_801EC1D4_.c "[[__dt__HeapVehicleRenderObject]]") |  | Its name | Matched C |
| `0x801EEF44` | [bindVehicleRenderObjects](../src/auto/text_801EC1D4_.c "[[bindVehicleRenderObjects]]") |  | Its name | Matched C |
| `0x801F131C` | [drawWheelInstanceIfVisible](../src/auto/text_801EFF4C_.c "[[drawWheelInstanceIfVisible]]") |  | Its name | Matched C |
| `0x801F1378` | [drawDetachedWheel](../src/auto/text_801EFF4C_.c "[[drawDetachedWheel]]") |  | Its name | Matched C |
| `0x801F13F4` | [drawWheelDetailModelIfVisible](../src/auto/text_801EFF4C_.c "[[drawWheelDetailModelIfVisible]]") |  | Its name | Matched C |
| `0x801F1474` | [drawPartModelIfVisible](../src/auto/text_801EFF4C_.c "[[drawPartModelIfVisible]]") |  | Its name | Matched C |
| `0x801F163C` | [drawWheelInstance](../src/auto/text_801EFF4C_.c "[[drawWheelInstance]]") |  | Its name | Matched C |
| `0x801F1AD0` | [drawWorldObjectModel](../src/auto/text_801EFF4C_.c "[[drawWorldObjectModel]]") |  | Its name | Matched C |
| `0x801F24D4` | [drawModelInstanceList](../src/auto/text_801F1C24_.c "[[drawModelInstanceList]]") |  | Its name | Matched C |
| `0x801F2514` | [drawModelInstanceTree](../src/auto/text_801F1C24_.c "[[drawModelInstanceTree]]") |  | Its name | Matched C |
| `0x801F2570` | [drawModelInstanceTreeUnrolled](../src/auto/text_801F1C24_.c "[[drawModelInstanceTreeUnrolled]]") |  | Its name | Matched C |
| `0x801F2D84` | [drawAxisFacing](../src/auto/text_801F1C24_.c "[[drawAxisFacing]]") |  | Its name | Matched C |
| `0x801F2DD4` | [drawPointFacing](../src/auto/text_801F1C24_.c "[[drawPointFacing]]") |  | Its name | Matched C |
| `0x801F2E88` | [drawCameraFacingBillboards](../src/auto/text_801F1C24_.c "[[drawCameraFacingBillboards]]") |  | Its name | Matched C |
| `0x801F3124` | [copyBillboardVertex](../src/auto/text_801F1C24_.c "[[copyBillboardVertex]]") |  | Its name | Matched C |
| `0x801F37A4` | [setWeatherDrawColor](../src/auto/text_801F1C24_.c "[[setWeatherDrawColor]]") |  | Its name | Matched C |
| `0x801F3C04` | [panicFogColorTMHDraw](../src/auto/text_801F1C24_.c "[[panicFogColorTMHDraw]]") |  | Its name | Matched C |
| `0x801F3F88` | [noopInstanceDrawStub](../src/auto/text_801F1C24_.c "[[noopInstanceDrawStub]]") |  | Its name | Matched C |
| `0x801F3F8C` | [drawInstancesWithDistanceFade](../src/auto/text_801F1C24_.c "[[drawInstancesWithDistanceFade]]") |  | Its name | Matched C |
| `0x801F4280` | [drawFlareSourceNoop](../src/auto/text_801F1C24_.c "[[drawFlareSourceNoop]]") |  | Its name | Matched C |
| `0x801F4378` | [addWaveDrawEntry](../src/auto/text_801F1C24_.c "[[addWaveDrawEntry]]") |  | Its name | Matched C |
| `0x801F4480` | [drawNodesFacingAwayFromCamera](../src/auto/text_801F1C24_.c "[[drawNodesFacingAwayFromCamera]]") |  | Its name | Matched C |
| `0x801F44DC` | [addFacingDrawEntry](../src/auto/text_801F1C24_.c "[[addFacingDrawEntry]]") |  | Its name | Matched C |
| `0x801F49F4` | [noopSpinDrawStub](../src/auto/text_801F1C24_.c "[[noopSpinDrawStub]]") |  | Its name | Matched C |
| `0x801F49F8` | [drawMlistModelsWithDistanceFade](../src/auto/text_801F1C24_.c "[[drawMlistModelsWithDistanceFade]]") |  | Its name | Matched C |
| `0x801F4B18` | [drawFlaggedWaveModels](../src/auto/text_801F1C24_.c "[[drawFlaggedWaveModels]]") |  | Its name | Matched C |
| `0x801F4C34` | [clearDrawFlagIfFacingCamera](../src/auto/text_801F1C24_.c "[[clearDrawFlagIfFacingCamera]]") |  | Its name | Matched C |
| `0x801F4CA0` | [noopMlistDrawStub](../src/auto/text_801F1C24_.c "[[noopMlistDrawStub]]") |  | Its name | Matched C |
| `0x801F4DCC` | [drawClothEntries](../src/auto/text_801F4CD8_.c "[[drawClothEntries]]") |  | Its name | Matched C |
| `0x801F6880` | [drawClothMesh](../src/auto/text_801F4CD8_.c "[[drawClothMesh]]") |  | Its name | Not matched yet |
| `0x801F6B98` | [drawClothGroupEntries](../src/auto/text_801F4CD8_.c "[[drawClothGroupEntries]]") |  | Its name | Matched C |
| `0x801F6EC0` | [drawVisibleClothMeshes](../src/auto/text_801F4CD8_.c "[[drawVisibleClothMeshes]]") |  | Its name | Matched C |
| `0x801F7220` | [drawClothGroupMeshes](../src/auto/text_801F4CD8_.c "[[drawClothGroupMeshes]]") |  | Its name | Matched C |
| `0x801F73E8` | [drawUniformClothGroup](../src/auto/text_801F4CD8_.c "[[drawUniformClothGroup]]") |  | Its name | Matched C |
| `0x801F73F8` | [drawManualClothGroup](../src/auto/text_801F4CD8_.c "[[drawManualClothGroup]]") |  | Its name | Matched C |
| `0x801F9FA0` | [clear\_\_Q211J2DBloSaver19CTextureNameConnectFv](../src/auto/text_801F7A0C.cpp "[[clear__Q211J2DBloSaver19CTextureNameConnectFv]]") |  | Its name | Matched C |
| `0x801FA550` | [drawModelNodes](../src/auto/text_801F7A0C.cpp "[[drawModelNodes]]") |  | Its name | Matched C |
| `0x801FA618` | [drawBatchedGobs](../src/auto/text_801F7A0C.cpp "[[drawBatchedGobs]]") |  | Its name | Matched C |
| `0x801FA738` | [drawBatchedStaticGobs](../src/auto/text_801F7A0C.cpp "[[drawBatchedStaticGobs]]") |  | Its name | Matched C |
| `0x801FB354` | [drawObstacleInstance](../src/auto/text_801F7A0C.cpp "[[drawObstacleInstance]]") |  | Its name | Matched C |
| `0x801FBD04` | [getDefaultFacingDrawMask](../src/auto/text_801F7A0C.cpp "[[getDefaultFacingDrawMask]]") |  | Its name | Matched C |
| `0x801FBD0C` | [getFacingDrawMask](../src/auto/text_801F7A0C.cpp "[[getFacingDrawMask]]") |  | Its name | Matched C |
| `0x801FBD94` | [getFacingDrawMaskXAxis](../src/auto/text_801F7A0C.cpp "[[getFacingDrawMaskXAxis]]") |  | Its name | Matched C |
| `0x801FC720` | [drawGobNode](../src/auto/text_801F7A0C.cpp "[[drawGobNode]]") |  | Its name | Matched C |
| `0x801FCAC0` | [drawActiveDrone](../src/auto/text_801FC914.cpp "[[drawActiveDrone]]") |  | Its name | Matched C |
| `0x801FCFC8` | [drawDroneObject](../src/auto/text_801FC914.cpp "[[drawDroneObject]]") |  | Its name | Matched C |
| `0x801FE510` | [drawModelInstanceChain](../src/auto/text_801FC914.cpp "[[drawModelInstanceChain]]") |  | Its name | Matched C |
| `0x801FEFB4` | [drawLargeDronePools](../src/auto/text_801FC914.cpp "[[drawLargeDronePools]]") |  | Its name | Matched C |
| `0x801FF108` | [drawDroneManager](../src/auto/text_801FC914.cpp "[[drawDroneManager]]") |  | Its name | Matched C |
| `0x801FF420` | [drawDronePoolGroups](../src/auto/text_801FC914.cpp "[[drawDronePoolGroups]]") |  | Its name | Matched C |
| `0x801FF644` | [drawDroneGroup](../src/auto/text_801FC914.cpp "[[drawDroneGroup]]") |  | Its name | Matched C |
| `0x801FF770` | [drawDronePoolTable](../src/auto/text_801FC914.cpp "[[drawDronePoolTable]]") |  | Its name | Matched C |
| `0x801FF994` | [drawDronePoolObjects](../src/auto/text_801FC914.cpp "[[drawDronePoolObjects]]") |  | Its name | Matched C |
| `0x8020268C` | [drawCachedModels](../src/auto/text_80202218_.c "[[drawCachedModels]]") |  | Its name | Matched C |
| `0x802029FC` | [drawModPoolWaveModels](../src/auto/text_80202218_.c "[[drawModPoolWaveModels]]") |  | Its name | Matched C |
| `0x80202BFC` | [drawShadowMapPasses](../src/auto/text_80202BE4_.c "[[drawShadowMapPasses]]") |  | Its name | Matched C |
| `0x80202D50` | [selectMapTextureByPitch](../src/auto/text_80202BE4_.c "[[selectMapTextureByPitch]]") |  | Its name | Not matched yet |
| `0x80202F58` | [drawShadowMapEnvViewAndArrows](../src/auto/text_80202BE4_.c "[[drawShadowMapEnvViewAndArrows]]") |  | Its name | Not matched yet |
| `0x802036E4` | [drawMapMeshQuads](../src/auto/text_80202BE4_.c "[[drawMapMeshQuads]]") |  | Its name | Not matched yet |
| `0x802039CC` | [drawNearbyMapMeshQuads](../src/auto/text_80202BE4_.c "[[drawNearbyMapMeshQuads]]") |  | Its name | Matched C |
| `0x80203A88` | [drawShadowMapOverlayMeshes](../src/auto/text_80202BE4_.c "[[drawShadowMapOverlayMeshes]]") |  | Its name | Not matched yet |
| `0x80203B20` | [renderShadowMapFrame](../src/auto/text_80202BE4_.c "[[renderShadowMapFrame]]") |  | Its name | Not matched yet |
| `0x80203C50` | [loadShadowMapTextures](../src/auto/text_80202BE4_.c "[[loadShadowMapTextures]]") |  | Its name | Matched C |
| `0x80203D84` | [releaseTextureHandle](../src/auto/text_80202BE4_.c "[[releaseTextureHandle]]") |  | Its name | Matched C |
| `0x80203EC0` | [noopSceneDrawHook](../src/auto/text_80202BE4_.c "[[noopSceneDrawHook]]") |  | Its name | Matched C |
| `0x80203EC4` | [bindShadowMapTexture](../src/auto/text_80202BE4_.c "[[bindShadowMapTexture]]") |  | Its name | Matched C |
| `0x80203EF4` | [drawShadowMapIfEnabled](../src/auto/text_80202BE4_.c "[[drawShadowMapIfEnabled]]") |  | Its name | Matched C |
| `0x80203F0C` | [endSceneDrawGroupHook](../src/auto/text_80202BE4_.c "[[endSceneDrawGroupHook]]") |  | Its name | Matched C |
| `0x80203F10` | [initTextureResourceDefaults](../src/auto/text_80203F10_.c "[[initTextureResourceDefaults]]") |  | Its name | Matched C |
| `0x80203F88` | [destroyTextureResourceList](../src/auto/text_80203F88_.c "[[destroyTextureResourceList]]") |  | Its name | Matched C |
| `0x8020403C` | [debugDrawEnabledFlag](../src/auto/text_80203F88_.c "[[debugDrawEnabledFlag]]") |  | Its name | Matched C |
| `0x80204044` | [drawDebugWorldPoint](../src/auto/text_80203F88_.c "[[drawDebugWorldPoint]]") |  | Its name | Matched C |
| `0x802044E8` | [drawTuneDashGui](../src/auto/text_80204330_.c "[[drawTuneDashGui]]") |  | Its name | Not matched yet |
| `0x802057A8` | [drawSplitScreenVertex](../src/auto/text_802057A8_.c "[[drawSplitScreenVertex]]") |  | Its name | Matched C |
| `0x80205850` | [drawSplitScreenDivider](../src/auto/text_802057A8_.c "[[drawSplitScreenDivider]]") |  | Its name | Matched C |
| `0x802059C0` | [drawSplitScreenRacerProgress](../src/auto/text_802057A8_.c "[[drawSplitScreenRacerProgress]]") |  | Its name | Matched C |
| `0x80205D5C` | [drawSplitScreenCenterBands](../src/auto/text_802057A8_.c "[[drawSplitScreenCenterBands]]") |  | Its name | Not matched yet |
| `0x80205FCC` | [drawSplitScreenStartFinishText](../src/auto/text_802057A8_.c "[[drawSplitScreenStartFinishText]]") |  | Its name | Not matched yet |
| `0x802061F8` | [loadSplitScreenCarTexture](../src/auto/text_802057A8_.c "[[loadSplitScreenCarTexture]]") |  | Its name | Matched C |
| `0x80206228` | [releaseCarTextureCache](../src/auto/text_802057A8_.c "[[releaseCarTextureCache]]") |  | Its name | Matched C |
| `0x8020625C` | [drawSplitScreenOverlay](../src/auto/text_802057A8_.c "[[drawSplitScreenOverlay]]") |  | Its name | Matched C |
| `0x8020BF58` | [drawSoundDash](../src/game/sounddash.c "[[drawSoundDash]]") |  | Its name | Matched C |
| `0x80215420` | [uiWidgetDrawStub](../src/auto/text_802115AC.cpp "[[uiWidgetDrawStub]]") |  | Its name | Matched C |
| `0x80215504` | [drawRecordText](../src/auto/text_802115AC.cpp "[[drawRecordText]]") |  | Its name | Matched C |
| `0x80215618` | [drawStampFrameAt](../src/auto/text_802115AC.cpp "[[drawStampFrameAt]]") |  | Its name | Matched C |
| `0x802157A8` | [drawGridItem](../src/auto/text_802115AC.cpp "[[drawGridItem]]") |  | Its name | Matched C |
| `0x80215B1C` | [forwardWidgetPreDraw](../src/auto/text_802115AC.cpp "[[forwardWidgetPreDraw]]") |  | Its name | Matched C |
| `0x802160AC` | [drawUiPointerPicture](../src/auto/text_80215E68_.c "[[drawUiPointerPicture]]") |  | Its name | Matched C |
| `0x80216194` | [renderThreeUiFrames](../src/auto/text_80215E68_.c "[[renderThreeUiFrames]]") |  | Its name | Matched C |
| `0x80216244` | [drawUiWindowGroups](../src/auto/text_80215E68_.c "[[drawUiWindowGroups]]") |  | Its name | Not matched yet |
| `0x802166B8` | [renderUiFrame](../src/auto/text_80215E68_.c "[[renderUiFrame]]") |  | Its name | Matched C |
| `0x80218574` | [UiMenu\_RenderChildren](../src/auto/text_80216D14_.c "[[UiMenu_RenderChildren]]") |  | Its name | Matched C |
| `0x802192A0` | [widgetPreDrawHook](../src/auto/text_80218E98.cpp "[[widgetPreDrawHook]]") |  | Its name | Matched C |
| `0x802195DC` | [drawMenuTextWidget](../src/auto/text_80218E98.cpp "[[drawMenuTextWidget]]") |  | Its name | Matched C |
| `0x80219660` | [drawWidgetText](../src/auto/text_80218E98.cpp "[[drawWidgetText]]") |  | Its name | Matched C |
| `0x80219FE0` | [drawArtWidget](../src/auto/text_80218E98.cpp "[[drawArtWidget]]") |  | Its name | Matched C |
| `0x8021AA18` | [drawCursorIcon](../src/auto/text_80218E98.cpp "[[drawCursorIcon]]") |  | Its name | Matched C |
| `0x8021AD10` | [drawAnimatedImageWidget](../src/auto/text_80218E98.cpp "[[drawAnimatedImageWidget]]") |  | Its name | Matched C |
| `0x8021B944` | [drawWidgetTextInLocalContext](../src/auto/text_80218E98.cpp "[[drawWidgetTextInLocalContext]]") |  | Its name | Matched C |
| `0x8021BC20` | [drawGridRow](../src/auto/text_80218E98.cpp "[[drawGridRow]]") |  | Its name | Matched C |
| `0x8021BD48` | [drawWidgetLabel](../src/auto/text_80218E98.cpp "[[drawWidgetLabel]]") |  | Its name | Matched C |
| `0x8021CB4C` | [drawSliderOnCanvas](../src/auto/text_80218E98.cpp "[[drawSliderOnCanvas]]") |  | Its name | Matched C |
| `0x8021CBBC` | [drawSlider](../src/auto/text_80218E98.cpp "[[drawSlider]]") |  | Its name | Matched C |
| `0x8021D378` | [drawOptionBlinkerArrows](../src/auto/text_80218E98.cpp "[[drawOptionBlinkerArrows]]") |  | Its name | Matched C |
| `0x8021D568` | [drawSelectedMenuEntry](../src/auto/text_80218E98.cpp "[[drawSelectedMenuEntry]]") |  | Its name | Matched C |
| `0x8021E3BC` | [drawListWidgetItems](../src/auto/text_80218E98.cpp "[[drawListWidgetItems]]") |  | Its name | Matched C |
| `0x8021E8DC` | [drawLabeledWidget](../src/auto/text_80218E98.cpp "[[drawLabeledWidget]]") |  | Its name | Matched C |
| `0x8021EC1C` | [drawTextBoxOnCanvas](../src/auto/text_80218E98.cpp "[[drawTextBoxOnCanvas]]") |  | Its name | Matched C |
| `0x8021EDA4` | [drawTextBox](../src/auto/text_80218E98.cpp "[[drawTextBox]]") |  | Its name | Matched C |
| `0x8021FC40` | [drawSliderWidgetHalves](../src/auto/text_80218E98.cpp "[[drawSliderWidgetHalves]]") |  | Its name | Matched C |
| `0x8021FD68` | [drawSliderWidget](../src/auto/text_80218E98.cpp "[[drawSliderWidget]]") |  | Its name | Matched C |
| `0x802200AC` | [drawValueSlider](../src/auto/text_80218E98.cpp "[[drawValueSlider]]") |  | Its name | Matched C |
| `0x80220B5C` | [drawSliderBarOnCanvas](../src/auto/text_80218E98.cpp "[[drawSliderBarOnCanvas]]") |  | Its name | Matched C |
| `0x80220C54` | [drawSliderBar](../src/auto/text_80218E98.cpp "[[drawSliderBar]]") |  | Its name | Matched C |
| `0x80220E08` | [drawWidgetPicture](../src/auto/text_80218E98.cpp "[[drawWidgetPicture]]") |  | Its name | Matched C |
| `0x802225E8` | [drawGTextItem](../src/auto/text_80218E98.cpp "[[drawGTextItem]]") |  | Its name | Matched C |
| `0x80222788` | [drawPictureObject](../src/auto/text_80218E98.cpp "[[drawPictureObject]]") |  | Its name | Matched C |
| `0x80222A3C` | [drawCollisionSpace](../src/auto/text_80218E98.cpp "[[drawCollisionSpace]]") |  | Its name | Matched C |
| `0x80223A58` | [drawSoundListRows](../src/auto/text_80218E98.cpp "[[drawSoundListRows]]") |  | Its name | Matched C |
| `0x80223C20` | [ImageWidget\_draw](../src/auto/text_80218E98.cpp "[[ImageWidget_draw]]") |  | Its name | Matched C |
| `0x8022419C` | [drawMovieWidget](../src/auto/text_80218E98.cpp "[[drawMovieWidget]]") |  | Its name | Matched C |
| `0x80224328` | [drawImageWidget](../src/auto/text_80218E98.cpp "[[drawImageWidget]]") |  | Its name | Matched C |
| `0x802248FC` | [renderIntensityFade](../src/auto/text_80218E98.cpp "[[renderIntensityFade]]") |  | Its name | Matched C |
| `0x80226F94` | [drawPictureWidget](../src/auto/text_80218E98.cpp "[[drawPictureWidget]]") |  | Its name | Matched C |
| `0x80227880` | [drawBoxFill](../src/auto/text_80218E98.cpp "[[drawBoxFill]]") |  | Its name | Matched C |
| `0x802278F0` | [drawBoxBorder](../src/auto/text_80218E98.cpp "[[drawBoxBorder]]") |  | Its name | Matched C |
| `0x80227C9C` | [drawBoxBackground](../src/auto/text_80218E98.cpp "[[drawBoxBackground]]") |  | Its name | Matched C |
| `0x80227DE8` | [drawTabItemBox](../src/auto/text_80218E98.cpp "[[drawTabItemBox]]") |  | Its name | Matched C |
| `0x80228010` | [drawTabItemSlider](../src/auto/text_80218E98.cpp "[[drawTabItemSlider]]") |  | Its name | Matched C |
| `0x8022854C` | [drawElementSw2Animation](../src/auto/text_80218E98.cpp "[[drawElementSw2Animation]]") |  | Its name | Matched C |
| `0x802285B8` | [drawSwfElement](../src/auto/text_80218E98.cpp "[[drawSwfElement]]") |  | Its name | Matched C |
| `0x80228A84` | [renderTextBox](../src/auto/text_80218E98.cpp "[[renderTextBox]]") |  | Its name | Matched C |
| `0x802299FC` | [drawBoxViaCallback](../src/auto/text_80218E98.cpp "[[drawBoxViaCallback]]") |  | Its name | Matched C |
| `0x80229F14` | [getTextWidgetIbeamGraphic](../src/auto/text_80218E98.cpp "[[getTextWidgetIbeamGraphic]]") |  | Its name | Matched C |
| `0x8022A574` | [drawModelIfPresent](../src/auto/text_80218E98.cpp "[[drawModelIfPresent]]") |  | Its name | Matched C |
| `0x8022AC1C` | [screenToViewportRect](../src/auto/text_8022A5E4_.c "[[screenToViewportRect]]") |  | Its name | Matched C |
| `0x8022B91C` | [UIStyle\_drawText](../src/auto/text_8022A5E4_.c "[[UIStyle_drawText]]") |  | Its name | Matched C |
| `0x8022BAD0` | [drawTextIntArgs](../src/auto/text_8022A5E4_.c "[[drawTextIntArgs]]") |  | Its name | Matched C |
| `0x8022BD40` | [drawStyledText](../src/auto/text_8022A5E4_.c "[[drawStyledText]]") |  | Its name | Not matched yet |
| `0x8022DB34` | [renderIntGaugeText](../src/auto/text_8022D228_.c "[[renderIntGaugeText]]") |  | Its name | Matched C |
| `0x8022F8CC` | [drawOverlayQuad](../src/auto/text_8022F248_.c "[[drawOverlayQuad]]") |  | Its name | Matched C |
| `0x80230090` | [initUIRenderer](../src/auto/text_80230090_.c "[[initUIRenderer]]") |  | Its name | Matched C |
| `0x80230114` | [shutdownUIRenderer](../src/auto/text_80230090_.c "[[shutdownUIRenderer]]") |  | Its name | Matched C |
| `0x80230150` | [drawScrollingOverlayQuad](../src/auto/text_80230090_.c "[[drawScrollingOverlayQuad]]") |  | Its name | Matched C |
| `0x802304EC` | [drawTextWithXWrap](../src/auto/text_80230090_.c "[[drawTextWithXWrap]]") |  | Its name | Matched C |
| `0x802307AC` | [drawTextWithYWrap](../src/auto/text_80230090_.c "[[drawTextWithYWrap]]") |  | Its name | Matched C |
| `0x80230924` | [drawSolidRect](../src/auto/text_80230090_.c "[[drawSolidRect]]") |  | Its name | Matched C |
| `0x80230B38` | [finalizeRenderShutdown](../src/auto/text_80230090_.c "[[finalizeRenderShutdown]]") |  | Its name | Matched C |
| `0x80231220` | [drawTexturedQuad](../src/auto/text_80230090_.c "[[drawTexturedQuad]]") |  | Its name | Matched C |
| `0x80231730` | [loadOutlineFontTexture](../src/auto/text_80231504_.c "[[loadOutlineFontTexture]]") |  | Its name | Matched C |
| `0x80231ADC` | [clearPictureDrawQueue](../src/auto/text_80231504_.c "[[clearPictureDrawQueue]]") |  | Its name | Matched C |
| `0x80231AF0` | [drawTextWithTransform](../src/auto/text_80231504_.c "[[drawTextWithTransform]]") |  | Its name | Not matched yet |
| `0x80231D84` | [drawTextPlain](../src/auto/text_80231504_.c "[[drawTextPlain]]") |  | Its name | Not matched yet |
| `0x80232040` | [drawTextLineCore](../src/auto/text_80231504_.c "[[drawTextLineCore]]") |  | Its name | Matched C |
| `0x80232578` | [loadFontTexture](../src/auto/text_80231504_.c "[[loadFontTexture]]") |  | Its name | Matched C |
| `0x80232B80` | [setTextRenderHook](../src/auto/text_80231504_.c "[[setTextRenderHook]]") |  | Its name | Matched C |
| `0x80232BA4` | [drawTextLine](../src/auto/text_80231504_.c "[[drawTextLine]]") |  | Its name | Matched C |
| `0x80232C50` | [drawJustifiedTextLine](../src/auto/text_80231504_.c "[[drawJustifiedTextLine]]") |  | Its name | Matched C |
| `0x80232D3C` | [drawTextLineFlags](../src/auto/text_80231504_.c "[[drawTextLineFlags]]") |  | Its name | Matched C |
| `0x80232DF4` | [drawFontText](../src/auto/text_80231504_.c "[[drawFontText]]") |  | Its name | Matched C |
| `0x80233010` | [Text\_drawWordWrapped](../src/auto/text_80231504_.c "[[Text_drawWordWrapped]]") |  | Its name | Matched C |
| `0x802335F0` | [drawTextDefault](../src/auto/text_80231504_.c "[[drawTextDefault]]") |  | Its name | Matched C |
| `0x80233600` | [drawText](../src/auto/text_80231504_.c "[[drawText]]") |  | Its name | Matched C |
| `0x802336AC` | [drawTextFormatted](../src/auto/text_80231504_.c "[[drawTextFormatted]]") |  | Its name | Matched C |

478 more are in decompdecomp.

## Library functions

| Address | Function | Library | What it does | Recognised by |
| --- | --- | --- | --- | --- |
| `0x8005AD3C` | [VIGetTvFormat](../src/revolution/VI/vi.c "[[VIGetTvFormat]]") | SDK |  | Library detection |
