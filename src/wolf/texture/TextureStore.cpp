#include <wolf/texture/TextureStore.hpp>

#include <SDL3/SDL.h>

#include <cstring>

namespace wolf
{
bool TextureStore::load(int id, const std::string& path)
{
    SDL_Surface* source = SDL_LoadBMP(path.c_str());

    if (!source)
    {
        return false;
    }

    SDL_Surface* converted = SDL_ConvertSurface(source, SDL_PIXELFORMAT_ARGB8888);
    SDL_DestroySurface(source);

    if (!converted)
    {
        return false;
    }

    Texture texture;
    texture.width = converted->w;
    texture.height = converted->h;
    texture.pixels.resize(static_cast<std::size_t>(texture.width) * texture.height);

    for (int y = 0; y < texture.height; ++y)
    {
        const auto* sourceRow = static_cast<const std::uint8_t*>(converted->pixels) + y * converted->pitch;
        auto* destinationRow = texture.pixels.data() + static_cast<std::size_t>(y) * texture.width;
        std::memcpy(destinationRow, sourceRow, static_cast<std::size_t>(texture.width) * sizeof(Pixel));
    }

    SDL_DestroySurface(converted);
    textures_[id] = std::move(texture);

    return true;
}

const Texture& TextureStore::get(int id) const
{
    const auto it = textures_.find(id);
    return it == textures_.end() ? fallback_ : it->second;
}
}
