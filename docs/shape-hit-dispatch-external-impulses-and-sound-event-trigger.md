# Shape hit dispatch: external impulses and sound-event triggers

# Shape hit dispatch

The last step of collision response: a collision shape that was touched decides whether
the hit becomes a physics impulse or a sound event. Both destinations are chosen from
two pointers in the shape node (the same node layout used by the contact probes, see
[Shape contact probes and the push-out solver](shape-contact-probes-and-the-push-out-solver.md "[[page:shape-contact-probes-and-the-push-out-solver]]")).

## dispatchShapeHit

[dispatchShapeHit](../src/auto/text_80198F14.cpp "[[dispatchShapeHit]]") takes the shape plus the hit's merge key, direction, contact point,
tag, contact-override vector and owning object, and reads the node's physics body at
`+0x04`:

- **body present** — the hit is forwarded to [applyExternalImpulse](../src/auto/text_8017B0B0_.c "[[applyExternalImpulse]]") with the body, the
  shape itself as the impulse's `sourceId`, the merge key, direction, contact, tag,
  contact override and owner. The float magnitude is not an argument: it rides in `f1`
  from the caller. The C call casts the seven-parameter declaration to an eight-parameter
  call because `owner` travels in `r10`; keep that cast if you touch the function.
- **no body** — the node's soevent id at `+0x08` is used instead, and if it is set the
  hit becomes [hitSoeventTrigger](../src/auto/text_80198F14.cpp "[[hitSoeventTrigger]]")(id, contact, owner, direction).

So a shape is either solid (it has a body) or an event volume, never both.

## hitSoeventTrigger

[hitSoeventTrigger](../src/auto/text_80198F14.cpp "[[hitSoeventTrigger]]") runs the sound event attached to the trigger instance
([Radial blast impulses: the phob grid, blast falloff and external impulse entries](radial-blast-impulses-the-phob-grid-blast-falloff-and-extern.md "[[page:radial-blast-impulses-the-phob-grid-blast-falloff-and-extern]]") describes the
impulse entries that the other branch writes):

- the instance's `active` byte at `+0x40` gates everything; an inactive trigger is a no-op;
- when active it calls [runVehicleSoeventInstance](../src/auto/text_801D21C0_.c "[[runVehicleSoeventInstance]]"), which is declared with no
  parameters because the instance, position and object are already in `r3`–`r5` from
  `hitSoeventTrigger`'s own arguments — [runVehicleSoeventInstance](../src/auto/text_801D21C0_.c "[[runVehicleSoeventInstance]]") runs the truck's
  soevent class record (spawn slots once the speed passes the group threshold, otherwise
  the particle emitters, after which it switches the instance off);
- if the instance has a second handler at `+0x48`, it then calls
  [notifySoeventListeners](../src/auto/text_801D0590_.c "[[notifySoeventListeners]]") with the instance, position, object and extra, which calls
  the `onSoevent` virtual (slot 2) of every entry in `sDispatchList` — but only when the
  passed scene object's fourcc at `+0x10` is one of the four vehicle tags `CAR `, `PCAR`,
  `ACAR`, `NCAR`.

Nothing here allocates: every branch either writes an entry of the body's external
impulse table or runs an already-existing soevent.
