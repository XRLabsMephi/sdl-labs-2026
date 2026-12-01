cmake_minimum_required(VERSION 3.24)

project(wolf_lab02 LANGUAGES CXX)

add_executable(wolf_lab02
    src/wolf/main.cpp
    src/wolf/app/Application.cpp
    src/wolf/world/Map.cpp
    src/wolf/input/PlayerController.cpp
    src/wolf/render/FrameBuffer.cpp
    src/wolf/render/SdlPresenter.cpp
    src/wolf/sprite/SpriteRenderer.cpp
    src/wolf/texture/TextureStore.cpp
    src/wolf/raycast/Raycaster.cpp
)

target_compile_features(wolf_lab02 PRIVATE cxx_std_20)

target_compile_options(wolf_lab02 PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

set_target_properties(wolf_lab02 PROPERTIES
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

target_link_libraries(wolf_lab02 PRIVATE SDL3::SDL3)

add_custom_command(TARGET wolf_lab02 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:wolf_lab02>
)

target_include_directories(wolf_lab02 PRIVATE
        include
        include/wolf
)

target_compile_definitions(wolf_lab02 PRIVATE
        ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets"
)

add_custom_command(TARGET wolf_lab02 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:wolf_lab02>/assets"
)
