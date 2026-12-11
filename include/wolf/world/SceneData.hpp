#pragma once

#include "sprite/Sprite.hpp"
#include <vector>

class SceneData
{
public:
    void addSprite(const Sprite& sprite);

    [[nodiscard]] const std::vector<Sprite>& getSprites() const;

    std::vector<Sprite>& getSprites();

    void clear();

    [[nodiscard]] std::size_t size() const;

    void initialize();

private:
    std::vector<Sprite> sprites;
};
