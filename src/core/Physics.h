#pragma once
#include <box2d/box2d.h>

namespace bootstrap::core::physics {
    constexpr int VELOCITY_ITERATIONS = 8;
    constexpr int POSITION_ITERATIONS = 3;
    constexpr float TIME_STEP = 1.0f/60.0f;
    constexpr float BASE_MOVE_FORCE = 400.0f;
    constexpr float BASE_MOVE_SPEED_LOWER_CLAMP = 14.0f;
    constexpr float BASE_MOVE_SPEED_UPPER_CLAMP = 18.0f;
    

    constexpr float JUMP_FORCE = 32.0f;
    constexpr float DASH_FORCE = 48.0f;
    constexpr float DRAG_CONSTANT = 4.0f;
    const b2Vec2 GRAVITY = b2Vec2(0.0f, -60.0f);
}
