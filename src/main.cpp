#include <iostream>

#include "raylib.h"
#include "core/Platform.h"
#include "core/Config.h"
#include <box2d/box2d.h>

#include "player/Player.h"

#define SCALE 50.0f

int main(void)
{
    if (!bootstrap::core::InitPlatform())
        return 1;
   
    b2Vec2 gravity(0.0f, -9.8f);
    b2World world(gravity);

    Player player(world);

    while (!WindowShouldClose())
    {
        // Physics
        player.Update();

        float timeStep = 1.0f / 60.0f;
        int velocityIterations = 8;
        int positionIterations = 3;
        world.Step(timeStep, velocityIterations, positionIterations);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Bye, Raylib!", 10, 10, 20, WHITE); 

        player.Draw();

        EndDrawing();
    }

    bootstrap::core::ClosePlatform();
    return 0;
}
