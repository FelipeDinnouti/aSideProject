#pragma once
#include <box2d/box2d.h>

class BaseObject {
public:
    virtual void Update();
    virtual void Draw();

    struct Desc {
        b2Vec2 position;
        b2Vec2 halfSize;
        b2BodyType type = b2_dynamicBody;
        float density = 1.0f;
        float restitution = 0.2f;
    };
        
    // Interface Box2D
    void SetPosition();
    void SetRotation();
    void SetScale();

    b2Vec2 position; 
    b2Vec2 halfSize;

    BaseObject(const BaseObject&) = delete;
    BaseObject& operator=(const BaseObject&) = delete;
    BaseObject(b2World& world, const Desc& desc);
    virtual ~BaseObject() = default; // Mandatory to have, or else deleting derivec bobject give undefined behavior.  
    
protected:
    b2Body* m_body = nullptr;
};
