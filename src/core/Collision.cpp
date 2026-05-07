#include "Collision.h"
#include <stdio.h>

//! si verifica clipping ad alte velocità (soprattuto aabb-cerchio), da risolvere

bool Collision::collisionAABB(Manifold *m)
{
    AABB a = * dynamic_cast<AABB*>(m->a->getShape());
    AABB b = * dynamic_cast<AABB*>(m->b->getShape());
    Vec2 *normal = &(m->normal);

    // Checking collision
    if(a.max.x < b.min.x or a.min.x > b.max.x) return false;
    if(a.max.y < b.min.y or a.min.y > b.max.y) return false;

    // Calculate the normal and the penetration depth
    float penetrationX = MIN(a.max.x - b.min.x, b.max.x - a.min.x);
    float penetrationY = MIN(a.max.y - b.min.y, b.max.y - a.min.y);
    if (penetrationX < penetrationY) 
    { 
        normal->y = 0.0f; 
        normal->x = 1.0f;
        if (b.min.x < a.min.x) normal->x = -1.0f; 
    }
    else 
    {
        normal->x = 0.0f;
        normal->y = 1.0f;
        if (b.min.y < a.min.y) normal->y = -1.0f;
    }
    m->penetration = MIN(penetrationX, penetrationY);
  
    return true;
}

bool Collision::collisionCircles(Manifold *m)
{
    Circle a = * dynamic_cast<Circle*>(m->a->getShape());
    Circle b = * dynamic_cast<Circle*>(m->b->getShape());
    Vec2 *normal = &(m->normal);

    // Checking collision
    if ( !(pointDistance(a.c, b.c) <= a.radius+b.radius) ) return false;

    // Calculate the normal and the penetration depth
    *normal = b.c - a.c;
    *normal = normalize(*normal);
    m->penetration = a.radius+b.radius - pointDistance(a.c, b.c);

    return true;
}

bool Collision::collisionAABBeCircle(Manifold *m)
{
    AABB a = * dynamic_cast<AABB*>(m->a->getShape());
    Circle b = * dynamic_cast<Circle*>(m->b->getShape());
    Vec2 *normal = &(m->normal);

    // Get closest point p
    Vec2 p;
    p.x = clamp(b.c.x, a.min.x, a.max.x);
    p.y = clamp(b.c.y, a.min.y, a.max.y);

    // Checking collision
    if ( !(pointDistance(b.c, p) <= b.radius) ) return false;

    *normal = b.c - p;
    *normal = normalize(*normal);
    m->penetration = b.radius - pointDistance(b.c, p);

    return true;
}

void Collision::impulseResolution(Manifold *m)
{
    Obj *a = m->a;
    Obj *b = m->b;
    Vec2 normal = m->normal;

    // Vector difference
    Vec2 vAB;
    vAB = b->getVel() - a->getVel();

    // Verify the normal sign
    if (a->getX() < b->getX()) normal.x = abs(normal.x);
    else normal.x = -abs(normal.x);
    if (a->getY() < b->getY()) normal.y = abs(normal.y);
    else normal.y = -abs(normal.y);
    
    // Dot product 
    float velAlongNormal = dotProduct(vAB, normal);

    // Do not resolve if velocities are separating 
    if(velAlongNormal > 0)
        return;

    float e = MIN(a->getE(), b->getE());

    // Calculate impulse
    float i = -(1 + e) * velAlongNormal / (1/a->getMass() + 1/b->getMass());

    // Apply impulse
    Vec2 impulse;
    impulse.x = i * normal.x; 
    impulse.y = i * normal.y;
    if (!a->isStill())
        a->setVel({a->getVel().x - (1 / a->getMass() * impulse.x), a->getVel().y - (1 / a->getMass() * impulse.y)});
    if (!b->isStill())
        b->setVel({b->getVel().x + (1 / b->getMass() * impulse.x), b->getVel().y + (1 / b->getMass() * impulse.y)});
    if (a->isStill() && b->isStill())
    {
        a->setVel({a->getVel().x - (1 / a->getMass() * impulse.x), a->getVel().y - (1 / a->getMass() * impulse.y)});
        b->setVel({b->getVel().x + (1 / b->getMass() * impulse.x), b->getVel().y + (1 / b->getMass() * impulse.y)});
    }
}