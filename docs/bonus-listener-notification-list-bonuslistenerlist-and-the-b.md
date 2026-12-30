# Bonus listener notification list: bonusListenerList and the bonus-event dispatch

# Bonus listener notification list

A small global vector, `bonusListenerList` (16 bytes: `items` pointer at +0, `count` at +4,
`capacity` at +8, inline item storage at +12), holds objects that want to be told when a
bonus is awarded. The tutorial screen subscribes to it.

## Lifecycle

- [initializeBonusListenerList](../src/auto/text_8015EB98_.c "[[initializeBonusListenerList]]") is a C++ global constructor (.ctors section): it points
  `items` at the inline storage, sets `count = 0`, `capacity = 8`, stamps a sentinel
  (`0x7F000000`) and registers [destroyBonusListenerList](../src/auto/text_8015EBF8_.c "[[destroyBonusListenerList]]") via `__register_global_object`.
- [addBonusListener](../src/auto/text_80157278.cpp "[[addBonusListener]]") appends a listener pointer to the vector (count++ then store).
- [removeBonusListener](../src/auto/text_80157278.cpp "[[removeBonusListener]]") finds the listener by linear scan and removes it by swapping in
  the last item and decrementing count; removing an unregistered listener is a no-op.
- [destroyBonusListenerList](../src/auto/text_8015EBF8_.c "[[destroyBonusListenerList]]") is the registered destructor: it zeroes items/count/capacity
  and frees the object from MemFreeRing pool 3 when `shouldDelete > 0`.

## Dispatch

[notifyBonusListeners](../src/auto/text_80157278.cpp "[[notifyBonusListeners]]") walks the vector and calls each listener's vtable slot 0 with
`(bonusType, bonusCategory, recordIndex)`. The bonus-tracker award paths call it with
`(tracker->GetType(), recordListEntry.m4, recordIndex)` when a bonus is recorded.

## Subscriber

The StuntChallenge tutorial screen embeds a Base2 sub-object at +0x56C. Screen creation
calls `addBonusListener` on it; [destroyStuntChallengeScreen](../src/auto/text_80160C8C_.c "[[destroyStuntChallengeScreen]]") re-stamps the vtables and
calls `removeBonusListener` on the same embedded object before tearing the screen down.
