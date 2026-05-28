#include "Scene.h"

Scene::Scene(float fps, int substeps, int iterations, float frameStart) :
    m_fps(fps), m_dt(1/fps), m_substeps(substeps), m_iterations(iterations), m_frameStart(frameStart)
{   
}

Scene::~Scene()
{
    for (Obj *o : m_objs)
        delete o;
}

void Scene::addObj(Obj *obj)
{
    m_objs.push_back(obj);
}

void Scene::removeObj(Obj *obj)
{
    auto it = std::find(m_objs.begin(), m_objs.end(), obj);
    if (it != m_objs.end())
    {
        delete *it;
        m_objs.erase(it);
    }
}

std::vector<Obj*>& Scene::getObjs()
{
    return m_objs;
}

void Scene::setAction(std::function<void()> action)
{
    m_action = action;
}

void Scene::timeStepping(float currentTime)
{
    static float accumulator = 0.0f;

    accumulator += currentTime - m_frameStart;
    m_frameStart = currentTime;
    if(accumulator > 0.2f)
        accumulator = 0.2f;

    while (accumulator > m_dt)
    {
        for (size_t i = 0; i < m_substeps; i++)
        {
            if (m_action)  
                m_action();
            this->update();
        }
        accumulator -= m_dt;
    }
}

void Scene::update()
{
    for (Obj *o : m_objs)
    {
        o->applyGravity();
        o->update(m_dt/m_substeps);
    }

    // Try all the collisions for n iterations
    for (size_t i = 0; i < m_iterations; i++)
    {
        for (size_t i = 0; i < m_objs.size(); i++)
        {
            for (size_t j = i + 1; j < m_objs.size(); j++)
            {
                Obj* a = m_objs[i];
                Obj* b = m_objs[j];

                // AABB vs AABB
                if (auto aabb1 = dynamic_cast<ObjAABB*>(a))
                {
                    if (auto aabb2 = dynamic_cast<ObjAABB*>(b))
                    {
                        Manifold m;
                        m.a = aabb1;
                        m.b = aabb2;
                        if (Collision::collisionAABB(&m))
                        {
                            Collision::impulseResolution(&m);
                            Collision::positionalCorrection(&m);
                        }
                    }

                    else if (auto circle = dynamic_cast<ObjCircle*>(b))
                    {
                        Manifold m;
                        m.a = aabb1;
                        m.b = circle;
                        if (Collision::collisionAABBeCircle(&m))
                        {
                            Collision::impulseResolution(&m);
                            Collision::positionalCorrection(&m);
                        }
                    }

                }

                // Circle vs Circle
                else if (auto circle1 = dynamic_cast<ObjCircle*>(a))
                {
                    if (auto circle2 = dynamic_cast<ObjCircle*>(b))
                    {
                        Manifold m;
                        m.a = circle1;
                        m.b = circle2;
                        if (Collision::collisionCircles(&m))
                        {
                            Collision::impulseResolution(&m);
                            Collision::positionalCorrection(&m);
                        }
                    }

                    else if (auto aabb = dynamic_cast<ObjAABB*>(b))
                    {
                        Manifold m;
                        m.a = aabb;
                        m.b = circle1;
                        if (Collision::collisionAABBeCircle(&m))
                        {
                            Collision::impulseResolution(&m);
                            Collision::positionalCorrection(&m);
                        }
                    }
                }
            }
        }    
    }
}
