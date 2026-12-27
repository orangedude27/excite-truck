# Car layout resources: loading, bone links, wheels and the resource list

Cars are described by *layout* resources opened through the value-file system and cached in a global linked list.

## Loading one car

[loadCarResource](../src/auto/text_80278A1C_.c "[[loadCarResource]]") formats the file name from the layout-string blob `sCarLayoutStrings` (the `layout:car_%s` key at +0xF4), checks `isResourceRegistered` (releasing the old handle first if so), opens it with `getValueFile`, and allocates a `CarResourceNode` (0x2464 bytes, label `carLayoutAllocLabel`). It reads the bounding-box resource (`boundsResourceName`) through the `minBoundKeyFormat`/`maxBoundKeyFormat` keys, then hands the bone file and bone-mod file to [loadCarBoneLayout](../src/auto/text_80278A1C_.c "[[loadCarBoneLayout]]").

[loadCarBoneLayout](../src/auto/text_80278A1C_.c "[[loadCarBoneLayout]]") fills a `CarObject`: for each of 0xA1 bones it looks up a per-bone layout resource and reads `travel_min`, `travel_max`, `link_center` (scaled by 0.0254), `is_welded`, `weakness` and `dmg_dist` (default 0.2032). Missing bones get the default ±10 box from [initDefaultBoneFields](../src/auto/text_80278A1C_.c "[[initDefaultBoneFields]]") plus a `layout: WARNING` log. Child resources become bone-link entries (`BoneLink`: boneI/boneJ validated to 1..0xA1 with an `Abend_Panic` otherwise, plus linear/planar/break-force floats), and `wheel_%d` children become `WheelInfo` entries (bone id + x/y/z scale).

## The resource list

Loaded nodes hang off `gCarResourceListHead` (linked at node offset 0x2460) with a refcount at 0x245C. [acquireCarResource](../src/auto/text_80278A1C_.c "[[acquireCarResource]]") looks a name up and bumps the refcount; [getCarResource](../src/auto/text_80278A1C_.c "[[getCarResource]]") is the name-only wrapper. [releaseCarResource](../src/auto/text_80278A1C_.c "[[releaseCarResource]]") walks the list decrementing; at zero it calls `releaseValueFile` on the model file, `freeNewArrayBlock` on the allocated bone-connection array and `fn_80128668` (operator delete) on the node.

[resourceExists](../src/auto/text_80278A1C_.c "[[resourceExists]]") is a stub in this build that always reports a resource missing.
