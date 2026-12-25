/**
 * @file Collision.cpp
 * @brief Implements the collision detection algorithms.
 */

#include "Collision.h"

#include <algorithm>
#include <cmath>
#include <limits>

/// @copydoc Vec2::length()
float Vec2::length() const
{
    return std::sqrt(lengthSq());
}

/// @copydoc Vec2::normalized()
Vec2 Vec2::normalized() const
{
    const float magnitude = length();
    return (magnitude > 1.0e-6F)
        ? Vec2{x / magnitude, y / magnitude}
        : Vec2{0.0F, 0.0F};
}

/// @copydoc CollisionResult::getMTV()
Vec2 CollisionResult::getMTV() const
{
    return collided ? normal * depth : Vec2{0.0F, 0.0F};
}

/// @copydoc AABB::center()
Vec2 AABB::center() const
{
    return (min + max) * 0.5F;
}

/// @copydoc Polygon::center()
Vec2 Polygon::center() const
{
    Vec2 sum{0.0F, 0.0F};
    if (vertices.empty()) {
        return sum;
    }
    for (const Vec2& vertex : vertices) {
        sum = sum + vertex;
    }
    return sum * (1.0F / static_cast<float>(vertices.size()));
}

/// @copydoc CollisionDetector::projectPolygon()
CollisionDetector::Projection CollisionDetector::projectPolygon(
    const Polygon& polygon, const Vec2& axis)
{
    float minimum = polygon.vertices.front().dot(axis);
    float maximum = minimum;
    for (std::size_t index = 1U; index < polygon.vertices.size(); ++index) {
        const float projection = polygon.vertices[index].dot(axis);
        if (projection < minimum) {
            minimum = projection;
        }
        if (projection > maximum) {
            maximum = projection;
        }
    }
    return {minimum, maximum};
}

/// @copydoc CollisionDetector::projectCircle()
CollisionDetector::Projection CollisionDetector::projectCircle(
    const Circle& circle, const Vec2& axis)
{
    const float centerProjection = circle.center.dot(axis);
    return {
        centerProjection - circle.radius,
        centerProjection + circle.radius,
    };
}

/// @copydoc CollisionDetector::getOverlap()
float CollisionDetector::getOverlap(
    const Projection& projectionA, const Projection& projectionB)
{
    return std::min(projectionA.maximum, projectionB.maximum) -
        std::max(projectionA.minimum, projectionB.minimum);
}

/// @copydoc CollisionDetector::getPolygonAxes()
std::vector<Vec2> CollisionDetector::getPolygonAxes(const Polygon& polygon)
{
    std::vector<Vec2> axes;
    const std::size_t vertexCount = polygon.vertices.size();
    axes.reserve(vertexCount);
    for (std::size_t index = 0U; index < vertexCount; ++index) {
        const Vec2 firstVertex = polygon.vertices[index];
        const Vec2 secondVertex = polygon.vertices[(index + 1U) % vertexCount];
        const Vec2 edge = secondVertex - firstVertex;
        const Vec2 edgeNormal = edge.perp().normalized();
        if (edgeNormal.lengthSq() > 1.0e-6F) {
            axes.push_back(edgeNormal);
        }
    }
    return axes;
}

/// @copydoc CollisionDetector::checkAABB()
CollisionResult CollisionDetector::checkAABB(
    const AABB& boxA, const AABB& boxB)
{
    CollisionResult result;

    const float overlapX =
        std::min(boxA.max.x, boxB.max.x) - std::max(boxA.min.x, boxB.min.x);
    if (overlapX <= 0.0F) {
        return result;
    }

    const float overlapY =
        std::min(boxA.max.y, boxB.max.y) - std::max(boxA.min.y, boxB.min.y);
    if (overlapY <= 0.0F) {
        return result;
    }

    result.collided = true;
    const Vec2 direction = boxB.center() - boxA.center();
    if (overlapX < overlapY) {
        result.depth = overlapX;
        result.normal =
            (direction.x < 0.0F) ? Vec2{-1.0F, 0.0F} : Vec2{1.0F, 0.0F};
    } else {
        result.depth = overlapY;
        result.normal =
            (direction.y < 0.0F) ? Vec2{0.0F, -1.0F} : Vec2{0.0F, 1.0F};
    }
    return result;
}

