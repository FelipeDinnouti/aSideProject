#pragma once

#include <box2d/box2d.h>
#include "base_object/BaseObject.h"
#include "raylib.h"

class Player : public BaseObject {
    public:
        explicit Player(Scene& scene);

        void FrameUpdate(float delta) override;
        void PhysicsUpdate(float delta) override;
        void PostPhysics(float delta) override;

        void Draw() override;
   
        void SetGrounded(bool value);
        bool GetGrounded();

        void Collided(BaseObject* other); // Implemented in player and not in base class because not all classes need to watch for collisions.

    private:
        bool m_grounded = false;
        int m_health = 5;

        // In seconds
        float m_current_dash_cooldown = 0.0f;
        float m_dash_cooldown = 1.5f;
        float m_dash_duration = 0.21f;
        b2Vec2 m_dash_start_position;
        Vector2 m_camera_target;

        b2Vec2 trailing_target = b2Vec2{0.0f, 0.0f};

        // Private methods
        
        void UpdateCamera(float delta);
        void ApplyMovement(float delta);
        void ApplyDrag(float delta);

};
