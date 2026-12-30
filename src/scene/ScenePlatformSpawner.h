#pragma once

#include <deque>
#include <vector>

#include "wall/Wall.h"

class Scene;

class ScenePlatformSpawner {
    public:
        ScenePlatformSpawner(Scene* scene);

        void Update();

        int GetCurrentLandmarkPosition();
        void FirstPlatformSpawn(); // Assumes no platforms exist. Only happens at game start    
        void SetRenderDistance();
        int GetRenderDistance();

    private:
        Scene* m_scene;

        // Where all platforms are bookept. Each index in the deque is a given landmark position. 
        std::deque<std::vector<Wall*>> platform_register;

        void SpawnPlatform(bool toRight, bool cleanup);
        int m_platforms_per_landmark = 3;
        int m_render_distance = 2; // How many landmarks are rendered - RADIUS!!
        float m_landmark_spacing = 8.0f;
        float m_landmark_height = 6.0f;

        int m_last_landmark_position = 0;
};
