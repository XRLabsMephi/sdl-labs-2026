#include <wolf/app/Application.hpp>

#include <wolf/input/InputState.hpp>
#include <wolf/input/PlayerController.hpp>
#include <wolf/render/SdlPresenter.hpp>

#include <SDL3/SDL.h>

#include <algorithm>
#include <iostream>

namespace wolf
{
Application::Application() = default;

Application::~Application()
{
    shutdown();
}

std::string Application::resourcePath(const std::string& relative) const
{
    const char* basePath = SDL_GetBasePath();
    return basePath ? std::string(basePath) + relative : relative;
}

bool Application::initialize()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL error: " << SDL_GetError() << '\n';
        return false;
    }

    if (!SDL_CreateWindowAndRenderer("Wolf Raycaster - Lab 02", SCREEN_W, SCREEN_H, 0, &window_, &renderer_))
    {
        std::cerr << "SDL error: " << SDL_GetError() << '\n';
        return false;
    }

    if (!SDL_GetBasePath())
    {
        std::cerr << "SDL base path error: " << SDL_GetError() << '\n';
        return false;
    }

    presenter_ = std::make_unique<SdlPresenter>(renderer_, SCREEN_W, SCREEN_H);
    playerController_ = std::make_unique<PlayerController>();

    if (!presenter_->valid())
    {
        std::cerr << "SDL texture error: " << SDL_GetError() << '\n';
        return false;
    }

    if (!map_.load(resourcePath("assets/wolf/maps/map02.txt")))
    {
        std::cerr << "Cannot load map\n";
        return false;
    }

    if (!textures_.load(1, resourcePath("assets/wolf/textures/wall01.bmp")) ||
        !textures_.load(2, resourcePath("assets/wolf/textures/wall02.bmp")) ||
        !textures_.load(3, resourcePath("assets/wolf/textures/wall03.bmp")) ||
        !textures_.load(101, resourcePath("assets/wolf/sprites/barrel.bmp")) ||
        !textures_.load(102, resourcePath("assets/wolf/sprites/lamp.bmp")) ||
        !textures_.load(103, resourcePath("assets/wolf/sprites/medkit.bmp")))
    {
        std::cerr << "Cannot load textures: " << SDL_GetError() << '\n';
        return false;
    }

    sprites_ = {
        {{5.5, 6.8}, 101, 0.80},
        {{7.5, 5.5}, 102, 0.95},
        {{10.5, 6.0}, 103, 0.75},
        {{10.5, 7.5}, 101, 0.85},
        {{11.5, 8.5}, 102, 0.85},
        {{5.5, 8.5}, 103, 0.70}
    };

    return true;
}

void Application::shutdown()
{
    playerController_.reset();
    presenter_.reset();

    if (renderer_)
    {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }

    if (window_)
    {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }

    SDL_Quit();
}

InputState Application::readInput() const
{
    InputState input;
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            input.quit = true;
        }

        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
        {
            input.quit = true;
        }
    }

    const bool* keys = SDL_GetKeyboardState(nullptr);

    input.forward = keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP];
    input.backward = keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN];
    input.strafeLeft = keys[SDL_SCANCODE_Q];
    input.strafeRight = keys[SDL_SCANCODE_E];
    input.turnLeft = keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT];
    input.turnRight = keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT];

    return input;
}

int Application::run()
{
    if (!initialize())
    {
        return 1;
    }

    Uint64 previousTicks = SDL_GetTicks();
    bool running = true;

    while (running)
    {
        const InputState input = readInput();

        if (input.quit)
        {
            running = false;
            continue;
        }

        const Uint64 currentTicks = SDL_GetTicks();
        double deltaTime = static_cast<double>(currentTicks - previousTicks) / 1000.0;
        previousTicks = currentTicks;

        deltaTime = std::min(deltaTime, 0.05);

        playerController_->update(player_, map_, input, deltaTime);
        raycaster_.render(map_, player_, textures_, fog_, frameBuffer_);
        spriteRenderer_.render(sprites_, player_, textures_, fog_, raycaster_.depthBuffer(), frameBuffer_);
        presenter_->present(frameBuffer_);

        SDL_Delay(1);
    }

    return 0;
}
}
