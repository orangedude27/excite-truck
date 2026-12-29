# Render subsystem shutdown

# Render subsystem shutdown

The UI/world teardown sequence [runUIFallbackCleanup](../src/auto/text_802AE588_.c "[[runUIFallbackCleanup]]") calls [shutdownRenderSystem](../src/auto/text_802B8DA0_.c "[[shutdownRenderSystem]]") to release the render-side subsystems that the record/render setup built. In order it:

1. destroys the tree-shadow-list entry pool ([destroyTreeShadowListPool](../src/auto/text_802B8DA0_.c "[[destroyTreeShadowListPool]]"), pool pointer global `gTreeShadowListPool`);
2. destroys the road-object record pool ([destroyRoadObjectPool](../src/auto/text_802B8DA0_.c "[[destroyRoadObjectPool]]"), global `gRoadObjectPool`, "roadobject[]" 0x54-byte records);
3. walks the global render-entry list (a `{items, count, cap}` header living in the .bss block at `lbl_804BFFE8`, +0xC) and for each 0x10-byte entry zeroes its `reserved` word, releases its texture ref (`state != -2`) with `releaseTextureRef`, and frees the entry;
4. resets both entry-list counts in that block (+0xC and +0x64);
5. frees the global object-grid pool "gpobject" (`gObjectGridPool`) via [destroyRenderEntry](../src/auto/text_802B8DA0_.c "[[destroyRenderEntry]]");
6. clears the 0x10-byte XLFanEmitter entry cache (the same buffer as `sRenderEntryCache`, block +0xA0);
7. shuts the record manager down ([destroyRecordManager](../src/auto/text_802B8DA0_.c "[[destroyRecordManager]]"), global `gRecordManager`, built by the init function in the same file).

All the pool destroyers share one shape: free the cookie-prefixed item array (`itemArray - 0x10`), zero the pool header's three words, free the header, and NULL the slot. The two entry lists and the cache are modeled in `shutdownRenderSystem` as function-static .bss slices of the original `lbl_804BFFE8` block; the static-initializer [initGlobalRenderEntryLists](../src/auto/text_802BB734_.c "[[initGlobalRenderEntryLists]]") registers the sibling lists with `__register_global_object` destructors.
