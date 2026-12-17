#pragma once
#include <box2d/box2d.h>

// Box2D 3.1.1 predates the version macros.
#if defined(B2_VERSION_MAJOR) && B2_VERSION_MAJOR == 3 && B2_VERSION_MINOR >= 2

// Keep the At field on the native b2BodyDef, including for designated initializers.
#define fixedRotation motionLocks.angularZ

static inline b2TreeStats box2d_at_cast_shape(b2WorldId world, const b2ShapeProxy *proxy,
                                             b2Vec2 translation, b2QueryFilter filter,
                                             b2CastResultCallbackFcn *callback, void *context)
{
    // At proxies already contain world coordinates.
    return b2World_CastShape(world, b2Pos_zero, proxy, translation, filter, callback, context);
}

#else
#define box2d_at_cast_shape b2World_CastShape
#endif
