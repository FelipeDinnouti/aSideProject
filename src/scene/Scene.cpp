
#include <utility>
#include <memory>

#include "raylib.h"
#include <box2d/box2d.h>
#include "core/Physics.h"

#include "scene/Scene.h"

Scene::Scene() :
    m_world(bootstrap::core::physics::GRAVITY),
    m_contact_listener(this) 
{
    m_world.SetContactListener(&m_contact_listener);
}

void Scene::Update() {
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
            obj->Update(delta);
        }

        m_world.Step(physics::TIME_STEP, physics::VELOCITY_ITERATIONS, physics::POSITION_ITERATIONS);
        m_accumulator -= physics::TIME_STEP;
    }
}

void Scene::Draw() {
    for (auto& obj : m_objects) {
        obj->Draw();
    }
}

b2World& Scene::GetWorld() {
    return m_world;
}

void Scene::Add(std::unique_ptr<BaseObject> obj) {
    m_objects.push_back(std::move(obj)); 
}

BaseObject* Scene::GetObjectFromFixture(b2Fixture* fixture) {
    return reinterpret_cast<BaseObject*>(fixture->GetBody()->GetUserData().pointer);    
}

std::vector<std::unique_ptr<BaseObject>>& Scene::GetObjects() {
    return m_objects;
}
