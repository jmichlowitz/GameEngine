/**
 * @file Collision.h
 * @brief Declares collision primitives and collision detection algorithms.
 */

#pragma once

#include <cstddef>
#include <vector>

/**
 * @brief Two-dimensional vector used by collision primitives.
 */
struct Vec2
{
    /// Horizontal component.
    float x = 0.0F;

    /// Vertical component.
    float y = 0.0F;

    /**
     * @brief Adds another vector component-wise.
     * @param other Vector to add.
     * @return The sum.
     */
    Vec2 operator+(const Vec2& other) const
    {
        return {x + other.x, y + other.y};
    }

    /**
     * @brief Subtracts another vector component-wise.
     * @param other Vector to subtract.
     * @return The difference.
     */
    Vec2 operator-(const Vec2& other) const
    {
        return {x - other.x, y - other.y};
    }

    /**
     * @brief Scales both components by a scalar.
     * @param scalar Scale factor.
     * @return The scaled vector.
     */
    Vec2 operator*(float scalar) const
    {
        return {x * scalar, y * scalar};
    }

    /**
     * @brief Negates both components.
     * @return The negated vector.
     */
    Vec2 operator-() const
    {
        return {-x, -y};
    }

    /**
     * @brief Computes the dot product with another vector.
     * @param other Vector to compare with.
     * @return The dot product.
     */
    float dot(const Vec2& other) const
    {
        return x * other.x + y * other.y;
    }

    /**
     * @brief Computes the squared vector length.
     * @return The squared length.
     */
    float lengthSq() const
    {
        return x * x + y * y;
    }

    /**
     * @brief Computes the vector length.
     * @return The vector length.
     */
    float length() const;

    /**
     * @brief Returns a unit-length vector in the same direction.
     * @return The normalized vector, or zero for a near-zero vector.
     */
    Vec2 normalized() const;

    /**
     * @brief Returns the perpendicular vector rotated 90 degrees counter-clockwise.
     * @return The perpendicular vector.
     */
    Vec2 perp() const
    {
        return {-y, x};
    }
};

/**
 * @brief Describes whether two shapes overlap and how to separate them.
 */
struct CollisionResult
{
    /// True when the shapes overlap.
    bool collided = false;

    /// Unit direction from shape A toward shape B.
    Vec2 normal;

    /// Penetration depth along the collision normal.
    float depth = 0.0F;

    /**
     * @brief Computes the minimum translation vector for shape B.
     * @return The separation vector, or zero when there is no collision.
     */
    Vec2 getMTV() const;
};

/**
 * @brief Axis-aligned bounding box represented by its minimum and maximum corners.
 */
struct AABB
{
    /// Minimum corner coordinates.
    Vec2 min;

    /// Maximum corner coordinates.
    Vec2 max;

    /**
     * @brief Computes the center point.
     * @return The center of the box.
     */
    Vec2 center() const;
};

/**
 * @brief Circle represented by a center point and radius.
 */
struct Circle
{
    /// Circle center.
    Vec2 center;

    /// Circle radius.
    float radius = 0.0F;
};

/**
 * @brief Polygon represented by vertices in perimeter order.
 */
struct Polygon
{
    /// Polygon vertices. SAT tests expect a convex polygon with at least 3 vertices.
    std::vector<Vec2> vertices;

    /**
     * @brief Computes the arithmetic mean of the polygon vertices.
     * @return The mean vertex position, or zero for an empty polygon.
     */
    Vec2 center() const;
};

/**
 * @brief Provides overlap tests for axis-aligned boxes, circles, and polygons.
 */
class CollisionDetector
{
private:
    /// Interval occupied by a shape after projection onto an axis.
    struct Projection
    {
        /// Lowest projected coordinate.
        float minimum;

        /// Highest projected coordinate.
        float maximum;
    };

    /**
     * @brief Projects polygon vertices onto an axis.
     * @param polygon Polygon to project.
     * @param axis Projection axis.
     * @return The minimum and maximum projected coordinates.
     */
    static Projection projectPolygon(const Polygon& polygon, const Vec2& axis);

    /**
     * @brief Projects a circle onto an axis.
     * @param circle Circle to project.
     * @param axis Projection axis.
     * @return The minimum and maximum projected coordinates.
     */
    static Projection projectCircle(const Circle& circle, const Vec2& axis);

    /**
     * @brief Computes the overlap between two projected intervals.
     * @param projectionA First interval.
     * @param projectionB Second interval.
     * @return The signed overlap; non-positive values indicate separation.
     */
    static float getOverlap(
        const Projection& projectionA, const Projection& projectionB);

    /**
     * @brief Builds the normalized edge normals for a polygon.
     * @param polygon Polygon whose edges provide candidate axes.
     * @return Candidate separating axes.
     */
    static std::vector<Vec2> getPolygonAxes(const Polygon& polygon);

public:
    /**
     * @brief Tests two axis-aligned boxes and computes their minimum translation vector.
     * @param boxA First box.
     * @param boxB Second box.
     * @return Collision state, normal from A to B, and penetration depth.
     */
    static CollisionResult checkAABB(const AABB& boxA, const AABB& boxB);

    /**
     * @brief Tests two circles.
     * @param circleA First circle.
     * @param circleB Second circle.
     * @return Collision state, normal from A to B, and penetration depth.
     */
    static CollisionResult checkCircleToCircle(
        const Circle& circleA, const Circle& circleB);

    /**
     * @brief Tests two convex polygons using the separating axis theorem.
     * @param polygonA First polygon.
     * @param polygonB Second polygon.
     * @return Collision state, normal from A to B, and penetration depth.
     */
    static CollisionResult checkPolygonToPolygon(
        const Polygon& polygonA, const Polygon& polygonB);

    /**
     * @brief Tests a circle (A) against a convex polygon (B) using SAT.
     * @param circle Circle shape A.
     * @param polygon Polygon shape B.
     * @return Collision state, normal from A to B, and penetration depth.
     */
    static CollisionResult checkCircleToPolygon(
        const Circle& circle, const Polygon& polygon);
};
