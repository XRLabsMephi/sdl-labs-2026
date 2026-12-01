#pragma once

#include <wolf/raycast/RayHit.hpp>

#include <vector>

namespace wolf
{
class Fog;
class FrameBuffer;
class Map;
struct Player;
class TextureStore;

class Raycaster
{
public:
    RayHit castRay(const Map& map, const Player& player, int screenX, int screenWidth) const;
    void render(const Map& map, const Player& player, const TextureStore& textures, const Fog& fog, FrameBuffer& frameBuffer);

    const std::vector<double>& depthBuffer() const;

private:
    std::vector<double> depthBuffer_;
};
}
