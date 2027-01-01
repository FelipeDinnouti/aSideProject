#pragma once

#include <box2d/box2d.h>

// Static objects regenerate jump when stepped on. 
enum class ObjectType { Player, Enemy, Wall, BaseObject};

class Scene; // Forward declaration

class BaseObject {
public:
    virtual void FrameUpdate(float delta); // Guaranteed to run once per frame
    virtual void PhysicsUpdate(float delta); // Attached to the physics step update, right before physics update
    virtual void PostPhysics(float delta); // Guaranteed to run once per frame update, right after the last physics update

    virtual void Draw();

    struct Desc {
        b2Vec2 position;
        b2Vec2 halfSize;
        b2BodyType type = b2_dynamicBody;
        float density = 1.0f;
        float restitution = 0.0f;
    };
       
    b2Vec2 position;
    b2Vec2 halfSize;

    // Interface Box2D
    void SetPosition();
    b2Vec2 GetPosition();

    void SetRotation();
    float GetRotation(); // In rads?

    void SetScale();
    b2Vec2 GetScale();

    // Custom Object Type
    ObjectType GetType();

    BaseObject(const BaseObject&) = delete;
    BaseObject& operator=(const BaseObject&) = delete;
    BaseObject(Scene& scene, const Desc& desc);
    virtual ~BaseObject(); // Mandatory to have, or else deleting derived object give undefined behavior.  
    
protected:
    b2Body* m_body = nullptr;
    Scene* m_scene = nullptr;
    ObjectType m_object_type = ObjectType::BaseObject; 
};
