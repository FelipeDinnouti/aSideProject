#include "BaseObject.h"   
#include "raylib.h"

#include <iostream>

#include "core/Config.h"
#include "scene/Scene.h"

// This is the top reference class. This class should strictly follow all conventions and is the most perfect example of how to structure class definition.

// Common base class to be inherited by both player and wall
BaseObject::BaseObject(Scene& scene, const Desc& desc) {
    
    // This keeps a reference to the object in-scope in main.cpp, so this reference is safe.
    m_scene = &scene;
    b2World& world = scene.GetWorld();

    halfSize = b2Vec2(desc.halfSize.x, desc.halfSize.y);
    position = b2Vec2(desc.position.x, desc.position.y);

    b2BodyDef bodyDef;

    bodyDef.type = desc.type;
    bodyDef.position.Set(position.x, position.y);
    bodyDef.userData.pointer = reinterpret_cast<uintptr_t>(this);

    m_body = world.CreateBody(&bodyDef);

    b2PolygonShape polygonShape;

    polygonShape.SetAsBox(halfSize.x, halfSize.y);

    b2FixtureDef fixtureDef;

    fixtureDef.shape = &polygonShape;
    fixtureDef.restitution = desc.restitution;
    fixtureDef.density = desc.density;

    m_body->CreateFixture(&fixtureDef);

   // std::cout << "Generic object instantiated with fixture pointer: " << &m_body->GetFixtureList()[0] << std::endl;
}

BaseObject::~BaseObject() {
    m_body->GetWorld()->DestroyBody(m_body);
}

// Definition is required, even if It's empty.
void BaseObject::FrameUpdate(float _delta) {

}

void BaseObject::PhysicsUpdate(float _delta) {

}

void BaseObject::PostPhysics(float _delta ){

}

b2Vec2 BaseObject::GetPosition() {
    return m_body->GetPosition();
}


void BaseObject::Draw() {
        using namespace bootstrap::core::config;
        
        DrawRectangle((
                m_body->GetPosition().x-halfSize.x)*SCALE, 
                WINDOW_HEIGHT-(m_body->GetPosition().y+halfSize.y)*SCALE, 
                2*halfSize.x*SCALE, 
                2*halfSize.y*SCALE, 
                RED);
}

ObjectType BaseObject::GetType() {
    return m_object_type;
}




// Object manipulation functions


