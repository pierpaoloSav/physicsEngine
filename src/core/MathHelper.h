#pragma once

#include <cmath>
#include "Shape.h"

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

inline float pointDistance(Vec2 a, Vec2 b)
{
    return std::sqrt(
        std::pow(b.x - a.x, 2) +
        std::pow(b.y - a.y, 2)
    );
}

inline Vec2 normalize(Vec2 normal)
{
    float mod = sqrt( pow(normal.x, 2) + pow(normal.y, 2) );

    Vec2 r;
    r.x = normal.x / mod; 
    r.y = normal.y / mod; 

    return r;
}

inline float magnitude(Vec2 v)
{
    return std::sqrt(v.x * v.x + v.y * v.y);
}

inline float dotProduct(Vec2 a, Vec2 b)
{
    return a.x * b.x + a.y * b.y;
}

inline float clamp(float v, float min, float max)
{
    if (v < min) return min;
    if (v > max) return max;
    return v;
}