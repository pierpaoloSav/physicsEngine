#pragma once

#include <array>

#include "Shape.h"
#include "MathHelper.h"

struct Manifold
{
    // Pack information about collisions
    Obj *a;
    Obj *b;
    float penetration;
    Vec2 normal;
};

class Collision
{
public:
    static bool collisionAABB(Manifold *m);

    static bool collisionCircles(Manifold *m);

    static bool collisionAABBeCircle(Manifold *m);

    static void impulseResolution(Manifold *m, float deltatime);

    static void positionalCorrection(Manifold *m);
};