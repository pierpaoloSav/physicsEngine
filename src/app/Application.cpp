#include "Application.h"

Application::Application(int screenWidth, int screenHeight, const char* title) :
    window(screenWidth, screenHeight, title),

    scene(100, 4, 6, GetTime())
{
    // Setting the loop for the scene
    scene.setAction([this]()
    {
        this->Loop();
    });

    scene.addObj(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{0.0f, -100.0f}, {1000.0f, 5.0f}));
    scene.getObjs().back()->setStill(true);
    scene.addObj(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{0.0f, 715.0f}, {1000.0f, 1000.0f}));
    scene.getObjs().back()->setStill(true);
    scene.addObj(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{-100.0f, 0.0f}, {5.0f, 1000.0f}));
    scene.getObjs().back()->setStill(true);
    scene.addObj(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{995.0f, 0.0f}, {1100.0f, 1000.0f}));
    scene.getObjs().back()->setStill(true);
    
    // Manual small AABBs (stacked)
    scene.addObj(new ObjAABB(1.0f,{0.0f,0.0f},0.2f,{200,100},{230,130}));
    scene.addObj(new ObjAABB(1.0f,{0.0f,0.0f},0.2f,{240,100},{270,130}));
    scene.addObj(new ObjAABB(1.0f,{0.0f,0.0f},0.2f,{220,60},{250,90}));
    scene.addObj(new ObjAABB(1.0f,{0.0f,0.0f},0.2f,{260,60},{290,90}));
    scene.addObj(new ObjAABB(1.0f,{0.0f,0.0f},0.2f,{240,20},{270,50}));

    // Line of boxes
    scene.addObj(new ObjAABB(1.0f,{0.0f,0.0f},0.2f,{400,100},{430,130}));
    scene.addObj(new ObjAABB(1.0f,{0.0f,0.0f},0.2f,{440,100},{470,130}));
    scene.addObj(new ObjAABB(1.0f,{0.0f,0.0f},0.2f,{480,100},{510,130}));
    scene.addObj(new ObjAABB(1.0f,{0.0f,0.0f},0.2f,{520,100},{550,130}));

    // Circles falling from above
    scene.addObj(new ObjCircle(0.8f,{2.0f,0.0f},0.3f,300,50));
    scene.addObj(new ObjCircle(0.8f,{-2.0f,0.0f},0.3f,350,30));
    scene.addObj(new ObjCircle(1.0f,{1.5f,0.0f},0.3f,450,40));
    scene.addObj(new ObjCircle(1.2f,{-1.5f,0.0f},0.3f,500,20));

    // Mixed interaction area
    scene.addObj(new ObjCircle(1.0f,{3.0f,0.0f},0.4f,600,80));
    scene.addObj(new ObjAABB(1.2f,{0.0f,0.0f},0.2f,{620,120},{660,160}));
    scene.addObj(new ObjAABB(1.2f,{0.0f,0.0f},0.2f,{670,120},{710,160}));

    // Add a moving block
    movingBlock = new ObjAABB(1.0f,{0.0f,0.0f},0.8f,{200,300},{300,400});
    scene.addObj(movingBlock);
}

Application::~Application()
{
}

void Application::run()
{
    while (window.isOpen())
    {
        scene.timeStepping(GetTime());
        this->Render();
    }
}

void Application::Loop()
{
    if (IsKeyDown(KEY_W))
        movingBlock->applyForce({0.0f, -50.0f});
    if (IsKeyDown(KEY_S))
        movingBlock->applyForce({0.0f, 50.0f});
    if (IsKeyDown(KEY_A))
        movingBlock->applyForce({-50.0f, 50.0f});
    if (IsKeyDown(KEY_D))
        movingBlock->applyForce({50.0f, 0.0f});
}

void Application::Render()
{
    BeginDrawing();

    ClearBackground(WHITE);

    for (Obj *o : scene.getObjs())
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