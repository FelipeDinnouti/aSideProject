#pragma once

#include <vector>
#include <memory>

#include <box2d/box2d.h>
#include "base_object/BaseObject.h"

class Scene {
    public:
        Scene();
        b2World& World() { return m_world; }
        void Add(std::unique_ptr<BaseObject> obj);
        void Update();
        void Draw();

        b2World& GetWorld();
    
    private:
        b2World m_world;
        float m_accumulator = 0.0f;
        std::vector<std::unique_ptr<BaseObject>> m_objects;
};
