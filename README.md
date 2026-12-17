# Box2D for At

An alpha At binding for Box2D 3.1.1 and 3.2.0 (single precision). Create and step worlds, attach shapes, synchronize bodies, and query collisions. The checked helpers share the same native IDs as the low-level functions.

Check the installed version with `pkg-config --modversion box2d`. Box2D 3.2.0 ships a pkg-config file. For a 3.1.1 installation without one, adjust both paths below and generate it.

```sh
prefix=/usr/local
libdir="$prefix/lib"
mkdir -p "$HOME/.local/lib/pkgconfig"
sed -e "s|@PREFIX@|$prefix|g" -e "s|@LIBDIR@|$libdir|g" tools/box2d.pc.in > "$HOME/.local/lib/pkgconfig/box2d.pc"
export PKG_CONFIG_PATH="$HOME/.local/lib/pkgconfig:${PKG_CONFIG_PATH:-}"
```

Run `ap add phiblade/box2d-at --as box2d` in an At project and import the binding from `"box2d"`. Native names are available from `"box2d/raw"`.

Both versions support `def.fixedRotation = true` and world-space proxies for `castShape`. On 3.2.0 the [compatibility header](include/box2d_at/compat.h) maps the field to `motionLocks.angularZ` and passes a zero origin to Box2D.

## Cast a segment

```text
import * as box2d from "box2d"

blocked := (world: box2d.World, origin: box2d.Vec2, target: box2d.Vec2): CBool throws
    box2d.InvalidSegment, box2d.InvalidWorld
=>
    hit := box2d.firstHit(world, {origin, target}, box2d.defaultQueryFilter())?
    return hit.hit
```

Supply endpoints in world coordinates. A hit carries the nearest shape ID, point, normal, and fraction along the segment. A miss or zero-length segment returns `hit == false`. A stale world raises `InvalidWorld`. Nonfinite input or displacement raises `InvalidSegment`. A query filter selects categories and masks. For a moving collider, `makeProxy` and `castShape` sweep a convex shape. A callback can skip the moving body or sensors and return the hit fraction to clip the remaining cast. Run queries outside the physics step. [Filtered ray and shape sweep](tests/main.at)

## Ownership and errors

- `openWorld(gravity)?` starts with Box2D defaults. Invalid gravity raises `InvalidGravity`, and exhaustion of Box2D’s world slots raises `WorldLimit`. Call `destroyWorld` once. Destruction also releases its bodies and shapes.
- Initialize custom world, body, shape, and filter definitions with their native default functions. Direct operations use Box2D’s ID, locking, and geometry preconditions. `worldValid`, `bodyValid`, and `shapeValid` check the lifetime of an ID.
- Contact and sensor buffers belong to the world. Consume or copy their entries before stepping or mutating the world. End events can reference destroyed shapes. Check `shapeValid` before looking up their bodies. A hit event carries the approach speed, normal, and point.

## SDK coverage

The alpha binds 46 native functions. The 3.1.1 public headers declare 495 distinct `b2*` functions marked `B2_API`, `B2_INLINE`, or `static inline`. That count includes small inline math helpers. The binding covers the following workflows. [Upstream headers](https://github.com/erincatto/box2d/tree/v3.1.1/include/box2d) · [Native declarations](src/raw.at)

| Area | Available in At | Remaining examples |
| --- | --- | --- |
| Worlds and bodies | Lifetime, stepping, transforms, linear velocity, enablement and user data | Forces, impulses, sleep tuning and world diagnostics |
| Shapes | Boxes, offset boxes, circles, capsules, polygon attachment and collision filters | Chains, arbitrary hull construction and material editing |
| Queries and events | Nearest ray hit, callback rays and shape sweeps, contact begin/end/hit and sensor begin/end | Overlap queries, body movement events and character movers |
| Constraints and tooling | Native IDs and basic vector and rotation representations | Joints, debug draw and standalone collision algorithms |

Run `sh tests/run.sh` to exercise wall contacts, sensor enter/exit, world and body destruction, filtered rays, shape sweeps and checked errors in both build profiles.
