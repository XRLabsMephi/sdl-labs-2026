#include "raycast/RayCaster.hpp"
#include "core/Color.hpp"
#include "core/Vector2.hpp"
#include "texture/Texture.hpp"
#include "effects/Fog.hpp"
#include <compare>
#include <algorithm>
#include <cmath>

namespace {
    inline double safe_depth(double d) {
        constexpr double mn = 1e-6;
        if (!std::isfinite(d) || d < mn) {
            return mn;
        }
        return d;
    }
}

RayHit RayCaster::cast_ray(const Player& player, const Map& map, double cameraX) const { //реализация алгоритма DDA
    RayHit result;
    Vector2 rayDir = player.direction + player.camera_plane * cameraX;
    int mapX = floor(player.position.x);
    int mapY = floor(player.position.y);
    double deltaDistX = (std::is_eq(rayDir.x <=> 0.0)) ? 1e30 : std::abs(1.0 / rayDir.x);
    double deltaDistY = (std::is_eq(rayDir.y <=> 0.0)) ? 1e30 : std::abs(1.0 / rayDir.y);
    int stepX=(std::is_eq(rayDir.x <=> 0.0)) ? 1 : static_cast<int>(std::abs(rayDir.x) / rayDir.x);
    int stepY=(std::is_eq(rayDir.y <=> 0.0)) ? 1 : static_cast<int>(std::abs(rayDir.y) / rayDir.y);
    double sideDistX=0.0;
    double sideDistY=0.0;
    if (rayDir.x < 0) {
        sideDistX = (player.position.x - mapX) * deltaDistX;
    } else {
        sideDistX = (mapX + 1.0 - player.position.x) * deltaDistX;
    }
    if (rayDir.y < 0) {
        sideDistY = (player.position.y - mapY) * deltaDistY;
    } else {
        sideDistY = (mapY + 1.0 - player.position.y) * deltaDistY;
    }
    short& side = result.side;
    bool& hit = result.hit;
    while (!hit) {
        if (sideDistX < sideDistY) {
            sideDistX += deltaDistX;
            mapX += stepX;
            side=0;
        } else {
            sideDistY += deltaDistY;
            mapY += stepY;
            side=1;
        }
        if (map.is_wall(mapX, mapY)) {
            hit = true;
        }
    }
    double perpWallDist = 0.0;
    if (side == 0) {
        perpWallDist = sideDistX - deltaDistX;
    } else {
        perpWallDist = sideDistY - deltaDistY;
    }
    result.depth = perpWallDist;
    /* Ниже представлена реализация рыбьего глаза
    double exact_distance;
    if (side == 0) {
        exact_distance = (mapX - player.position.x + (1 - stepX) / 2) / rayDir.x;
    } else {
        exact_distance = (mapY - player.position.y + (1 - stepY) / 2) / rayDir.y;
    }
    result.depth = exact_distance * rayDir.get_length();
    */
    result.mapX = std::max(0, mapX);
    result.mapY = std::max(0, mapY);
    result.wall_id = map.at(mapX, mapY);
    if (result.wall_id < 0) {
        result.wall_id *= -1;
    }

    double wallX; 
    if (side == 0) {
        wallX = (player.position.y + perpWallDist * rayDir.y);
    } else {
        wallX = (player.position.x + perpWallDist * rayDir.x);
    }
    wallX -= std::floor(wallX);
    if ((side == 0 && rayDir.x > 0.0) || (side == 1 && rayDir.y < 0.0)) {
        wallX = 1.0 - wallX;
    }
    result.wallU = std::clamp(wallX, 0.0, 0.999999);
    switch(side) {
        case 0:
            if (stepX < 0) {
                side = 1;
            } else {
                side = 3;
            }
            break;
        case 1:
            if (stepY < 0) {
                side = 0;
            } else {
                side = 2;
            }
    }
    return result;
}

void RayCaster::render(const Player& player, const Map& map, FrameBuffer& buffer) {
    size_t width = buffer.get_width();
    size_t height = buffer.get_height();
    if (depth_buffer_.size() != width) {
        depth_buffer_.resize(width);
    }
    Color ceiling_color = rgb(40, 40, 40);
    Color floor_color = rgb(20, 20, 20);
    double half_height = static_cast<double>(height) * 0.5;
    for (size_t x = 0; x < width; ++x) {
        double cameraX = 2.0 * x / static_cast<double>(width) - 1.0;
        RayHit hit = cast_ray(player, map, cameraX);
        
        double depth = safe_depth(hit.depth);
        depth_buffer_[x] = depth;

        int line_height = static_cast<int>(height / depth);
        int draw_start = -line_height / 2 + static_cast<int>(height) / 2;
        int draw_end = line_height / 2 + static_cast<int>(height) / 2;

        int y_start = std::max(0, draw_start);
        int y_end = std::min(static_cast<int>(height)-1, draw_end);
        
        if (y_start > 0) {
            buffer.draw_vertical_line(x, 0, draw_start-1, ceiling_color);
        }
        
        /*Color wall_color = rgb(0, 180, 220);
        if (hit.side == 0 || hit.side == 2) {
            wall_color = rgb(0, 90, 110);
        }*/
        const Texture& tex = textures_.get_texture(hit.wall_id);
        bool valid = (tex.width > 0 && tex.height > 0 && !tex.pixels.empty());
        int texX = 0;
        double step_y = 0.0;
        double tex_pos = 0.0;
        if (valid) {
            texX = static_cast<int>(hit.wallU * static_cast<double>(tex.width));
            texX = std::clamp(texX, 0, tex.width - 1);

            step_y = static_cast<double>(tex.height) / static_cast<double>(line_height);
            tex_pos = (static_cast<double>(y_start) - half_height + static_cast<double>(line_height) * 0.5) * step_y;
        }

        for (int y = y_start; y <= y_end; ++y) {
            Color color = rgb(0, 180, 220);

            if (valid) {
                const int texY = std::clamp(static_cast<int>(tex_pos), 0, tex.height - 1);
                tex_pos += step_y;
                color = tex.sample(texX, texY);

                if (hit.side == 0 || hit.side == 2) {
                    const Color dimmed = rgb(
                        static_cast<std::uint8_t>(red(color) * 0.75),
                        static_cast<std::uint8_t>(green(color) * 0.75),
                        static_cast<std::uint8_t>(blue(color) * 0.75)
                    );
                    color = dimmed;
                }
            } else if (hit.side == 0 || hit.side == 2) {
                color = rgb(0, 90, 110);
            }

            color = fog_.apply(color, depth);
            buffer.set_pixel(x, y, color);
        }

        if (y_end < height - 1) {
            buffer.draw_vertical_line(x, y_end + 1, height - 1, floor_color);
        }
    }
}

const std::vector<double>& RayCaster::get_depth() const {
    return depth_buffer_;
}