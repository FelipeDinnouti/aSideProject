#pragma once
#include <box2d/box2d.h>

namespace bootstrap::core::physics {
    constexpr int VELOCITY_ITERATIONS = 8;
    constexpr int POSITION_ITERATIONS = 3;
    constexpr float TIME_STEP = 1.0f/60.0f;
    constexpr float BASE_MOVE_SPEED = 8.0f;
    constexpr float JUMP_FORCE = 10.0f;
    const b2Vec2 GRAVITY = b2Vec2(0.0f, -60.0f);
}
