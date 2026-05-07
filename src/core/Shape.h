#pragma once

#define PIX_SCALE 100

struct Vec2
{
    float x = 0.0f;
    float y = 0.0f;

    bool operator==(const Vec2& other) const
    {
        return x == other.x && y == other.y;
    }

    Vec2 operator+(const Vec2& other) const
    {
        return { x + other.x, y + other.y };
    }

    Vec2 operator-(const Vec2& other) const
    {
        return { x - other.x, y - other.y };
    }
};

// Abstract
struct Shape
{
    virtual ~Shape() = default;
};

struct AABB : public Shape
{
    Vec2 min;
    Vec2 max;
};

struct Circle : public Shape
{
    float radius;
    Vec2 c;
};

// Abstract
class Obj
{    
public:
    Obj(float mass, Vec2 vel, float e);
    virtual ~Obj() = default;

    virtual void update(float deltatime) = 0;

    float getMass();
    Vec2 getVel();
    float getE();
    bool isStill();

    virtual float getX() = 0;
    virtual float getY() = 0;
    virtual Shape *getShape() = 0;

    void setMass(float mass);
    void setVel(Vec2 vel);
    void setStill(bool still);

private:
    float m_mass;  //kg
    Vec2 m_vel;   //m/s (a metre is scaled by PIX_SCALE)
    float m_e;     //generally from 0 to 1
    bool m_still;
};

class ObjAABB : public Obj
{  
public:
    ObjAABB(float mass, Vec2 vel, float e, Vec2 min, Vec2 max);

    void update(float deltatime) override;

    float getX() override;
    float getY() override;

    Shape *getShape() override;

private:
    AABB m_shape;
};

class ObjCircle : public Obj
{
public:
    ObjCircle(float mass, Vec2 vel, float e, float cX, float cY);

    void update(float deltatime) override;

    float getX() override;
    float getY() override;

    Shape *getShape() override;

private:
    Circle m_shape;
};