#include "wolf/world/SceneSetup.hpp"

#include <cmath>
#include <stdexcept>
#include <string>

namespace wolf {

    void load_scene_textures(TextureStore& textures) {
        for (int id = 1; id <= 5; ++id) {
            textures.load(
                id,
                "assets/wolf/textures/wall0" +
                    std::to_string(id) + ".bmp"
            );
        }
        textures.load(10, "assets/wolf/textures/floor.bmp");
        textures.load(101, "assets/wolf/sprites/key.bmp");
    }

    std::vector<Sprite> create_scene_sprites(const Map& map) {
        std::vector<Sprite> sprites{
            {{15.5, 10.5}, 101, 0.4},
            {{40.5, 25.5}, 101, 0.4},
            {{64.5, 45.5}, 101, 0.4}
        };

        for (const Sprite& sprite : sprites) {
            int x = static_cast<int>(
                std::floor(sprite.position.x)
            );

            int y = static_cast<int>(
                std::floor(sprite.position.y)
            );

            if (!map.in_bounds(x, y) || map.is_wall(x, y)) {
                throw std::runtime_error(
                    "Invalid sprite position for texture: " +
                    std::to_string(sprite.textureId)
                );
            }
        }

        return sprites;
    }

    Vec2 find_exit_position(const Map& map) {
        int door_x = -1;
        int door_y = -1;
        int door_count = 0;

        for (int y = 0; y < map.get_height(); ++y) {
            for (int x = 0; x < map.get_width(); ++x) {
                if (map.wall_id(x, y) == 5) {
                    door_x = x;
                    door_y = y;
                    ++door_count;
                }
            }
        }

        if (door_count != 1) {
            throw std::runtime_error("Map must contain exactly one exit door (id 5)");
        }

        const int dx[] = {-1, 1, 0, 0};
        const int dy[] = {0, 0, -1, 1};
        Vec2 exit_position;
        int free_neighbors = 0;

        for (int i = 0; i < 4; ++i) {
            int x = door_x + dx[i];
            int y = door_y + dy[i];
            if (map.in_bounds(x, y) && !map.is_wall(x, y)) {
                exit_position = {x + 0.5, y + 0.5};
                ++free_neighbors;
            }
        }

        if (free_neighbors != 1) {
            throw std::runtime_error("Exit door must have exactly one free neighboring cell");
        }

        return exit_position;
    }

}
