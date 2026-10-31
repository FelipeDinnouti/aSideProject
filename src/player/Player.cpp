#include <iostream>
#include "player/Player.h"
#include "core/Config.h"
#include "raylib.h"

Player::Player(b2World &world) : BaseObject(world) {

    this->size = b2Vec2(2.0f, 2.0f);
    this->position = b2Vec2(4.0f, 4.0f);

    this->m_bodyDef.type = b2_dynamicBody;
    this->m_bodyDef.position.Set(this->position.x, this->position.y);

    this->m_body = world.CreateBody(&this->m_bodyDef);

    this->m_polygonShape.SetAsBox(this->size.x, this->size.y);

    this->m_fixtureDef.shape = &this->m_polygonShape;
    this->m_fixtureDef.restitution = 0.2f;
    this->m_fixtureDef.density = 1.0f;

    this->m_body->CreateFixture(&this->m_fixtureDef);

    std::cout << "Player Instantiated" << std::endl;
}

void Player::Draw() {
        using namespace bootstrap::core::config;
        DrawRectangle((this->m_body->GetPosition().x-(this->size.x/2))*SCALE, WINDOW_HEIGHT-(this->m_body->GetPosition().y-(this->size.y/2))*SCALE, this->size.x*SCALE, this->size.y*SCALE, RED);
}

void Player::Update() {
    // Input Handling:
    if (IsKeyDown(KEY_A)) {
        this->m_body->ApplyForceToCenter(b2Vec2(-100.0f,0), true);
    }
    else if (IsKeyDown(KEY_D)) {      
        this->m_body->ApplyForceToCenter(b2Vec2(100.0f,0), true);
    }
    if (IsKeyPressed(KEY_SPACE)) {
        this->m_body->ApplyForceToCenter(b2Vec2(0, 10000), true);
        std::cout << "roblox" << std::endl;
    }
}
