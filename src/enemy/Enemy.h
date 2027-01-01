#pragma once

#include <box2d/box2d.h>
#include "raylib.h"
#include "base_object/BaseObject.h"

class Enemy : public BaseObject {
    public: 
        explicit Enemy(Scene& scene);

        // void FrameUpdate(float delta) override;
        // void PhysicsUpdate(float delta) override;
        // void PostPhysics(float delta) override;

        void Draw() override;

    private:
        float m_health = 30.0f;
        float m_damage = 5.0f;
        float m_attack_cooldown = 2.0f; // In seconds
};
