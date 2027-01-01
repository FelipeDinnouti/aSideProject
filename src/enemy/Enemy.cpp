#include "enemy/Enemy.h"
#include "raylib.h"
#include "core/Config.h"

#include <string>

Enemy::Enemy(Scene& scene) : BaseObject(scene, Desc {
            .position = b2Vec2{8.0f, 4.0f},
            .halfSize = b2Vec2{0.2f, 0.2f},
            .type = b2_dynamicBody,
            .density = 1.0f 
        })
{
    m_object_type = ObjectType::Enemy;
}

void Enemy::Draw() {
    using namespace bootstrap::core::config;

    // Draw itself
    Color color = ORANGE;

    DrawRectangle((
            m_body->GetPosition().x-halfSize.x)*SCALE, 
            WINDOW_HEIGHT-(m_body->GetPosition().y+halfSize.y)*SCALE, 
            2*halfSize.x*SCALE, 
            2*halfSize.y*SCALE, 
            color
            );
 
    DrawText(std::to_string(m_health).c_str(), m_body->GetPosition().x*SCALE, m_body->GetPosition().y*SCALE+180 , 20, WHITE); 

}
