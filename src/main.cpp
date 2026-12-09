#include <memory>
#include <iostream>

#include "raylib.h"
#include "core/Platform.h"

#include <box2d/box2d.h>

#include "player/Player.h"
#include "wall/Wall.h"
#include "scene/Scene.h"



int main(void)
{
    if (!bootstrap::core::InitPlatform())
        return 1;
   


    // Scene initialization (should be removed out of the main loop later)
    Scene scene;

    scene.Add(std::make_unique<Player>(scene));
    scene.Add(std::make_unique<Wall>(scene, b2Vec2{1000.0f, 1.0f}, b2Vec2{4.0f, 2.0f}));
    scene.Add(std::make_unique<Wall>(scene, b2Vec2{0.2f, 6.0f}, b2Vec2{2.0f, 8.0f}));
    scene.Add(std::make_unique<Wall>(scene, b2Vec2{4.0f, 0.2f}, b2Vec2{8.0f, 6.0f}));

    int frame_counter = 0;

    while (!WindowShouldClose())
    {
        
        scene.Update();   

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText(std::to_string(frame_counter).c_str(), 10, 10, 20, WHITE); 

        BeginMode2D(scene.GetCamera());
        scene.Draw();
        EndMode2D();
       
        ++frame_counter;
        EndDrawing();
    }

    bootstrap::core::ClosePlatform();
    return 0;
}
