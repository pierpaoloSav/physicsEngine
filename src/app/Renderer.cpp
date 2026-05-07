#include "Renderer.h"

void Renderer::drawAABB(AABB r)
{
    Rectangle buff;
    buff.x = r.min.x;
    buff.y = r.min.y;
    buff.width = r.max.x - r.min.x;
    buff.height = r.max.y - r.min.y;
    DrawRectangleLinesEx(buff, 3.0f, BLACK);
}

void Renderer::drawCircle(Circle c)
{
    DrawCircleLines(c.c.x, c.c.y, c.radius, BLACK);
}