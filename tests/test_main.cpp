#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#include "Version.h"
#include <cstdlib>
#include <raylib.h>

TEST_CASE("version constants are defined") {
    CHECK(bootstrap::core::APP_VERSION_MAJOR == 0);
    CHECK(bootstrap::core::APP_VERSION_MINOR >= 0);
    CHECK(bootstrap::core::APP_VERSION_PATCH >= 0);
}

TEST_CASE("version string is not empty") {
    CHECK(bootstrap::core::APP_VERSION[0] != '\0');
}

TEST_CASE("raylib initializes and closes") {
    const char* display = std::getenv("DISPLAY");
    if (!display || display[0] == '\0') {
        MESSAGE("Skipping raylib window test (no DISPLAY available)");
        return;
    }
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(100, 100, "Test Window");
    CHECK(IsWindowReady());
    CloseWindow();
    CHECK_FALSE(IsWindowReady());
}

TEST_CASE("math sanity") {
    CHECK(1 + 1 == 2);
    CHECK(42 > 0);
}
