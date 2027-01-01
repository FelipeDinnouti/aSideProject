cmake_minimum_required(VERSION 3.16)

if(POLICY CMP0169)
    cmake_policy(SET CMP0169 OLD)
endif()

project(ProjectBootstrap VERSION 0.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(THEWORD_VERSION_SUFFIX "")
set(APP_VERSION_FULL "${PROJECT_VERSION}${THEWORD_VERSION_SUFFIX}")

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/core/Version.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/Version.h"
    @ONLY
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(project_warnings INTERFACE)
if(NOT MSVC)
    target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow)
endif()

include(FetchContent)

if(EMSCRIPTEN OR ANDROID)
    set(GLFW_BUILD_X11 OFF CACHE BOOL "" FORCE)
    set(GLFW_USE_WAYLAND OFF CACHE BOOL "" FORCE)
endif()

if(ANDROID)
    set(PLATFORM "Android" CACHE STRING "Platform to build for." FORCE)
    if(NOT ANDROID_NDK AND CMAKE_ANDROID_NDK)
        set(ANDROID_NDK "${CMAKE_ANDROID_NDK}" CACHE STRING "Android NDK path" FORCE)
    endif()
endif()

set(_FETCH_ARGS
    URL https://github.com/raysan5/raylib/releases/download/5.0/raylib-5.0_linux_amd64.tar.gz
)
if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.24")
    list(APPEND _FETCH_ARGS DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
endif()

FetchContent_Declare(raylib ${_FETCH_ARGS})

set(BUILD_GAMES OFF)
set(BUILD_EXAMPLES OFF)

if(ANDROID)
    FetchContent_GetProperties(raylib)
    if(NOT raylib_POPULATED)
        FetchContent_Populate(raylib)
        find_program(PATCH_PROGRAM patch REQUIRED)
        execute_process(
            COMMAND ${PATCH_PROGRAM} -p1 -N -i
                ${CMAKE_SOURCE_DIR}/cmake/patches/raylib-android.patch
            WORKING_DIRECTORY ${raylib_SOURCE_DIR}
            RESULT_VARIABLE _patch_result
        )
        if(_patch_result EQUAL 0)
            message(STATUS "Applied raylib Android patch")
        elseif(_patch_result EQUAL 1)
            message(STATUS "Raylib Android patch already applied, skipping")
        else()
            message(FATAL_ERROR "Failed to patch raylib for Android (exit=${_patch_result})")
        endif()
    endif()
    add_subdirectory(${raylib_SOURCE_DIR} ${raylib_BINARY_DIR})
else()
    FetchContent_MakeAvailable(raylib)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(raylib PRIVATE -Wno-implicit-const-int-float-conversion)
endif()

set(_FETCH_ARGS_DOCTEST
    URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.11.tar.gz
)
if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.24")
    list(APPEND _FETCH_ARGS_DOCTEST DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
endif()

FetchContent_Declare(doctest ${_FETCH_ARGS_DOCTEST})

FetchContent_MakeAvailable(doctest)

set(_FETCH_ARGS_BOX2D
    URL https://github.com/erincatto/box2d/archive/refs/tags/v2.4.1.tar.gz
)
if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.24")
    list(APPEND _FETCH_ARGS_BOX2D DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
endif()

FetchContent_Declare(box2d ${_FETCH_ARGS_BOX2D})

set(BOX2D_BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(BOX2D_BUILD_TESTBED OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(box2d)

set(CORE_SOURCES
    src/core/Platform.cpp
    src/core/Platform.h
    src/core/Config.h
)

set(GAME_SOURCES
    src/main.cpp
    src/player/Player.cpp
    src/base_object/BaseObject.cpp
    src/wall/Wall.cpp
    src/scene/Scene.cpp
    src/scene/SceneContactListener.cpp
    src/scene/ScenePlatformSpawner.cpp
    src/enemy/Enemy.cpp
)

add_library(game_objects OBJECT
    ${CORE_SOURCES}
)

target_include_directories(game_objects PUBLIC src)
target_include_directories(game_objects PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_link_libraries(game_objects PRIVATE raylib box2d)

target_link_libraries(game_objects PRIVATE project_warnings)
if(NOT MSVC AND (ANDROID OR CMAKE_CXX_COMPILER_ID MATCHES "Clang"))
    target_compile_options(game_objects PRIVATE -Wno-implicit-const-int-float-conversion)
endif()

if(ANDROID)
    add_library(game SHARED ${GAME_SOURCES} $<TARGET_OBJECTS:game_objects>)
else()
    add_executable(game ${GAME_SOURCES} $<TARGET_OBJECTS:game_objects>)
endif()

target_include_directories(game PRIVATE src)
target_link_libraries(game PRIVATE box2d project_warnings)
target_compile_definitions(game PRIVATE APP_VERSION="0.0.0")

if(NOT EMSCRIPTEN AND NOT ANDROID AND NOT WIN32)
    add_executable(game_test tests/test_main.cpp $<TARGET_OBJECTS:game_objects>)
    target_include_directories(game_test PRIVATE src ${doctest_SOURCE_DIR})
    target_include_directories(game_test PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
    target_link_libraries(game_test PRIVATE project_warnings)
endif()

add_custom_command(TARGET game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:game>/assets
    COMMENT "Copying assets to build directory"
)

if(EMSCRIPTEN)
    target_link_options(game PRIVATE
        "-sUSE_GLFW=3"
        "-sASYNCIFY=1"
        "-sTOTAL_MEMORY=64MB"
        "-sMAX_WEBGL_VERSION=2"
        "-sFORCE_FILESYSTEM=1"
        "-sFETCH=1"
        "--preload-file" "assets"
        "--shell-file" "${CMAKE_SOURCE_DIR}/wasm_shell.html"
    )
    set_target_properties(game PROPERTIES SUFFIX ".html")
    target_link_libraries(game PRIVATE raylib)
elseif(ANDROID)
    target_include_directories(game PRIVATE
        ${ANDROID_NDK}/sources/android/native_app_glue
    )
    target_link_libraries(game PRIVATE
        raylib
        android
        EGL
        GLESv2
        log
    )
    target_link_options(game PRIVATE
        "-Wl,-u,ANativeActivity_onCreate"
        "-Wl,-undefined,dynamic_lookup"
    )
elseif(APPLE)
    target_link_libraries(game PRIVATE
        raylib
        "-framework Cocoa"
        "-framework IOKit"
    )
elseif(WIN32)
    target_link_libraries(game PRIVATE
        raylib
        opengl32
        gdi32
        winmm
    )
else()
    target_link_libraries(game PRIVATE
        raylib
        m
        pthread
        dl
        rt
        X11
        Xcursor
        Xrandr
        Xi
    )
    target_link_libraries(game_test PRIVATE
        raylib
        m
        pthread
        dl
        rt
        X11
        Xcursor
        Xrandr
        Xi
    )
endif()

# --- Sanitizers (Debug builds only) -----------------------------------------
# AddressSanitizer  : null derefs, use-after-free, out-of-bounds, leaks
# UndefinedBehavior : signed overflow, bad casts, null 'this' in a member call
# -fno-sanitize-recover=all : abort on the first finding instead of limping on
# -fno-omit-frame-pointer   : keeps backtraces readable
if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT EMSCRIPTEN AND NOT ANDROID)
    set(_SAN_FLAGS
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -fno-sanitize-recover=all
    )
    target_compile_options(game_objects PRIVATE ${_SAN_FLAGS})
    target_compile_options(game PRIVATE ${_SAN_FLAGS})
    target_link_options(game PRIVATE ${_SAN_FLAGS})
    if(TARGET game_test)
        target_compile_options(game_test PRIVATE ${_SAN_FLAGS})
        target_link_options(game_test PRIVATE ${_SAN_FLAGS})
    endif()
endif()
