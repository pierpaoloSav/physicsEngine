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

    // Borders
    scene.addObj(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{0.0f, -100.0f}, {1000.0f, 5.0f}));
    scene.getObjs().back()->setStill(true);
    scene.addObj(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{0.0f, 715.0f}, {1000.0f, 1000.0f}));
    scene.getObjs().back()->setStill(true);
    scene.addObj(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{-100.0f, 0.0f}, {5.0f, 1000.0f}));
    scene.getObjs().back()->setStill(true);
    scene.addObj(new ObjAABB(0.0f,{0.0f,0.0f},5.0f,{995.0f, 0.0f}, {1100.0f, 1000.0f}));
    scene.getObjs().back()->setStill(true);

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
        HandleInput();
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

void Application::HandleInput()
{
    static std::mt19937 rng(std::random_device{}());
    static std::uniform_real_distribution<float> posXDist(50.0f, 900.0f);
    static std::uniform_real_distribution<float> posYDist(50.0f, 600.0f);
    static std::uniform_real_distribution<float> sizeDist(20.0f, 100.0f);
    static std::uniform_real_distribution<float> massDist(1.0f, 5.0f);
    static std::uniform_real_distribution<float> eDist(0.0f, 0.7f);
    static std::uniform_int_distribution<int> frictionDist(1, 10); // valori discreti, no 0

    static bool friction = false;

    if (IsKeyPressed(KEY_F))
        friction = !friction;

    if (IsKeyPressed(KEY_B))
    {
        float x = posXDist(rng);
        float y = posYDist(rng);
        float w = sizeDist(rng);
        float h = sizeDist(rng);
        float mass = massDist(rng);
        float e = eDist(rng);

        if (friction)
        {
            float mus = frictionDist(rng) / 10.0f;
            float mud = frictionDist(rng) / 10.0f;

            scene.addObj(new ObjAABB(mass, {0.0f, 0.0f}, e,
                {x, y}, {x + w, y + h}, mus, mud));
        }
        else
        {
            scene.addObj(new ObjAABB(mass, {0.0f, 0.0f}, e,
                {x, y}, {x + w, y + h}));
        }
    }

    if (IsKeyPressed(KEY_C))
    {
        float cX = posXDist(rng);
        float cY = posYDist(rng);
        float mass = massDist(rng);
        float e = eDist(rng);

        if (friction)
        {
            float mus = frictionDist(rng) / 10.0f;
            float mud = frictionDist(rng) / 10.0f;

            scene.addObj(new ObjCircle(mass, {0.0f, 0.0f}, e, cX, cY, mus, mud));
        }
        else
        {
            scene.addObj(new ObjCircle(mass, {0.0f, 0.0f}, e, cX, cY));
        }
    }

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        std::vector<Obj*>& objs = scene.getObjs();
        scene.removeObj(objs.back());
    }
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