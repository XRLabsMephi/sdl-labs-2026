#include <wolf/sprite/SpriteRenderer.hpp>

#include <wolf/effects/Fog.hpp>
#include <wolf/render/FrameBuffer.hpp>
#include <wolf/texture/TextureStore.hpp>
#include <wolf/world/Player.hpp>

#include <algorithm>
#include <cmath>

namespace wolf
{
namespace
{
struct RenderSprite
{
    const Sprite* sprite = nullptr;
    double depth = 0.0;
};

bool transparent(Pixel color)
{
    return alpha(color) == 0 || (red(color) == 255 && green(color) == 0 && blue(color) == 255);
}
}

void SpriteRenderer::render(const std::vector<Sprite>& sprites, const Player& player, const TextureStore& textures, const Fog& fog, const std::vector<double>& depthBuffer, FrameBuffer& frameBuffer) const
{
    std::vector<RenderSprite> ordered;
    ordered.reserve(sprites.size());

    for (const Sprite& sprite : sprites)
    {
        const Vec2 relative = sprite.position - player.position;
        const double depth = relative.x * player.direction.x + relative.y * player.direction.y;

        if (depth > 0.01)
        {
            ordered.push_back({&sprite, depth});
        }
    }

    std::sort(ordered.begin(), ordered.end(), [](const RenderSprite& a, const RenderSprite& b)
    {
        return a.depth > b.depth;
    });

    const int screenWidth = frameBuffer.width();
    const int screenHeight = frameBuffer.height();
    const double determinant = player.cameraPlane.x * player.direction.y - player.direction.x * player.cameraPlane.y;

    if (std::abs(determinant) < 1e-12)
    {
        return;
    }

    const double inverseDeterminant = 1.0 / determinant;

    for (const RenderSprite& item : ordered)
    {
        const Sprite& sprite = *item.sprite;
        const Texture& texture = textures.get(sprite.textureId);
        const Vec2 relative = sprite.position - player.position;

        const double cameraX = inverseDeterminant * (player.direction.y * relative.x - player.direction.x * relative.y);
        const double depth = inverseDeterminant * (-player.cameraPlane.y * relative.x + player.cameraPlane.x * relative.y);

        if (depth <= 0.01)
        {
            continue;
        }

        const int spriteScreenX = static_cast<int>((screenWidth / 2.0) * (1.0 + cameraX / depth));
        const double spriteHeight = std::abs(screenHeight / depth * sprite.scale);
        const double spriteWidth = spriteHeight * texture.width / static_cast<double>(texture.height);

        const double rawStartX = spriteScreenX - spriteWidth / 2.0;
        const double rawEndX = spriteScreenX + spriteWidth / 2.0;
        const double rawStartY = screenHeight / 2.0 - spriteHeight / 2.0;
        const double rawEndY = screenHeight / 2.0 + spriteHeight / 2.0;

        const int drawStartX = std::max(0, static_cast<int>(std::floor(rawStartX)));
        const int drawEndX = std::min(screenWidth - 1, static_cast<int>(std::ceil(rawEndX)));
        const int drawStartY = std::max(0, static_cast<int>(std::floor(rawStartY)));
        const int drawEndY = std::min(screenHeight - 1, static_cast<int>(std::ceil(rawEndY)));

        for (int x = drawStartX; x <= drawEndX; ++x)
        {
            if (x < 0 || x >= static_cast<int>(depthBuffer.size()) || depth >= depthBuffer[x])
            {
                continue;
            }

            const double textureU = (x + 0.5 - rawStartX) / spriteWidth;
            const int textureX = std::clamp(static_cast<int>(textureU * texture.width), 0, texture.width - 1);

            for (int y = drawStartY; y <= drawEndY; ++y)
            {
                const double textureV = (y + 0.5 - rawStartY) / spriteHeight;
                const int textureY = std::clamp(static_cast<int>(textureV * texture.height), 0, texture.height - 1);
                const Pixel color = texture.sample(textureX, textureY);

                if (transparent(color))
                {
                    continue;
                }

                frameBuffer.setPixel(x, y, fog.apply(color, depth));
            }
        }
    }
}
}
