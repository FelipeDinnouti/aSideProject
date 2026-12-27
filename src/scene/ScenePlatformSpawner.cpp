#include "scene/ScenePlatformSpawner.h"

#include <random>
#include <deque>
#include <memory>
#include <iostream>

#include "raylib.h"
#include <box2d/box2d.h>

#include "scene/Scene.h"
#include "core/Config.h"

ScenePlatformSpawner::ScenePlatformSpawner(Scene* scene) {
    m_scene = scene;
}


int ScenePlatformSpawner::GetCurrentLandmarkPosition() {
    Vector2 camera_position = m_scene->GetCamera().target;
    float camera_world_x_position = camera_position.x/bootstrap::core::config::SCALE;
    return static_cast<int>(std::round(camera_world_x_position))/static_cast<int>(std::round(m_landmark_spacing)); 
}


void ScenePlatformSpawner::SpawnPlatform(bool toRight = true) {   
    // 1. Choose number of platforms in this given landmark
    // 2. Place one platform at a time, checking if it does not overlap. 
    // 3. Finish

    std::random_device rd; 
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> platform_count_generator(3, 6);
    const int platform_count = platform_count_generator(gen);

    std::uniform_real_distribution<float> x_offset(-2.0f, 2.0f);
    std::uniform_real_distribution<float> y_offset(-0.5f, 16.0f);

    // This function does not take render distance into account. Render distance is handled in one higher level. I just instantiate and put where it fits.
    

    // At standard running there should be 2n+1 platforms spawned, n being render distance (radius) and + 1 because the landmark index the player currently is is always rendered too. Here we basically calculate the render distance from the deque.
    int distance = (platform_register.size()-1); 

    // current_landmark*spacing + distance*spacing = spacing * (current_landmark + distance)
    float landmark_position =  toRight ?   
        m_landmark_spacing  * (GetCurrentLandmarkPosition() + distance + 1) :
        m_landmark_spacing * (GetCurrentLandmarkPosition() - distance + 1);

    std::cout << landmark_position << std::endl;

    std::vector<Wall*> platform_list;
    
    for (int i = 0; i < platform_count; ++i) {
        
        auto uptr_wall = std::make_unique<Wall>(
            *m_scene, 
            b2Vec2{2.2f, 0.2}, 
            b2Vec2{landmark_position+x_offset(gen), 
            m_landmark_height+y_offset(gen)}
         );
        // Get a pointer to the object
        Wall* pointer = uptr_wall.get();

        // Move the unique pointer to the scene
        m_scene->Add(std::move(uptr_wall));
        
        // Keep our own pointer inside a list
        platform_list.push_back(pointer);
    }
    
    if (toRight) {
        platform_register.push_back(platform_list); 
    } else {
        platform_register.push_front(platform_list);
    }

}

void ScenePlatformSpawner::Update() {
    // 1. Keep track of the quantized player position.
    int current_position = GetCurrentLandmarkPosition();

    if (current_position != m_last_landmark_position) {
        std::cout << "changed: " << current_position << std::endl;
    }

    if (current_position>m_last_landmark_position) {
        SpawnPlatform();
    } else if (current_position<m_last_landmark_position) {
        SpawnPlatform(false);
    }

    // 2. If that position changes, unload/load platforms from a landmark accordingly
    m_last_landmark_position = current_position; 
}

void ScenePlatformSpawner::FirstPlatformSpawn() {
    // 2n+1 platforms
    for (int i = 0; i<(2*m_render_distance + 1); ++i) {
        // Spawns n+1 platforms to right, and n platforms to left 
        SpawnPlatform(i<=m_render_distance);

    }

}
