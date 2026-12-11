#pragma once

#include <wolf/texture/Texture.hpp>

#include <string>
#include <unordered_map>

namespace wolf
{
class TextureStore
{
public:
    bool load(int id, const std::string& path);
    const Texture& get(int id) const;

private:
    std::unordered_map<int, Texture> textures_;
    Texture fallback_{1, 1, {rgba(255, 0, 255)}};
};
}
