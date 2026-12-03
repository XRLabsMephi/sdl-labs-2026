#include <SDL3/SDL.h>
#include <exception>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <string>
#include <algorithm>

#include "wolf/app/Application.hpp"
#include "wolf/render/Fog.hpp"
#include "wolf/world/SceneSetup.hpp"
#include "wolf/sprite/SpriteRenderer.hpp"
#include "wolf/world/MazeGame.hpp"
#include "wolf/input/PlayerController.hpp"
#include "wolf/input/SdlInput.hpp"
#include "wolf/raycast/Raycaster.hpp"
#include "wolf/render/FrameBuffer.hpp"
#include "wolf/render/SdlPresenter.hpp"
#include "wolf/world/Map.hpp"
#include "wolf/world/Player.hpp"

namespace wolf {
    Application::~Application() {
        if (renderer_) {
            SDL_DestroyRenderer(renderer_);
        }

        if (window_) {
            SDL_DestroyWindow(window_);
        }

        if (sdl_initialized_) {
            SDL_Quit();
        }
    }

    bool Application::init() {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            std::cerr << "SDL_Init: " << SDL_GetError() << "\n";
            return false;
        }

        sdl_initialized_ = true;
        window_ = SDL_CreateWindow(
            "Blobick Raycaster",
            width_,
            height_,
            SDL_WINDOW_RESIZABLE
        );

        if (!window_) {
            std::cerr << "SDL_CreateWindow: " << SDL_GetError() << "\n";
            return false;
        }

        renderer_ = SDL_CreateRenderer(window_, nullptr);
        if (!renderer_) {
            std::cerr << "SDL_CreateRenderer: " << SDL_GetError() << "\n";
            return false;
        }

        return true;
    }

    int Application::run() {
        if (!init()) {
            return 1;
        }

        try {
            return run_loop();
        } catch (const std::exception &error) {
            std::cerr << error.what() << "\n";
            return 1;
        }
    }

    int Application::run_loop() {
        Map map = Map::load("assets/wolf/maps/map02.txt");
        Player player;
        PlayerController controller;

        if (!controller.can_move(map, player.position)) {
            throw std::runtime_error("Invalid player spawn position");
        }

        TextureStore textures;
        load_scene_textures(textures);
        Fog fog;

        MazeGame game(create_scene_sprites(map));
        Vec2 exit_position = find_exit_position(map);
        SpriteRenderer sprite_renderer;

        FrameBuffer frame(width_, height_);
        Raycaster raycaster;
        SdlPresenter presenter(renderer_, width_, height_);

        if (!presenter.valid()) {
            std::cerr << "SdlPresenter: "
                    << SDL_GetError() << "\n";
            return 1;
        }

        Uint64 previous_time = SDL_GetTicksNS();
        Uint64 run_start_time = previous_time;
        Uint64 finish_time = 0;
        Uint64 last_title_update = 0;
        bool mouseLookEnabled = false;
        while (true) {
            InputState input = read_input();
            if (input.quit) {
                break;
            }

            // Right mouse button toggles capture; losing focus releases it.
            const bool mouseLookChanged =
                    input.toggleMouseLook || input.mouseFocusLost;
            if (mouseLookChanged) {
                const bool nextMouseLook =
                        !input.mouseFocusLost &&
                        (mouseLookEnabled != input.toggleMouseLook);
                if (nextMouseLook != mouseLookEnabled) {
                    if (!SDL_SetWindowRelativeMouseMode(window_, nextMouseLook)) {
                        std::cerr << SDL_GetError() << '\n';
                        return 1;
                    }
                    mouseLookEnabled = nextMouseLook;
                }
            }

            Uint64 current_time = SDL_GetTicksNS();
            double dt = static_cast<double>(current_time - previous_time) / 1'000'000'000.0;
            previous_time = current_time;

            // После долгой паузы не перемещаем игрока
            // сразу на большое расстояние.
            if (dt > 0.1) {
                dt = 0.1;
            }

            // Restart the run at the original spawn and reset the timer.
            if (input.restartRun) {
                player = Player{};
                game.reset();
                run_start_time = current_time;
                finish_time = 0;
                last_title_update = 0;
            }

            float dx = 0;
            SDL_GetRelativeMouseState(&dx, nullptr);

            // Ignore stale motion on the frame that changes capture mode.
            double angle = mouseLookEnabled && !mouseLookChanged
                    ? dx * 0.002 : 0.0;
            double c = std::cos(angle), s = std::sin(angle);

            auto rotate = [c, s](Vec2 v) -> Vec2 {
                return {v.x * c - v.y * s, v.x * s + v.y * c};
            };

            player.direction = rotate(player.direction);
            player.cameraPlane = rotate(player.cameraPlane);

            int previous_count = game.get_collected_keys();

            if (!game.has_won()) {
                int steps = std::max(
                    1,
                    static_cast<int>(std::ceil(dt / 0.01))
                );

                double step_dt = dt / steps;

                for (int i = 0; i < steps; ++i) {
                    controller.update(player, map, input, step_dt);
                    game.collect_keys(player.position);
                    game.check_exit(player.position, exit_position);

                    if (game.has_won()) {
                        finish_time = current_time;
                        last_title_update = 0;
                        break;
                    }
                }
            }

            if (game.get_collected_keys() != previous_count) {
                last_title_update = 0;
            }

            int steps = std::max(
                1,
                static_cast<int>(std::ceil(dt / 0.01))
            );

            double step_dt = dt / steps;

            for (int i = 0; i < steps; ++i) {
                controller.update(player, map, input, step_dt);
                game.collect_keys(player.position);
            }

            if (game.get_collected_keys() != previous_count) {
                last_title_update = 0;
            }

            if (last_title_update == 0 ||
                current_time - last_title_update >= 200'000'000ULL) {
                const Uint64 timer_time =
                    game.has_won() ? finish_time : current_time;
                const Uint64 elapsed_seconds =
                    (timer_time - run_start_time) / 1'000'000'000ULL;

                std::string status;

                if (game.has_won()) {
                    status = " | Victory!";
                } else if (game.all_keys_collected()) {
                    status = " | Find the exit";
                }

                const std::string title =
                    "Blobick Maze | Keys " +
                    std::to_string(game.get_collected_keys()) + "/" +
                    std::to_string(game.get_total_keys()) +
                    " | Run " +
                    std::to_string(elapsed_seconds / 60) + ":" +
                    (elapsed_seconds % 60 < 10 ? "0" : "") +
                    std::to_string(elapsed_seconds % 60) +
                    status +
                    " | T: restart";

                SDL_SetWindowTitle(window_, title.c_str());
                last_title_update = current_time;
            }

            // Потолок.
            frame.clear({90, 130, 180});

            // Пол.
            frame.fillRect(
                0,
                height_ / 2,
                width_,
                height_ - height_ / 2,
                {60, 60, 60}
            );

            // Стены поверх фона.
            raycaster.render(frame, map, player, textures, fog);
            sprite_renderer.render(
                frame,
                game.get_keys(),
                player,
                textures,
                raycaster.getDepthBuffer(),
                fog
            );

            if (mouseLookEnabled) {
                int cx = width_ / 2;
                int cy = height_ / 2;

                frame.fillRect(cx - 3, cy - 3, 7, 7, {0, 0, 0});
                frame.fillRect(cx - 2, cy - 2, 5, 5, {255, 255, 255});
            }

            // Вывод полностью готового кадра.
            if (!presenter.present(frame)) {
                std::cerr << "Presentation failed: "
                        << SDL_GetError() << "\n";
                return 1;
            }

            SDL_Delay(1);
        }

        return 0;
    }
}
