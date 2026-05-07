#pragma once

#include <raylib.h>
#include "physicsEngine.h"

//? template per gli shape draw
class Renderer
{  
public:
    static void drawAABB(AABB r);
    static void drawCircle(Circle c);
};