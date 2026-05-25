#pragma once

#include <stdio.h>
#include <vector>

#include "physicsEngine.h"

#include "Window.h"
#include "Renderer.h"

class Application
{
public:
    Application(int screenWidth, int screenHeight, const char* title);
    ~Application();

    void run();

private:
    void Loop();
    void Render();

private:
    Window window;

    // Timestepping variables
    const float fps = 100;
    const float deltatime = 1 / fps;
    float frameStart;

    std::vector<Obj*> objs;
};