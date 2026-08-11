#pragma once

#include <cmath>
#include "Shape.h"

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

/**
 * @brief Calculates the Euclidean distance between two points.
 *
 * @param a First point.
 * @param b Second point.
 * @return The distance between the two points.
 */
inline float pointDistance(Vec2 a, Vec2 b)
{
    return std::sqrt(
        std::pow(b.x - a.x, 2) +
        std::pow(b.y - a.y, 2)
    );
}

/**
 * @brief Normalizes a two-dimensional vector.
 *
 * @param normal Vector to normalize.
 * @return The normalized vector.
 */
inline Vec2 normalize(Vec2 normal)
{
    float mod = sqrt( pow(normal.x, 2) + pow(normal.y, 2) );

    Vec2 r;
    r.x = normal.x / mod; 
    r.y = normal.y / mod; 

    return r;
}

/**
 * @brief Calculates the magnitude of a two-dimensional vector.
 *
 * @param v Vector whose magnitude is calculated.
 * @return The magnitude of the vector.
 */
inline float magnitude(Vec2 v)
{
    return std::sqrt(v.x * v.x + v.y * v.y);
}

/**
 * @brief Calculates the dot product of two two-dimensional vectors.
 *
 * @param a First vector.
 * @param b Second vector.
 * @return The dot product of the two vectors.
 */
inline float dotProduct(Vec2 a, Vec2 b)
{
    return a.x * b.x + a.y * b.y;
}

/**
 * @brief Clamps a value to a specified range.
 *
 * @param v Value to clamp.
 * @param min Minimum allowed value.
 * @param max Maximum allowed value.
 * @return The clamped value.
 */
inline float clamp(float v, float min, float max)
{
    if (v < min) return min;
    if (v > max) return max;
    return v;
}