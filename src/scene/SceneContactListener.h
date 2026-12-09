#pragma once

#include <box2d/box2d.h>

class Scene; // Forward declaration to prevent circular includes

class SceneContactListener : public b2ContactListener
{
    public:
        SceneContactListener(Scene* scene);
        void BeginContact(b2Contact* contact);

    private:
        Scene* m_scene; 
};

