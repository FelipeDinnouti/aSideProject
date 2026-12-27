#pragma once
#include <box2d/box2d.h>

namespace bootstrap::core::physics {
    constexpr int VELOCITY_ITERATIONS = 8;
    constexpr int POSITION_ITERATIONS = 3;
    constexpr float TIME_STEP = 1.0f/60.0f;
    constexpr float BASE_MOVE_FORCE = 240.0f;
    constexpr float BASE_MOVE_SPEED_CLAMP = 0.5f;
    constexpr float JUMP_FORCE = 32.0f;
    constexpr float DASH_FORCE = 600.0f;
    constexpr float DRAG_CONSTANT = 1.8f;
    const b2Vec2 GRAVITY = b2Vec2(0.0f, -60.0f);
}
