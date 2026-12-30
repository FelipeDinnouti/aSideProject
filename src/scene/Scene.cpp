#include <utility>
#include <memory>
#include <iostream>

#include "raylib.h"
#include <box2d/box2d.h>

#include "core/Physics.h"
#include "core/Config.h"
#include "scene/Scene.h"
#include "scene/ScenePlatformSpawner.h"  

Scene::Scene() :
    m_world(bootstrap::core::physics::GRAVITY),
    m_contact_listener(this),
    m_platform_spawner(this)
{
    m_world.SetContactListener(&m_contact_listener);
    
    using namespace bootstrap::core::config;

    m_camera = Camera2D{};
    m_camera.zoom = 1.0f;
    m_camera.offset = (Vector2){ 
        (WINDOW_WIDTH/2.0f),
        -(WINDOW_HEIGHT/2.0f)
    };

    m_platform_spawner.FirstPlatformSpawn();
}

void Scene::FrameUpdate() {
}

void Scene::PhysicsUpdate() {
    namespace physics = bootstrap::core::physics;
 
    float delta = GetFrameTime();

    // Death-spiral guard.
    if (m_accumulator > 0.25f) m_accumulator = 0.25f;

    // Update the physics world the ammount of times it should given the frame delta time
    m_accumulator += delta; 

    // Run physics steps!
    while (m_accumulator > physics::TIME_STEP) {
        
        // Update each object once
        for (auto& obj : m_objects) {
            obj->PhysicsUpdate(physics::TIME_STEP);
        }

        m_world.Step(physics::TIME_STEP, physics::VELOCITY_ITERATIONS, physics::POSITION_ITERATIONS);
        m_accumulator -= physics::TIME_STEP;
    }

}

void Scene::PostPhysics() {
    // Physics steps applied, run post physics for each object
    for (auto& obj : m_objects) {
        obj->PostPhysics(GetFrameTime());
    }
}

void Scene::Update() {
    FrameUpdate();

    PhysicsUpdate();
    m_platform_spawner.Update();
    
    PostPhysics(); 
}

void Scene::Draw() {
    for (auto& obj : m_objects) {
        obj->Draw();
    }
}

void Scene::Add(std::unique_ptr<BaseObject> obj) {
    m_objects.push_back(std::move(obj)); 
}

void Scene::Remove(BaseObject* ptr) {
    int i = 0;
    for (auto& obj : m_objects) {
        if (obj.get() != ptr) { 
            ++i;
            continue; 
        }
        
        obj.reset();
        m_objects.erase(m_objects.begin() + i);
        break;
    }
}

BaseObject* Scene::GetObjectFromFixture(b2Fixture* fixture) {
    return reinterpret_cast<BaseObject*>(fixture->GetBody()->GetUserData().pointer);    
}

std::vector<std::unique_ptr<BaseObject>>& Scene::GetObjects() {
    return m_objects;
}


// Getters

b2World& Scene::GetWorld() {
    return m_world;
}

Camera2D& Scene::GetCamera() {
    return m_camera;
}

const ScenePlatformSpawner& Scene::GetPlatformSpawner() {
    return m_platform_spawner;
}
