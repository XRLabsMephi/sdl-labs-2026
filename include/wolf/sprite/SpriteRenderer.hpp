#pragma once

#include <wolf/sprite/Sprite.hpp>

#include <vector>

namespace wolf
{
class Fog;
class FrameBuffer;
struct Player;
class TextureStore;

class SpriteRenderer
{
public:
    void render(const std::vector<Sprite>& sprites, const Player& player, const TextureStore& textures, const Fog& fog, const std::vector<double>& depthBuffer, FrameBuffer& frameBuffer) const;
};
}
