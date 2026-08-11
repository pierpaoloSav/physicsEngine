#include "Shape.h"

Obj::Obj(float mass, Vec2 vel, float e) :
    m_massData(mass), m_vel(vel), m_force({0.0f, 0.0f}), m_e(e), m_still(false),
    m_mus(0.2f), m_mud(0.1f)
{
}

Obj::Obj(float mass, Vec2 vel, float e, float mus, float mud) :
    m_massData(mass), m_vel(vel), m_force({0.0f, 0.0f}), m_e(e), m_still(false), 
    m_mus(mus), m_mud(mud)
{
}

void Obj::update(float deltatime)
{
    Vec2 a;
    a.x = m_force.x * m_massData.inv_mass;
    a.y = m_force.y * m_massData.inv_mass;

    m_vel.x += a.x * deltatime;
    m_vel.y += a.y * deltatime;

    m_force.x = 0;
    m_force.y = 0;
}

float Obj::getMass()
{
    return m_massData.mass;
}

float Obj::getInvMass()
{
    return m_massData.inv_mass;
}

Vec2 Obj::getVel()
{
    return m_vel;
}

Vec2 Obj::getForce()
{
    return m_force;
}

float Obj::getE()
{
    return m_e;
}

float Obj::getMus()
{
    return m_mus;
}

float Obj::getMud()
{
    return m_mud;
}

bool Obj::isStill()
{
    return m_still;
}

void Obj::applyGravity()
{
    Vec2 fg;
    fg.x = 0;
    fg.y = m_massData.mass*G;

    this->applyForce(fg);
}

void Obj::applyForce(Vec2 force)
{
    m_force.x += force.x;
    m_force.y += force.y;
}

void Obj::setMass(float mass)
{
    m_massData = MassData(mass);
}

void Obj::setVel(Vec2 vel)
{
    m_vel = vel;
}

void Obj::setStill(bool still)
{
    m_still = still;
    m_massData = MassData((float)__INT_MAX__);
}

//----------------//
ObjCircle::ObjCircle(float mass, Vec2 vel, float e, float cX, float cY) :
    Obj(mass, vel, e)
{
    m_shape.c.x = cX;
    m_shape.c.y = cY;
    m_shape.radius = 15;
}

ObjCircle::ObjCircle(float mass, Vec2 vel, float e, float cX, float cY, float mus, float mud) :
    Obj(mass, vel, e, mus, mud)
{
    m_shape.c.x = cX;
    m_shape.c.y = cY;
    m_shape.radius = 15;
}

void ObjCircle::update(float deltatime)
{
    Obj::update(deltatime);

    if (this->isStill()) return;

    m_shape.c.x += this->getVel().x*PIX_SCALE*deltatime;
    m_shape.c.y += this->getVel().y*PIX_SCALE*deltatime;
}

float ObjCircle::getX()
{
    return m_shape.c.x;
}

float ObjCircle::getY()
{
    return m_shape.c.y;
}

Shape *ObjCircle::getShape()
{
    return &m_shape;
}

void ObjCircle::setPos(Vec2 pos)
{
    m_shape.c = pos;
}

//----------------//
ObjAABB::ObjAABB(float mass, Vec2 vel, float e, Vec2 min, Vec2 max) :
    Obj(mass, vel, e)
{
    m_shape.min = min;
    m_shape.max = max;
}

ObjAABB::ObjAABB(float mass, Vec2 vel, float e, Vec2 min, Vec2 max, float mus, float mud) :
    Obj(mass, vel, e, mus, mud)
{
    m_shape.min = min;
    m_shape.max = max;
}

void ObjAABB::update(float deltatime)
{
    Obj::update(deltatime);

    if (this->isStill()) return;

    m_shape.min.x += this->getVel().x*PIX_SCALE*deltatime;
    m_shape.min.y += this->getVel().y*PIX_SCALE*deltatime;
    m_shape.max.x += this->getVel().x*PIX_SCALE*deltatime;
    m_shape.max.y += this->getVel().y*PIX_SCALE*deltatime;
}

float ObjAABB::getX()
{
    return m_shape.min.x;
}

float ObjAABB::getY()
{
    return m_shape.min.y;
}

Shape *ObjAABB::getShape()
{
    return &m_shape;
}

void ObjAABB::setPos(Vec2 pos)
{
    float w = m_shape.max.x - m_shape.min.x;
    float h = m_shape.max.y - m_shape.min.y;

    m_shape.min = pos;
    m_shape.max = {pos.x+w, pos.y+h};
}