# Collision

How the game tells what touches what: its collision data and the functions that test it.

## Formats

Recognised in the game file. A tentative one looks right but nothing in the game's code confirms it yet.

ROM Explorer can't read this project's game image, so its data hasn't been looked at.

## The game's functions

The game's own code for collision, and why each function is listed. A reason is a lead, not proof of what the function does.

| Address | Function | What it does | Why it's here | Based on |
| --- | --- | --- | --- | --- |
| `0x8001E014` | [\_\_dt\_\_14CollisionSpaceFv](../src/auto/text_8001DA5C.cpp "[[__dt__14CollisionSpaceFv]]") |  | Its name | Matched C |
| `0x800811AC` | [btm\_sec\_collision\_timeout](../src/auto/text_8007F588.c "[[btm_sec_collision_timeout]]") |  | Its name | Matched C |
| `0x80137140` | [carsCollisionTouch](../src/auto/text_801368F8_.c "[[carsCollisionTouch]]") |  | Its name | Matched C |
| `0x8015180C` | [resolveCollisionResponse](../src/auto/text_801491B8_.c "[[resolveCollisionResponse]]") |  | Its name | Matched C |
| `0x80151914` | [noopCollisionClearHandler](../src/auto/text_801491B8_.c "[[noopCollisionClearHandler]]") |  | Its name | Matched C |
| `0x801784AC` | [collisionRaycast](../src/auto/text_80177814_.c "[[collisionRaycast]]") |  | Its name | Matched C |
| `0x801784DC` | [raycastGroundDown](../src/auto/text_80177814_.c "[[raycastGroundDown]]") |  | Its name | Matched C |
| `0x801792F4` | [setSecondaryCollisionGroupThunk](../src/auto/text_80177814_.c "[[setSecondaryCollisionGroupThunk]]") |  | Its name | Matched C |
| `0x8017AD08` | [setupBoxCollisionVolume](../src/auto/text_80179D08_.c "[[setupBoxCollisionVolume]]") |  | Its name | Matched C |
| `0x80182DF4` | [buildVehicleCollisionGroup](../src/auto/text_8018185C_.c "[[buildVehicleCollisionGroup]]") |  | Its name | Not matched yet |
| `0x80193604` | [handleTruckCollision](../src/auto/text_8019309C_.c "[[handleTruckCollision]]") |  | Its name | Matched C |
| `0x8019D484` | [intersectMovingLines](../src/auto/text_80198F14.cpp "[[intersectMovingLines]]") |  | Its name | Not matched yet |
| `0x8019DDFC` | [intersectRaySphere](../src/auto/text_80198F14.cpp "[[intersectRaySphere]]") |  | Its name | Matched C |
| `0x8019E2D0` | [intersectRayOBB](../src/auto/text_80198F14.cpp "[[intersectRayOBB]]") |  | Its name | Not matched yet |
| `0x8019F064` | [dispatchShapeCollision](../src/auto/text_80198F14.cpp "[[dispatchShapeCollision]]") |  | Its name | Matched C |
| `0x8019F1A4` | [applyShapeCollisionResponse](../src/auto/text_80198F14.cpp "[[applyShapeCollisionResponse]]") |  | Its name | Matched C |
| `0x8019F1B4` | [intersectRayWithShapeSphere](../src/auto/text_80198F14.cpp "[[intersectRayWithShapeSphere]]") |  | Its name | Matched C |
| `0x8019F560` | [shapeCollisionResponseAlias](../src/auto/text_80198F14.cpp "[[shapeCollisionResponseAlias]]") |  | Its name | Matched C |
| `0x8019FFD8` | [initCollisionGroup](../src/auto/text_80198F14.cpp "[[initCollisionGroup]]") |  | Its name | Matched C |
| `0x801A0040` | [destroyCollisionGroup](../src/auto/text_80198F14.cpp "[[destroyCollisionGroup]]") |  | Its name | Matched C |
| `0x801A0378` | [addCollisionGroupChild](../src/auto/text_80198F14.cpp "[[addCollisionGroupChild]]") |  | Its name | Matched C |
| `0x801A1148` | [raycastGroupChildren](../src/auto/text_80198F14.cpp "[[raycastGroupChildren]]") |  | Its name | Matched C |
| `0x801A1474` | [scaleCollisionGroup](../src/auto/text_80198F14.cpp "[[scaleCollisionGroup]]") |  | Its name | Matched C |
| `0x801A15CC` | [intersectRayCapsule](../src/auto/text_80198F14.cpp "[[intersectRayCapsule]]") |  | Its name | Matched C |
| `0x801A1ABC` | [dispatchCollisionByShapeType](../src/auto/text_80198F14.cpp "[[dispatchCollisionByShapeType]]") |  | Its name | Matched C |
| `0x801A1E7C` | [intersectRayBox](../src/auto/text_80198F14.cpp "[[intersectRayBox]]") |  | Its name | Matched C |
| `0x801A47C8` | [enableAllCollisionGroup](../src/auto/text_80198F14.cpp "[[enableAllCollisionGroup]]") |  | Its name | Matched C |
| `0x801A47FC` | [prepareCollisionGroup](../src/auto/text_80198F14.cpp "[[prepareCollisionGroup]]") |  | Its name | Matched C |
| `0x801B3390` | [getCollisionEventPayloadSize](../src/auto/text_801B32C8_.c "[[getCollisionEventPayloadSize]]") |  | Its name | Matched C |
| `0x801B3398` | [handleReplayCollisionEvent](../src/auto/text_801B32C8_.c "[[handleReplayCollisionEvent]]") |  | Its name | Matched C |
| `0x801B3448` | [initCollisionSoundManager](../src/auto/text_801B32C8_.c "[[initCollisionSoundManager]]") |  | Its name | Matched C |
| `0x801B34A4` | [resetAllCollisionSounds](../src/auto/text_801B32C8_.c "[[resetAllCollisionSounds]]") |  | Its name | Matched C |
| `0x801B3B24` | [noopCollisionContactHook](../src/auto/text_801B32C8_.c "[[noopCollisionContactHook]]") |  | Its name | Matched C |
| `0x801B3B28` | [shutdownCollisionSound](../src/auto/text_801B32C8_.c "[[shutdownCollisionSound]]") |  | Its name | Matched C |
| `0x801B3B70` | [initCollisionManager](../src/auto/text_801B32C8_.c "[[initCollisionManager]]") |  | Its name | Matched C |
| `0x801B3BD4` | [destroyCollisionSoundSlot](../src/auto/text_801B32C8_.c "[[destroyCollisionSoundSlot]]") |  | Its name | Matched C |
| `0x801B3C64` | [initCollisionSoundSlot](../src/auto/text_801B32C8_.c "[[initCollisionSoundSlot]]") |  | Its name | Matched C |
| `0x801B3C98` | [deleteCollisionSoundSlot](../src/auto/text_801B32C8_.c "[[deleteCollisionSoundSlot]]") |  | Its name | Matched C |
| `0x801B3D24` | [destroyCollisionSoundManager](../src/auto/text_801B32C8_.c "[[destroyCollisionSoundManager]]") |  | Its name | Matched C |
| `0x801B3DBC` | [resetCollisionSoundRecord](../src/auto/text_801B32C8_.c "[[resetCollisionSoundRecord]]") |  | Its name | Matched C |
| `0x801B435C` | [resetCollisionSoundHistory](../src/auto/text_801B32C8_.c "[[resetCollisionSoundHistory]]") |  | Its name | Matched C |
| `0x801B4428` | [compareCollisionNodes](../src/auto/text_801B32C8_.c "[[compareCollisionNodes]]") |  | Its name | Matched C |
| `0x801B447C` | [buildCollisionTree](../src/auto/text_801B32C8_.c "[[buildCollisionTree]]") |  | Its name | Matched C |
| `0x801B4528` | [findCollisionNode](../src/auto/text_801B32C8_.c "[[findCollisionNode]]") |  | Its name | Matched C |
| `0x801B4570` | [pickCollisionRow](../src/auto/text_801B32C8_.c "[[pickCollisionRow]]") |  | Its name | Matched C |
| `0x801DAB70` | [\_\_dt\_\_14CollisionSpaceFv\_801DAB70](../src/auto/text_801DA6EC_.c "[[__dt__14CollisionSpaceFv_801DAB70]]") |  | Its name | Matched C |
| `0x801E1F8C` | [collideSolidGroups](../src/auto/text_801E1F8C_.c "[[collideSolidGroups]]") |  | Its name | Matched C |
| `0x801E2084` | [collideGroupSolidsWithObject](../src/auto/text_801E1F8C_.c "[[collideGroupSolidsWithObject]]") |  | Its name | Matched C |
| `0x801E2188` | [initTrackCollisionGroup](../src/auto/text_801E1F8C_.c "[[initTrackCollisionGroup]]") |  | Its name | Matched C |
| `0x801E21B4` | [setSecondaryCollisionGroup](../src/auto/text_801E1F8C_.c "[[setSecondaryCollisionGroup]]") |  | Its name | Matched C |
| `0x801E21BC` | [initCollisionSystem](../src/auto/text_801E1F8C_.c "[[initCollisionSystem]]") |  | Its name | Matched C |
| `0x801E222C` | [destroyCollisionGroups](../src/auto/text_801E1F8C_.c "[[destroyCollisionGroups]]") |  | Its name | Matched C |
| `0x801E2294` | [enableAllCollisionGroups](../src/auto/text_801E1F8C_.c "[[enableAllCollisionGroups]]") |  | Its name | Matched C |
| `0x801E22D0` | [collideActiveObjectGroups](../src/auto/text_801E1F8C_.c "[[collideActiveObjectGroups]]") |  | Its name | Matched C |
| `0x801E2640` | [raycastCollisionWorld](../src/auto/text_801E1F8C_.c "[[raycastCollisionWorld]]") |  | Its name | Not matched yet |
| `0x801E9EC4` | [raycastQuery](../src/auto/text_801E9C80_.c "[[raycastQuery]]") |  | Its name | Matched C |
| `0x801F2E24` | [\_\_dt\_\_14CollisionSpaceFv\_801F2E24](../src/auto/text_801F1C24_.c "[[__dt__14CollisionSpaceFv_801F2E24]]") |  | Its name | Matched C |
| `0x802155B4` | [\_\_dt\_\_14CollisionSpaceFv\_802155B4](../src/auto/text_802115AC.cpp "[[__dt__14CollisionSpaceFv_802155B4]]") |  | Its name | Matched C |
| `0x80222584` | [\_\_dt\_\_14CollisionSpaceFv\_80222584](../src/auto/text_80218E98.cpp "[[__dt__14CollisionSpaceFv_80222584]]") |  | Its name | Matched C |
| `0x802228B0` | [constructCollisionSpace](../src/auto/text_80218E98.cpp "[[constructCollisionSpace]]") |  | Its name | Matched C |
| `0x80222998` | [\_\_dt\_\_14CollisionSpaceFv\_80222998](../src/auto/text_80218E98.cpp "[[__dt__14CollisionSpaceFv_80222998]]") |  | Its name | Matched C |
| `0x802229FC` | [checkCollisionSpaceImage](../src/auto/text_80218E98.cpp "[[checkCollisionSpaceImage]]") |  | Its name | Matched C |
| `0x80222A3C` | [drawCollisionSpace](../src/auto/text_80218E98.cpp "[[drawCollisionSpace]]") |  | Its name | Matched C |
| `0x80222AFC` | [getCollisionSpaceBounds](../src/auto/text_80218E98.cpp "[[getCollisionSpaceBounds]]") |  | Its name | Matched C |
| `0x802A3370` | [\_\_dt\_\_14CollisionSpaceFv\_802A3370](../src/auto/text_802A1590.cpp "[[__dt__14CollisionSpaceFv_802A3370]]") |  | Its name | Matched C |
| `0x802A366C` | [\_\_dt\_\_14CollisionSpaceFv\_802A366C](../src/auto/text_802A1590.cpp "[[__dt__14CollisionSpaceFv_802A366C]]") |  | Its name | Matched C |
| `0x802A392C` | [\_\_dt\_\_14CollisionSpaceFv\_802A392C](../src/auto/text_802A1590.cpp "[[__dt__14CollisionSpaceFv_802A392C]]") |  | Its name | Matched C |
| `0x802A3D98` | [\_\_dt\_\_14CollisionSpaceFv\_802A3D98](../src/auto/text_802A1590.cpp "[[__dt__14CollisionSpaceFv_802A3D98]]") |  | Its name | Matched C |
