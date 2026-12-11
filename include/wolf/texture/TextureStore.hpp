#pragma once

#include "texture/Texture.hpp"

#include <unordered_map>
#include <string>
#include <cstddef>

class TextureStore
{
public:
    bool load(int textureId, const std::string& path);

    [[nodiscard]] const Texture& get_texture(int textureId) const;

    [[nodiscard]] bool contains(int textureId) const;

    void clear();

    [[nodiscard]] std::size_t size() const;

private:
    std::unordered_map<int, Texture> textures;
};
