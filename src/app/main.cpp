#include <raylib.h>

#include "Application.h"

int main()
{
    const char *Title = "Physics Engine";

    Application app(1000, 720, Title);
    app.run();
}