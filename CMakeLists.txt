cmake_minimum_required(VERSION 3.24)

option(ENABLE_ASAN "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

if(ENABLE_ASAN)
    add_compile_options(-g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

project(SoftwareGraphicsLabs LANGUAGES CXX)

add_executable(graphics_lab
        src/wolf/main.cpp
        include/wolf/core/Color.hpp
        include/wolf/core/Vector2.hpp
        include/wolf/world/Map.hpp
        src/wolf/world/Map.cpp
        include/wolf/world/Player.hpp
        include/wolf/input/InputState.hpp
        include/wolf/input/PlayerController.hpp
        src/wolf/input/PlayerController.cpp
        include/wolf/app/Application.hpp
        src/wolf/app/Application.cpp
        include/wolf/render/FrameBuffer.hpp
        src/wolf/render/FrameBuffer.cpp
        include/wolf/raycast/RayHit.hpp
        include/wolf/raycast/RayCaster.hpp
        src/wolf/raycast/RayCaster.cpp
        include/wolf/render/SDLPresenter.hpp
        src/wolf/render/SDLPresenter.cpp
        include/wolf/sprite/Sprite.hpp
        include/wolf/sprite/SpriteRenderer.hpp
        include/wolf/world/SceneData.hpp
        src/wolf/world/SceneData.cpp
        include/wolf/texture/TextureStore.hpp
        src/wolf/texture/TextureStore.cpp
        include/wolf/effects/Fog.hpp
        src/wolf/effects/Fog.cpp
        include/wolf/sprite/SpriteRenderer.hpp
        src/wolf/sprite/SpriteRenderer.cpp
)

target_compile_features(graphics_lab PRIVATE cxx_std_20)

target_compile_options(graphics_lab PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

set_target_properties(graphics_lab PROPERTIES
    CXX_EXTENSIONS OFF
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

include(FetchContent)

FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG        release-3.2.0
        GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(SDL3)

target_link_libraries(graphics_lab PRIVATE SDL3::SDL3)

add_custom_command(TARGET graphics_lab POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:graphics_lab>
)

target_include_directories(graphics_lab PRIVATE
        include
        include/wolf
)

target_compile_definitions(graphics_lab PRIVATE
        ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets"
)

# ============================================================
# SceneData Tests
# ============================================================

include(CTest)

if(BUILD_TESTING)
    add_executable(SceneDataTests
            tests/world/SceneDataTests.cpp
            src/wolf/world/SceneData.cpp
    )

    target_compile_features(SceneDataTests PRIVATE cxx_std_20)

    target_include_directories(SceneDataTests PRIVATE
            include
            include/wolf
    )

    add_test(
            NAME SceneDataTests
            COMMAND SceneDataTests
    )
endif()

# ============================================================
# TextureStore Tests
# ============================================================

if(BUILD_TESTING)
    add_executable(TextureStoreTests
            tests/texture/TextureStoreTests.cpp
            src/wolf/texture/TextureStore.cpp
    )

    target_compile_features(TextureStoreTests PRIVATE cxx_std_20)

    target_include_directories(TextureStoreTests PRIVATE
            include
            include/wolf
    )

    target_link_libraries(TextureStoreTests PRIVATE SDL3::SDL3)

    add_custom_command(TARGET TextureStoreTests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL3::SDL3>
            $<TARGET_FILE_DIR:TextureStoreTests>
    )

    add_test(
            NAME TextureStoreTests
            COMMAND TextureStoreTests
    )
endif()