#include "Application.h"

Application::Application(int screenWidth, int screenHeight, const char* title) :
    window(screenWidth, screenHeight, title)
{
    SetTargetFPS(60);

    objs.push_back(new ObjAABB(10.0f,{0.0f,0.0f},0.5f,{0.0f, 0.0f}, {1000.0f, 5.0f}));
    objs.back()->setStill(true);
    objs.push_back(new ObjAABB(10.0f,{0.0f,0.0f},0.5f,{0.0f, 715.0f}, {1000.0f, 1000.0f}));
    objs.back()->setStill(true);
    objs.push_back(new ObjAABB(10.0f,{0.0f,0.0f},0.5f,{0.0f, 0.0f}, {5.0f, 1000.0f}));
    objs.back()->setStill(true);
    objs.push_back(new ObjAABB(10.0f,{0.0f,0.0f},0.5f,{995.0f, 0.0f}, {1000.0f, 1000.0f}));
    objs.back()->setStill(true);
    objs.push_back(new ObjAABB(2.0f,{-1.5f,0.7f},0.8f,{100,400},{200,500}));
    objs.push_back(new ObjAABB(3.0f,{1.0f,0.0f},0.6f,{500,400},{600,500}));
    objs.push_back(new ObjCircle(1.5f,{4.6f,1.8f},0.9f,100,200));
    objs.push_back(new ObjCircle(2.5f,{-4.9f,7.2f},0.7f,700,200));
    objs.push_back(new ObjCircle(1.0f,{8.2f,-3.4f},0.85f,400,600));
}

Application::~Application()
{
    for (Obj *o : objs)
        delete o;   
}

void Application::run()
{
    while (window.isOpen())
    {
        this->Loop();
        this->Render();
    }
}

void Application::Loop()
{
    float deltatime = GetFrameTime();

    for (Obj *o : objs)
    {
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
                        Collision::impulseResolution(&m);
                }

                else if (auto circle = dynamic_cast<ObjCircle*>(b))
                {
                    Manifold m;
                    m.a = aabb1;
                    m.b = circle;
                    if (Collision::collisionAABBeCircle(&m))
                        Collision::impulseResolution(&m);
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
                        Collision::impulseResolution(&m);
                }

                else if (auto aabb = dynamic_cast<ObjAABB*>(b))
                {
                    Manifold m;
                    m.a = aabb;
                    m.b = circle1;
                    if (Collision::collisionAABBeCircle(&m))
                        Collision::impulseResolution(&m);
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