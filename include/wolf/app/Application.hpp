#pragma once

#include <wolf/effects/Fog.hpp>
#include <wolf/raycast/Raycaster.hpp>
#include <wolf/render/FrameBuffer.hpp>
#include <wolf/sprite/Sprite.hpp>
#include <wolf/sprite/SpriteRenderer.hpp>
#include <wolf/texture/TextureStore.hpp>
#include <wolf/world/Map.hpp>
#include <wolf/world/Player.hpp>

#include <memory>
#include <string>
#include <vector>

struct SDL_Renderer;
struct SDL_Window;

namespace wolf
{
class PlayerController;
class SdlPresenter;
struct InputState;

class Application
{
public:
    Application();
    ~Application();

    int run();

private:
    bool initialize();
    void shutdown();
    InputState readInput() const;
    std::string resourcePath(const std::string& relative) const;

    static constexpr int SCREEN_W = 960;
    static constexpr int SCREEN_H = 600;

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;

    std::unique_ptr<SdlPresenter> presenter_;
    std::unique_ptr<PlayerController> playerController_;

    FrameBuffer frameBuffer_{SCREEN_W, SCREEN_H};
    Map map_;
    Player player_;
    TextureStore textures_;
    Raycaster raycaster_;
    SpriteRenderer spriteRenderer_;
    Fog fog_{4.0, 12.0, rgba(92, 103, 116)};
    std::vector<Sprite> sprites_;
};
}
