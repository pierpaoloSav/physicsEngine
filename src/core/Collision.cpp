#include "Collision.h"

/**
 * @brief Checks whether two AABB shapes are colliding.
 *
 * Calculates the collision normal and penetration depth when a collision
 * is detected.
 *
 * @param m Pointer to the manifold containing the two objects and collision data.
 * @return true if the two AABBs are colliding, false otherwise.
 */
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

/**
 * @brief Checks whether two circular shapes are colliding.
 *
 * Uses the distance between the circle centers and the sum of their radii
 * to determine whether the circles overlap.
 *
 * @param m Pointer to the manifold containing the two objects and collision data.
 * @return true if the circles are colliding, false otherwise.
 */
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

/**
 * @brief Checks for a collision between an AABB and a circle.
 *
 * Finds the closest point on the AABB to the circle center and uses it to
 * determine the collision normal and penetration depth. Handles both possible
 * object orderings and the case where the circle center is inside the AABB.
 *
 * @param m Pointer to the manifold containing the two objects and collision data.
 * @return true if the AABB and circle are colliding, false otherwise.
 */
bool Collision::collisionAABBeCircle(Manifold *m)
{
    AABB a;
    Circle b;
    Vec2 *normal = &(m->normal);

    // Handle both cases: AABB-Circle or Circle-AABB
    if (dynamic_cast<AABB*>(m->a->getShape()) && dynamic_cast<Circle*>(m->b->getShape()))
    {
        a = *dynamic_cast<AABB*>(m->a->getShape());
        b = *dynamic_cast<Circle*>(m->b->getShape());
    }
    else
    {
        a = *dynamic_cast<AABB*>(m->b->getShape());
        b = *dynamic_cast<Circle*>(m->a->getShape());
    }
    bool flipped = (dynamic_cast<AABB*>(m->a->getShape()) == nullptr);

    // Get closest point p on AABB to circle center
    Vec2 p;
    p.x = clamp(b.c.x, a.min.x, a.max.x);
    p.y = clamp(b.c.y, a.min.y, a.max.y);

    // Checking collision
    if ( !(pointDistance(b.c, p) <= b.radius) ) return false;

    // Special case: circle center is inside the AABB
    // p == b.c, so we must find the nearest face and push out from there
    if (p.x == b.c.x && p.y == b.c.y)
    {
        float dLeft   = b.c.x - a.min.x;
        float dRight  = a.max.x - b.c.x;
        float dTop    = b.c.y - a.min.y;
        float dBottom = a.max.y - b.c.y;

        float minDist = dLeft;
        normal->x = -1.0f; normal->y = 0.0f;

        if (dRight < minDist)  { minDist = dRight;  normal->x =  1.0f; normal->y =  0.0f; }
        if (dTop < minDist)    { minDist = dTop;     normal->x =  0.0f; normal->y = -1.0f; }
        if (dBottom < minDist) { minDist = dBottom;  normal->x =  0.0f; normal->y =  1.0f; }

        m->penetration = b.radius + minDist;
        return true;
    }

    *normal = b.c - p;
    *normal = normalize(*normal);
    m->penetration = b.radius - pointDistance(b.c, p);

    if (flipped)
        *normal = { -normal->x, -normal->y };
    return true;
}

/**
 * @brief Resolves a collision using impulse-based velocity correction.
 *
 * Calculates and applies the collision impulse using the coefficient of
 * restitution and also applies a friction impulse using the friction
 * coefficients of the two objects.
 *
 * @param m Pointer to the manifold containing the colliding objects and collision data.
 */
void Collision::impulseResolution(Manifold *m)
{
    Obj *a = m->a;
    Obj *b = m->b;
    Vec2 normal = m->normal;

    // Vector difference
    Vec2 vAB = b->getVel() - a->getVel();

    // Dot product 
    float velAlongNormal = dotProduct(vAB, normal);

    // Do not resolve if velocities are separating 
    // BUT still allow small correction when objects are already penetrating
    if (velAlongNormal > 0 && m->penetration < 0.01f)
        return;

    float e = MIN(a->getE(), b->getE());

    float invMassA = a->getInvMass();
    float invMassB = b->getInvMass();
    if (invMassA + invMassB == 0.0f) return;

    // Calculate impulse
    float i = -(1 + e) * velAlongNormal / (invMassA + invMassB);
    
    Vec2 impulse = { i * normal.x, i * normal.y };

    // Calculate the Friction (as an impulse)
    Vec2 t = vAB - (normal * dotProduct(vAB, normal));
    if (magnitude(t) != 0.0f)
        t = normalize(t);
    else
        t = {0.0f, 0.0f};
    float it = - dotProduct(vAB, t) / (invMassA + invMassB);

    // Get static or dinamic friction
    Vec2 frictionImpulse;
    float mu = MIN(a->getMus(), b->getMus());
    if (abs(it) < i * mu)
        frictionImpulse = t * it;
    else
        frictionImpulse = t * (-i * MIN(a->getMud(), b->getMud()));

    // Apply impulse as the change in velocity
    a->setVel(a->getVel() - impulse * invMassA);
    b->setVel(b->getVel() + impulse * invMassB);

    a->setVel(a->getVel() - frictionImpulse * invMassA);
    b->setVel(b->getVel() + frictionImpulse * invMassB);
}

/**
 * @brief Corrects the positional overlap between two colliding objects.
 *
 * Applies a positional correction based on the penetration depth and the
 * inverse masses of the two objects. Static objects are not moved.
 *
 * @param m Pointer to the manifold containing the colliding objects and collision data.
 */
void Collision::positionalCorrection(Manifold *m)
{
    Obj *a = m->a;
    Obj *b = m->b;

    const float percent = 1.0f; // stronger correction for small objects
    const float slop = 0.001f;  // smaller allowance to avoid sinking

    // Usa getInvMass()
    float invMassA = a->getInvMass();
    float invMassB = b->getInvMass();

    float maxCorrection = 1.0f; // allow larger corrections (important for small bodies)
    float correctionMagnitude = std::min(
        std::max(m->penetration - slop, 0.0f),
        maxCorrection
    ) / (invMassA + invMassB) * percent;

    Vec2 correction = {
        correctionMagnitude * m->normal.x,
        correctionMagnitude * m->normal.y
    };

    if (!a->isStill())
    {
        a->setPos({
            a->getX() - correction.x * invMassA,
            a->getY() - correction.y * invMassA
        });
    }

    if (!b->isStill())
    {
        b->setPos({
            b->getX() + correction.x * invMassB,
            b->getY() + correction.y * invMassB
        });
    }
}