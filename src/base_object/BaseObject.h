#pragma once
#include <box2d/box2d.h>

class BaseObject {
    public:
        BaseObject(b2World& world);
        void Update();
        virtual void Draw();
        
        // Interface Box2D
        void SetPosition();
        void SetRotation();
        void SetScale();

        b2Vec2 position; 
        b2Vec2 size;

    private:
        b2BodyDef m_bodyDef;
        b2FixtureDef m_fixtureDef;
        b2PolygonShape m_polygonShape;
        b2Body* m_body;
};
