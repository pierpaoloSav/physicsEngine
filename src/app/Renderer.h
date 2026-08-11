#pragma once

#include <raylib.h>
#include "physicsEngine.h"

class Renderer
{  
public:
    static void drawAABB(AABB r);
    static void drawCircle(Circle c);
};