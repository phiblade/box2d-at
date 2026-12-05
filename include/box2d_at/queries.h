#pragma once
#include <box2d/box2d.h>

static inline b2ShapeProxy box2d_at_polygon_proxy(b2ShapeId shape)
{
    b2Polygon polygon = b2Shape_GetPolygon(shape);
    b2Transform transform = b2Body_GetTransform(b2Shape_GetBody(shape));
    return b2MakeOffsetProxy(polygon.vertices, polygon.count, polygon.radius, transform.p, transform.q);
}
