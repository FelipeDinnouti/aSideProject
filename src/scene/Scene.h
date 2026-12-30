#pragma once

#include <vector>
#include <memory>

#include <box2d/box2d.h>
#include "raylib.h"

#include "base_object/BaseObject.h"
#include "SceneContactListener.h" 
#include "ScenePlatformSpawner.h"

class Scene {
    public:
        Scene();
        void Add(std::unique_ptr<BaseObject> obj); 
        void Remove(BaseObject* ptr);

        void Update();
        void Draw();
        void Close(); // Destroys the world and all associated objects. Could be used to reset everything, so the Scene object itself stays intact.

        std::vector<std::unique_ptr<BaseObject>>& GetObjects();
        BaseObject* GetObjectFromFixture(b2Fixture* fixture);

        void HandleContact(b2Contact* contact);

        b2World& GetWorld();
        Camera2D& GetCamera();
        const ScenePlatformSpawner&  GetPlatformSpawner();

    private:
        Camera2D m_camera; 
        b2World m_world;
        
        SceneContactListener m_contact_listener;
        ScenePlatformSpawner m_platform_spawner;

        float m_accumulator = 0.0f;
        std::vector<std::unique_ptr<BaseObject>> m_objects;
        // These functions are called during update and exist just to divide logic into separate functions.
        void FrameUpdate();
        void PhysicsUpdate();
        void PostPhysics();
};
