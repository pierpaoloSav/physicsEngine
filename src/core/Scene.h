#pragma once

#include <vector>
#include <functional>

#include "Shape.h"
#include "Collision.h"

class Scene
{
public:
    Scene(float fps, int substeps, int iterations, float frameStart);
    ~Scene();

    void addObj(Obj *obj);
    void removeObj(Obj *obj);
    std::vector<Obj*>& getObjs();

    void setAction(std::function<void()> action);

    void timeStepping(float currentTime);

private:
    void update();

private:
    const float m_fps;
    const float m_dt;
    const int m_substeps;
    const int m_iterations;
    float m_frameStart;

    std::vector<Obj*> m_objs; 

    std::function<void()> m_action;
};