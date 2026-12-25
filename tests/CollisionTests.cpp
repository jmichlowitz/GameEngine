/**
 * @file CollisionTests.cpp
 * @brief Exercises collision detection and minimum-translation-vector results.
 */

#include "Collision.h"

#include <cmath>
#include <stdexcept>

namespace
{
/**
 * @brief Fails the current test when a condition is false.
 * @param condition Condition that must hold.
 */
void require(bool condition)
{
    if (!condition) {
        throw std::runtime_error("Collision test failed");
    }
}

/**
 * @brief Compares two floating-point values within the test tolerance.
 * @param a First value.
 * @param b Second value.
 * @return True when the values are approximately equal.
 */
bool approximately(float a, float b)
{
    return std::abs(a - b) < 0.001F;
}

/**
 * @brief Tests AABB overlap, separation, and MTV resolution.
 */
void testAABB()
{
    const AABB a{{0.0F, 0.0F}, {4.0F, 4.0F}};
    const AABB b{{3.0F, 1.0F}, {6.0F, 5.0F}};
    const CollisionResult result = CollisionDetector::checkAABB(a, b);
    require(result.collided);
    require(approximately(result.depth, 1.0F));
    require(approximately(result.normal.x, 1.0F));
    AABB resolvedB = b;
    resolvedB.min = resolvedB.min + result.getMTV();
    resolvedB.max = resolvedB.max + result.getMTV();
    require(!CollisionDetector::checkAABB(a, resolvedB).collided);
    require(!CollisionDetector::checkAABB(
        a, {{4.0F, 1.0F}, {6.0F, 3.0F}}).collided);
}

/**
 * @brief Tests circle overlap, tangency, and concentric-circle handling.
 */
void testCircleToCircle()
{
    const Circle a{{0.0F, 0.0F}, 3.0F};
    const Circle b{{4.0F, 0.0F}, 2.0F};
    const CollisionResult result =
        CollisionDetector::checkCircleToCircle(a, b);
    require(result.collided);
    require(approximately(result.depth, 1.0F));
    require(approximately(result.normal.x, 1.0F));
    require(!CollisionDetector::checkCircleToCircle(
        a, {{5.0F, 0.0F}, 2.0F}).collided);

    const CollisionResult concentric =
        CollisionDetector::checkCircleToCircle(a, {{0.0F, 0.0F}, 1.0F});
    require(concentric.collided);
    require(approximately(concentric.normal.x, 1.0F));
}

/**
 * @brief Tests convex-polygon overlap and separation with SAT.
 */
void testPolygonToPolygon()
{
    const Polygon a{{{0.0F, 0.0F}, {4.0F, 0.0F},
                     {4.0F, 4.0F}, {0.0F, 4.0F}}};
    const Polygon b{{{3.0F, 2.0F}, {6.0F, 0.0F},
                     {7.0F, 4.0F}, {4.0F, 5.0F}}};
    const CollisionResult result =
        CollisionDetector::checkPolygonToPolygon(a, b);
    require(result.collided);
    require(result.depth > 0.0F);
    require(result.normal.x > 0.0F);

    Polygon separated = b;
    for (Vec2& vertex : separated.vertices) {
        vertex.x += 10.0F;
    }
    require(!CollisionDetector::checkPolygonToPolygon(a, separated).collided);
    require(!CollisionDetector::checkPolygonToPolygon(
        Polygon{{{0.0F, 0.0F}, {1.0F, 1.0F}}}, b).collided);
}

/**
 * @brief Tests circle/polygon corner overlap, separation, and MTV resolution.
 */
void testCircleToPolygon()
{
    const Polygon square{{{0.0F, 0.0F}, {4.0F, 0.0F},
                          {4.0F, 4.0F}, {0.0F, 4.0F}}};
    const Circle cornerOverlap{{4.5F, 4.5F}, 1.0F};
    const CollisionResult result =
        CollisionDetector::checkCircleToPolygon(cornerOverlap, square);
    require(result.collided);
    require(result.depth > 0.0F);
    require(result.normal.x < 0.0F && result.normal.y < 0.0F);

    const Vec2 resolvedCenter =
        cornerOverlap.center - result.getMTV();
    require(!CollisionDetector::checkCircleToPolygon(
        {resolvedCenter, cornerOverlap.radius}, square).collided);
    require(!CollisionDetector::checkCircleToPolygon(
        {{6.0F, 6.0F}, 1.0F}, square).collided);
}
}

/**
 * @brief Runs all collision tests.
 * @return Zero when all test conditions hold.
 */
int main()
{
    testAABB();
    testCircleToCircle();
    testPolygonToPolygon();
    testCircleToPolygon();
}
