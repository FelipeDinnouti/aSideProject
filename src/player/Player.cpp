#include "player/Player.h"
#include <iostream>

#include "core/Config.h"
#include "core/Physics.h"

#include "raylib.h"

Player::Player(b2World &world) : BaseObject(world, Desc{
            .position{b2Vec2{4.0f, 4.0f}},
            .halfSize{b2Vec2{0.3f, 0.3f}},
            .type = b2_dynamicBody,
        }) 
{
    std::cout << "Player Instantiated" << std::endl;
}

void Player::Draw() {
    BaseObject::Draw();
}

void Player::Update() {
    using bootstrap::core::physics::BASE_MOVE_SPEED;
    using bootstrap::core::physics::JUMP_FORCE; 
    
    const b2Vec2& current_velocity = m_body->GetLinearVelocity();

    // Input Handling: 
    if (IsKeyDown(KEY_A)) {
        this->m_body->SetLinearVelocity(b2Vec2{-BASE_MOVE_SPEED, current_velocity.y});
    }
    else if (IsKeyDown(KEY_D)) {      
        this->m_body->SetLinearVelocity(b2Vec2{BASE_MOVE_SPEED, current_velocity.y});
    } else {
        m_body->SetLinearVelocity(b2Vec2{0, current_velocity.y});
    }
    if (IsKeyPressed(KEY_SPACE)) {
        this->m_body->ApplyLinearImpulseToCenter(b2Vec2(0, JUMP_FORCE), true);
    }
}
