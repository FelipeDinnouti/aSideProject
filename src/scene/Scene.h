#pragma once

#include <vector>
#include <memory>

#include <box2d/box2d.h>
#include "raylib.h"

#include "base_object/BaseObject.h"
#include "SceneContactListener.h" 

class Scene {
    public:
        Scene();
        void Add(std::unique_ptr<BaseObject> obj);
        void Update();
        void Draw();
        void Close(); // Destroys the world and all associated objects. Could be used to reset everything, so the Scene object itself stays intact.

        std::vector<std::unique_ptr<BaseObject>>& GetObjects();
        BaseObject* GetObjectFromFixture(b2Fixture* fixture);

        void HandleContact(b2Contact* contact);

        b2World& GetWorld();
        Camera2D& GetCamera();
    
    private:
        Camera2D m_camera; 
        b2World m_world;
        SceneContactListener m_contact_listener;
        float m_accumulator = 0.0f;
        std::vector<std::unique_ptr<BaseObject>> m_objects;
};
