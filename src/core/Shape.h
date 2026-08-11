#pragma once

#define PIX_SCALE 100
#define G 9.8f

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

    Vec2 operator*(float scalar) const
    {
        return { x * scalar, y * scalar };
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


struct MassData
{
    float mass = 0.0f;
    float inv_mass = 0.0f;

    MassData(float m)
    {
        mass = m;
        if (mass != 0.0f && mass != (float)__INT_MAX__)
            inv_mass = 1/mass;
    }

    MassData() {}
};

// Abstract
class Obj
{    
public:
    Obj(float mass, Vec2 vel, float e);
    Obj(float mass, Vec2 vel, float e, float mus, float mud);
    virtual ~Obj() = default;

    virtual void update(float deltatime);

    float getMass();
    float getInvMass();
    Vec2 getVel();
    Vec2 getForce();
    float getE();
    float getMus();
    float getMud();
    bool isStill();

    virtual float getX() = 0;
    virtual float getY() = 0;
    virtual Shape *getShape() = 0;

    void applyGravity();
    void applyForce(Vec2 force);
    void setMass(float mass);
    void setVel(Vec2 vel);
    void setStill(bool still);
    virtual void setPos(Vec2 pos) = 0;

private:
    MassData m_massData;  //kg
    Vec2 m_vel;   //m/s (a metre is scaled by PIX_SCALE)
    Vec2 m_force; //N
    float m_e;     //generally from 0 to 1
    float m_mus;
    float m_mud;
    bool m_still;
};

class ObjAABB : public Obj
{  
public:
    ObjAABB(float mass, Vec2 vel, float e, Vec2 min, Vec2 max);
    ObjAABB(float mass, Vec2 vel, float e, Vec2 min, Vec2 max, float mus, float mud);

    void update(float deltatime) override;

    float getX() override;
    float getY() override;

    Shape *getShape() override;
    void setPos(Vec2 pos) override;

private:
    AABB m_shape;
};

class ObjCircle : public Obj
{
public:
    ObjCircle(float mass, Vec2 vel, float e, float cX, float cY);
    ObjCircle(float mass, Vec2 vel, float e, float cX, float cY, float mus, float mud);

    void update(float deltatime) override;

    float getX() override;
    float getY() override;

    Shape *getShape() override;
    void setPos(Vec2 pos) override;

private:
    Circle m_shape;
};