#include "sprite/SpriteRenderer.hpp"
#include "core/Color.hpp"
#include "texture/Texture.hpp"

#include <algorithm>
#include <cmath>

void SpriteRenderer::render(
    const Player& player,
    const std::vector<Sprite>& sprites,
    const std::vector<double>& depth_buffer,
    FrameBuffer& buffer
) const {
    const int width = static_cast<int>(buffer.get_width());
    const int height = static_cast<int>(buffer.get_height());
    if (width <= 0 || height <= 0 || sprites.empty()) {
        return;
    }

    if (depth_buffer.size() != static_cast<size_t>(width)) {
        return;
    }

    // Копируем список спрайтов, чтобы посчитать дистанцию и отсортировать от дальних к ближним
    std::vector<Sprite> sorted = sprites;
    for (auto& sprite : sorted) {
        const double dx = sprite.position.x - player.position.x;
        const double dy = sprite.position.y - player.position.y;
        sprite.distanceToPlayer = dx * dx + dy * dy;
    }

    std::sort(sorted.begin(), sorted.end(), [](const Sprite& a, const Sprite& b) {
        return a.distanceToPlayer > b.distanceToPlayer;
    });

    const double dirX = player.direction.x;
    const double dirY = player.direction.y;
    const double planeX = player.camera_plane.x;
    const double planeY = player.camera_plane.y;

    const double det = planeX * dirY - dirX * planeY;
    if (std::abs(det) < 1e-12) {
        return;
    }
    const double invDet = 1.0 / det;

    for (const auto& sprite : sorted) {
        const double spriteX = sprite.position.x - player.position.x;
        const double spriteY = sprite.position.y - player.position.y;

        const double transformX = invDet * (dirY * spriteX - dirX * spriteY);
        const double transformY = invDet * (-planeY * spriteX + planeX * spriteY);

        // Спрайт позади камеры или слишком близко к плоскости проекции
        if (transformY <= 1e-6) {
            continue;
        }

        const Texture& tex = textures_.get_texture(sprite.textureId);
        if (tex.width <= 0 || tex.height <= 0 || tex.pixels.empty()) {
            continue;
        }

        const double safe_scale = (sprite.scale > 0.0) ? sprite.scale : 1.0;

        const int spriteScreenX = static_cast<int>(
            (static_cast<double>(width) * 0.5) * (1.0 + transformX / transformY)
        );

        const int spriteHeight = std::max(
            1,
            static_cast<int>(std::abs(static_cast<double>(height) / transformY) * safe_scale)
        );
        const int spriteWidth = std::max(
            1,
            static_cast<int>(std::abs(static_cast<double>(height) / transformY) * safe_scale)
        );

        int drawStartY = -spriteHeight / 2 + height / 2;
        int drawEndY   =  spriteHeight / 2 + height / 2;
        const int drawStartX = -spriteWidth / 2 + spriteScreenX;
        const int drawEndX   =  spriteWidth / 2 + spriteScreenX;

        const int xStart = std::max(0, drawStartX);
        const int xEnd   = std::min(width - 1, drawEndX);
        const int yStart = std::max(0, drawStartY);
        const int yEnd   = std::min(height - 1, drawEndY);

        for (int stripe = xStart; stripe <= xEnd; ++stripe) {
            // Проверка Z-буфера: если стена ближе, этот столбец спрайта не рисуем
            if (transformY >= depth_buffer[static_cast<size_t>(stripe)]) {
                continue;
            }

            const int texX = std::clamp(
                static_cast<int>(
                    static_cast<double>(stripe - drawStartX) * static_cast<double>(tex.width) /
                    static_cast<double>(spriteWidth)
                ),
                0,
                tex.width - 1
            );

            for (int y = yStart; y <= yEnd; ++y) {
                // Смещение относительно верхнего края не обрезанного спрайта (drawStartY),
                // чтобы при обрезке сверху текстура не прыгала
                const int d = y - drawStartY;
                const int texY = std::clamp(
                    static_cast<int>(
                        static_cast<double>(d) * static_cast<double>(tex.height) /
                        static_cast<double>(spriteHeight)
                    ),
                    0,
                    tex.height - 1
                );

                Color color = tex.sample(texX, texY);
                if (alpha(color) == 0) {
                    continue;
                }
                color = fog_.apply(color, transformY);
                buffer.set_pixel(stripe, y, color);
                buffer.set_pixel(stripe, y, color);
            }
        }
    }
}