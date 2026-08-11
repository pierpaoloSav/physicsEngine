#pragma once

#include <stdio.h>
#include <vector>
#include <random>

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
    void HandleInput();
    void Loop();
    void Render();

private:
    Window window;

    ObjAABB *movingBlock;
    Scene scene;
};