/// @copydoc CollisionDetector::checkCircleToCircle()
CollisionResult CollisionDetector::checkCircleToCircle(
    const Circle& circleA, const Circle& circleB)
{
    CollisionResult result;
    const Vec2 difference = circleB.center - circleA.center;
    const float distanceSquared = difference.lengthSq();
    const float radiusSum = circleA.radius + circleB.radius;
    if (distanceSquared >= radiusSum * radiusSum) {
        return result;
    }

    const float distance = std::sqrt(distanceSquared);
    result.collided = true;
    result.depth = radiusSum - distance;
    if (distance > 1.0e-6F) {
        result.normal = difference * (1.0F / distance);
    } else {
        result.normal = {1.0F, 0.0F};
    }
    return result;
}

/// @copydoc CollisionDetector::checkPolygonToPolygon()
CollisionResult CollisionDetector::checkPolygonToPolygon(
    const Polygon& polygonA, const Polygon& polygonB)
{
    CollisionResult result;
    if (polygonA.vertices.size() < 3U || polygonB.vertices.size() < 3U) {
        return result;
    }

    float minimumOverlap = std::numeric_limits<float>::max();
    Vec2 smallestAxis;
    const auto testAxes = [&](const std::vector<Vec2>& axes) {
        for (const Vec2& axis : axes) {
            const Projection projectionA = projectPolygon(polygonA, axis);
            const Projection projectionB = projectPolygon(polygonB, axis);
            const float overlap = getOverlap(projectionA, projectionB);
            if (overlap <= 0.0F) {
                return false;
            }
            if (overlap < minimumOverlap) {
                minimumOverlap = overlap;
                smallestAxis = axis;
            }
        }
        return true;
    };

    if (!testAxes(getPolygonAxes(polygonA))) {
        return result;
    }
    if (!testAxes(getPolygonAxes(polygonB))) {
        return result;
    }

    result.collided = true;
    result.depth = minimumOverlap;
    const Vec2 centerDirection = polygonB.center() - polygonA.center();
    if (centerDirection.dot(smallestAxis) < 0.0F) {
        smallestAxis = -smallestAxis;
    }
    result.normal = smallestAxis;
    return result;
}

/// @copydoc CollisionDetector::checkCircleToPolygon()
CollisionResult CollisionDetector::checkCircleToPolygon(
    const Circle& circle, const Polygon& polygon)
{
    CollisionResult result;
    if (polygon.vertices.size() < 3U) {
        return result;
    }

    float minimumOverlap = std::numeric_limits<float>::max();
    Vec2 smallestAxis;
    std::vector<Vec2> axes = getPolygonAxes(polygon);

    Vec2 closestVertex = polygon.vertices[0];
    float minimumDistanceSquared =
        (circle.center - closestVertex).lengthSq();
    for (std::size_t index = 1U; index < polygon.vertices.size(); ++index) {
        const float distanceSquared =
            (circle.center - polygon.vertices[index]).lengthSq();
        if (distanceSquared < minimumDistanceSquared) {
            minimumDistanceSquared = distanceSquared;
            closestVertex = polygon.vertices[index];
        }
    }
    const Vec2 vertexAxis = (circle.center - closestVertex).normalized();
    if (vertexAxis.lengthSq() > 1.0e-6F) {
        axes.push_back(vertexAxis);
    }

    for (const Vec2& axis : axes) {
        const Projection circleProjection = projectCircle(circle, axis);
        const Projection polygonProjection = projectPolygon(polygon, axis);
        const float overlap = getOverlap(circleProjection, polygonProjection);
        if (overlap <= 0.0F) {
            return result;
        }
        if (overlap < minimumOverlap) {
            minimumOverlap = overlap;
            smallestAxis = axis;
        }
    }

    result.collided = true;
    result.depth = minimumOverlap;
    const Vec2 centerDirection = polygon.center() - circle.center;
    if (centerDirection.dot(smallestAxis) < 0.0F) {
        smallestAxis = -smallestAxis;
    }
    result.normal = smallestAxis;
    return result;
}
