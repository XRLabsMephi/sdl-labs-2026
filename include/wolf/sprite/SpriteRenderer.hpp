#pragma once

#include "core/Vector2.hpp"
#include "render/FrameBuffer.hpp"
#include "world/Player.hpp"
#include "sprite/Sprite.hpp"
#include "texture/TextureStore.hpp"
#include "effects/Fog.hpp"

#include <vector>

class SpriteRenderer {
    const TextureStore& textures_;
    Fog fog_;

public:
    explicit SpriteRenderer(const TextureStore& textures) : textures_(textures), fog_() {}

    void render(
        const Player& player,
        const std::vector<Sprite>& sprites,
        const std::vector<double>& depth_buffer,
        FrameBuffer& buffer
    ) const;
};