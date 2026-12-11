#include <wolf/raycast/Raycaster.hpp>

#include <wolf/effects/Fog.hpp>
#include <wolf/render/FrameBuffer.hpp>
#include <wolf/texture/TextureStore.hpp>
#include <wolf/world/Map.hpp>
#include <wolf/world/Player.hpp>

#include <algorithm>
#include <cmath>
#include <limits>

namespace wolf
{
namespace
{
Pixel shade(Pixel color, double factor)
{
    const auto scale = [factor](std::uint8_t value)
    {
        return static_cast<std::uint8_t>(std::clamp(static_cast<int>(value * factor), 0, 255));
    };

    return rgba(scale(red(color)), scale(green(color)), scale(blue(color)), alpha(color));
}
}

RayHit Raycaster::castRay(const Map& map, const Player& player, int screenX, int screenWidth) const
{
    RayHit result;

    const double cameraX = 2.0 * screenX / static_cast<double>(screenWidth) - 1.0;
    const Vec2 rayDir = player.direction + player.cameraPlane * cameraX;

    int mapX = static_cast<int>(std::floor(player.position.x));
    int mapY = static_cast<int>(std::floor(player.position.y));

    const double deltaDistX = std::abs(rayDir.x) < 1e-12 ? std::numeric_limits<double>::infinity() : std::abs(1.0 / rayDir.x);
    const double deltaDistY = std::abs(rayDir.y) < 1e-12 ? std::numeric_limits<double>::infinity() : std::abs(1.0 / rayDir.y);

    int stepX = 0, stepY = 0;
    double sideDistX = 0.0, sideDistY = 0.0;

    if (rayDir.x < 0.0)
    {
        stepX = -1;
        sideDistX = (player.position.x - mapX) * deltaDistX;
    }
    else
    {
        stepX = 1;
        sideDistX = (mapX + 1.0 - player.position.x) * deltaDistX;
    }

    if (rayDir.y < 0.0)
    {
        stepY = -1;
        sideDistY = (player.position.y - mapY) * deltaDistY;
    }
    else
    {
        stepY = 1;
        sideDistY = (mapY + 1.0 - player.position.y) * deltaDistY;
    }

    int side = 0;

    for (int iteration = 0; iteration < 256; ++iteration)
    {
        if (sideDistX < sideDistY)
        {
            sideDistX += deltaDistX;
            mapX += stepX;
            side = 0;
        }
        else
        {
            sideDistY += deltaDistY;
            mapY += stepY;
            side = 1;
        }

        const int wallId = map.cell(mapX, mapY);

        if (wallId != 0)
        {
            result.hit = true;
            result.mapX = mapX;
            result.mapY = mapY;
            result.wallId = wallId;
            result.side = side;
            break;
        }
    }

    if (!result.hit)
    {
        return result;
    }

    if (side == 0)
    {
        result.depth = (mapX - player.position.x + (1 - stepX) / 2.0) / rayDir.x;
    }
    else
    {
        result.depth = (mapY - player.position.y + (1 - stepY) / 2.0) / rayDir.y;
    }

    result.depth = std::max(result.depth, 0.0001);

    const double wallPosition = side == 0 ? player.position.y + result.depth * rayDir.y : player.position.x + result.depth * rayDir.x;
    result.wallU = wallPosition - std::floor(wallPosition);

    if (side == 0 && rayDir.x > 0.0)
    {
        result.wallU = 1.0 - result.wallU;
    }

    if (side == 1 && rayDir.y < 0.0)
    {
        result.wallU = 1.0 - result.wallU;
    }

    return result;
}

void Raycaster::render(const Map& map, const Player& player, const TextureStore& textures, const Fog& fog, FrameBuffer& frameBuffer)
{
    const int width = frameBuffer.width();
    const int height = frameBuffer.height();

    const Pixel ceiling = rgba(104, 135, 158);
    const Pixel floor = rgba(76, 70, 64);

    for (int y = 0; y < height; ++y)
    {
        const Pixel color = y < height / 2 ? ceiling : floor;

        for (int x = 0; x < width; ++x)
        {
            frameBuffer.setPixel(x, y, color);
        }
    }

    depthBuffer_.assign(width, std::numeric_limits<double>::infinity());

    for (int x = 0; x < width; ++x)
    {
        const RayHit hit = castRay(map, player, x, width);

        if (!hit.hit)
        {
            continue;
        }

        depthBuffer_[x] = hit.depth;

        const Texture& texture = textures.get(hit.wallId);
        const double wallHeight = height / hit.depth;
        const double rawStart = height / 2.0 - wallHeight / 2.0;
        const double rawEnd = height / 2.0 + wallHeight / 2.0;

        const int drawStart = std::max(0, static_cast<int>(std::floor(rawStart)));
        const int drawEnd = std::min(height - 1, static_cast<int>(std::ceil(rawEnd)));
        const int textureX = std::clamp(static_cast<int>(hit.wallU * texture.width), 0, texture.width - 1);

        for (int y = drawStart; y <= drawEnd; ++y)
        {
            const double textureV = (y + 0.5 - rawStart) / wallHeight;
            const int textureY = std::clamp(static_cast<int>(textureV * texture.height), 0, texture.height - 1);

            Pixel color = texture.sample(textureX, textureY);

            if (hit.side == 1)
            {
                color = shade(color, 0.72);
            }

            frameBuffer.setPixel(x, y, fog.apply(color, hit.depth));
        }
    }
}

const std::vector<double>& Raycaster::depthBuffer() const
{
    return depthBuffer_;
}
}
