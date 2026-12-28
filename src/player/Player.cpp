#include "player/Player.h"

#include <iostream>
#include <cmath>

#include "core/Physics.h"
#include "core/Config.h"
#include "base_object/BaseObject.h"
#include "scene/Scene.h"

#include "raylib.h"

Player::Player(Scene& scene) : BaseObject(scene, Desc{
            .position{b2Vec2{4.0f, 4.0f}},
            .halfSize{b2Vec2{0.3f, 0.3f}},
            .type = b2_dynamicBody,
            .density = 5.0f
        }) 
{
    m_object_type = ObjectType::Player;
    std::cout << "Player Instantiated" << std::endl;
}


void Player::SetGrounded(bool value) {
    m_grounded = value;
}

bool Player::GetGrounded() {
    return m_grounded;
}

void Player::Collided(BaseObject* other) {

    // Calculate type of collision offset
    b2Vec2 offset = other->GetPosition()-GetPosition();

    if ((other->GetType() == ObjectType::Wall) && (offset.y<0.0f) ) {
        Player::SetGrounded(true);
    }
}


void Player::Update(float delta) {
    using namespace bootstrap::core::physics;  

    // Speed clamp
    b2Vec2 body_velocity = m_body->GetLinearVelocity();

    // Applying drag
    
    /*
    if (std::abs(body_velocity.x) > speed_clamp) {
        float velocity_excess =  std::abs(body_velocity.x)-speed_clamp;
        float drag_scalar = DRAG_CONSTANT*velocity_excess*velocity_excess; // velocity_excess squared
        
        float drag_direction = (body_velocity.x > 0.0f) ? -1.0f : 1.0f;

        m_body->ApplyForceToCenter(b2Vec2{drag_scalar*drag_direction, 0.0f}, true);
    }
*/

    // do NOT leave magic numbers here
    if (std::abs(body_velocity.x) > BASE_MOVE_SPEED_LOWER_CLAMP) {
        float excess = std::abs(body_velocity.x)-BASE_MOVE_SPEED_LOWER_CLAMP;
        float range = BASE_MOVE_SPEED_UPPER_CLAMP-BASE_MOVE_SPEED_LOWER_CLAMP; // upperbound - lowerbound
        float proportional = excess/range;

        float drag_direction = (body_velocity.x > 0.0f) ? -1.0f : 1.0f;
        
        m_body->ApplyForceToCenter(b2Vec2{BASE_MOVE_FORCE*drag_direction*proportional, 0.0f}, true);
    }

    // ### Input Handling

    // Camera behavior that may be altered by input
    float lead_multiplier = 2.0f;

    // Lateral Movement - Future controller support and generally cleaner, movement is -1.0f ... 1.0f
    float lateral_movement = 0.0f;
    if (IsKeyDown(KEY_A)) {
        lateral_movement = -1.0f;
    } else if (IsKeyDown(KEY_D)) {
        lateral_movement = 1.0f;
    }

    float vertical_movement = 0.0f;
    if (IsKeyDown(KEY_S)) {
        vertical_movement = -1.0f;
    } else if (IsKeyDown(KEY_W)) {
        vertical_movement = 1.0f;
    }
   
    
    b2Vec2 normalized_movement = b2Vec2{lateral_movement, vertical_movement};
;   normalized_movement.Normalize();
    // FIXME: Cannot change directions when going over the speed limit- that should be allowed. Fix this
    if (lateral_movement!=0.0f) {
        this->m_body->ApplyForceToCenter(b2Vec2{BASE_MOVE_FORCE*lateral_movement, 0.0f}, true);
    }

    if (lateral_movement == 0.0f) { // Decelleration
        m_body->ApplyForceToCenter(m_body->GetMass()*(-m_body->GetLinearVelocity()), true);
    }

    // Jumping
    if (IsKeyPressed(KEY_SPACE) && (GetGrounded() == true)) {
        this->m_body->ApplyLinearImpulseToCenter(b2Vec2{0.0f, JUMP_FORCE}, true);
        SetGrounded(false);
    }

    // Dash
    if (IsKeyPressed(KEY_LEFT_SHIFT) && (lateral_movement != 0.0f)) {

        this->m_body->ApplyLinearImpulseToCenter(b2Vec2{DASH_FORCE*normalized_movement.x, DASH_FORCE*normalized_movement.y}, true);
        m_current_dash_cooldown = m_dash_cooldown;
        m_dash_start_position = m_body->GetPosition();
    }

    // Updating cooldowns
   if (m_current_dash_cooldown > 0) {
        m_current_dash_cooldown -= delta;
   } else if (m_current_dash_cooldown < 0) {
        m_current_dash_cooldown = 0;
   }

   // Updating camera positon
   using bootstrap::core::config::SCALE;

    b2Vec2 target_adjustment = b2Vec2{0.0f, 0.0f};
    

    if (m_current_dash_cooldown > (m_dash_cooldown - 0.16f)) {
    //    target_adjustment  = (m_body->GetPosition()-m_dash_start_position);
    }
   
    trailing_target = b2Vec2{ 
       std::lerp(trailing_target.x, (m_body->GetPosition().x+target_adjustment.x)*SCALE, 10.0f*delta), 
       std::lerp(trailing_target.y, (m_body->GetPosition().y+target_adjustment.y)*SCALE, 8.0f*delta) 
   };

    b2Vec2 lead = SCALE*m_body->GetPosition() - trailing_target;

   m_camera_target = Vector2{SCALE*m_body->GetPosition().x, -SCALE*m_body->GetPosition().y};


    // camera.target = Vector2{trailing_target.x+(lead_multiplier*lead.x), -(trailing_target.y+(lead_multiplier*lead.y))};
}

void Player::PostPhysics(float delta)
{
    using bootstrap::core::config::SCALE;
    Camera2D& camera = m_scene->GetCamera();

    camera.target = Vector2{SCALE*m_body->GetPosition().x, -SCALE*m_body->GetPosition().y};

}

void Player::Draw()
{
    using namespace bootstrap::core::config;
    

    // Draw itself
    Color color = RED;
    if (m_current_dash_cooldown > m_dash_cooldown-0.2f) {
        color = BLUE;
    }

    DrawRectangle((
            m_body->GetPosition().x-halfSize.x)*SCALE, 
            WINDOW_HEIGHT-(m_body->GetPosition().y+halfSize.y)*SCALE, 
            2*halfSize.x*SCALE, 
            2*halfSize.y*SCALE, 
            color
            );
 
    DrawText("hello", 10, 50, 50, WHITE); 
    DrawText(std::to_string(m_body->GetLinearVelocity().x).c_str(), 800, 300, 30, WHITE); 

    
}
