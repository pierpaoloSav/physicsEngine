#include "Application.h"

Application::Application(int screenWidth, int screenHeight, const char* title) :
    window(screenWidth, screenHeight, title),
       
    frameStart(GetFrameTime())
{
    objs.push_back(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{0.0f, -100.0f}, {1000.0f, 5.0f}));
    objs.back()->setStill(true);
    objs.push_back(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{0.0f, 715.0f}, {1000.0f, 1000.0f}));
    objs.back()->setStill(true);
    objs.push_back(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{-100.0f, 0.0f}, {5.0f, 1000.0f}));
    objs.back()->setStill(true);
    objs.push_back(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{995.0f, 0.0f}, {1100.0f, 1000.0f}));
    objs.back()->setStill(true);
    objs.push_back(new ObjAABB(2.0f,{0.0f,-8.7f},0.8f,{300,400},{400,500}));
    objs.push_back(new ObjAABB(4.0f,{0.0f,0.0f},0.5f,{100,400},{200,500}));
    objs.push_back(new ObjCircle(1.5f,{4.6f,1.8f},0.9f,100,200));
    objs.push_back(new ObjCircle(2.5f,{-8.0f, 0.0f},0.8f,700,450));
    objs.push_back(new ObjCircle(1.0f,{8.2f,-3.4f},0.85f,400,600));
}

Application::~Application()
{
    for (Obj *o : objs)
        delete o;   
}

void Application::run()
{
    static float accumulator = 0.0f;

    while (window.isOpen())
    {
        float currentTime = GetTime();

        accumulator += currentTime - frameStart;
        frameStart = currentTime;
        if(accumulator > 0.2f)
            accumulator = 0.2f;

        while (accumulator > deltatime)
        {
            this->Loop();
            accumulator -= deltatime;
        }
        this->Render();
    }
}

void Application::Loop()
{
    for (Obj *o : objs)
    {
        o->applyGravity();
        o->update(deltatime);
    }

    // Try all the collisions
    for (size_t i = 0; i < objs.size(); i++)
    {
        for (size_t j = i + 1; j < objs.size(); j++)
        {
            Obj* a = objs[i];
            Obj* b = objs[j];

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
                        Collision::impulseResolution(&m, deltatime);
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
                        Collision::impulseResolution(&m, deltatime);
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
                        Collision::impulseResolution(&m, deltatime);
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
                        Collision::impulseResolution(&m, deltatime);
                        Collision::positionalCorrection(&m);
                    }
                }
            }
        }
    }    
}

void Application::Render()
{
    BeginDrawing();

    ClearBackground(WHITE);

    for (Obj *o : objs)
    {
        if (dynamic_cast<ObjAABB*>(o))
        {
            Renderer::drawAABB(* dynamic_cast<AABB*>(o->getShape()));
        }

        if (dynamic_cast<ObjCircle*>(o))
        {
            Renderer::drawCircle(* dynamic_cast<Circle*>(o->getShape()));
        }
    }

    EndDrawing();
}