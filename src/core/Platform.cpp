#include "core/Platform.h"
#include "core/Config.h"
#include "raylib.h"

namespace bootstrap::core {

bool InitPlatform() {
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(
        config::WINDOW_WIDTH,
        config::WINDOW_HEIGHT,
        config::WINDOW_TITLE
    );
    SetTargetFPS(config::TARGET_FPS);
    return IsWindowReady();
}

void ClosePlatform() {
    CloseWindow();
}

}
