#include "Shape.h"

Obj::Obj(float mass, Vec2 vel, float e) :
    m_mass(mass), m_vel(vel), m_e(e), m_still(false)
{
}

float Obj::getMass()
{
    return m_mass;
}

Vec2 Obj::getVel()
{
    return m_vel;
}

float Obj::getE()
{
    return m_e;
}

bool Obj::isStill()
{
    return m_still;
}

void Obj::setMass(float mass)
{
    m_mass = mass;
}

void Obj::setVel(Vec2 vel)
{
    m_vel = vel;
}

void Obj::setStill(bool still)
{
    m_still = still;
}

//----------------//
ObjCircle::ObjCircle(float mass, Vec2 vel, float e, float cX, float cY) :
    Obj(mass, vel, e)
{
    m_shape.c.x = cX;
    m_shape.c.y = cY;
    m_shape.radius = 15;
}

void ObjCircle::update(float deltatime)
{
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

//----------------//
ObjAABB::ObjAABB(float mass, Vec2 vel, float e, Vec2 min, Vec2 max) :
    Obj(mass, vel, e)
{
    m_shape.min = min;
    m_shape.max = max;
}

void ObjAABB::update(float deltatime)
{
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