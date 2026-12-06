#include "texture/TextureStore.hpp"

#include <SDL3/SDL.h>

#include <cstdint>
#include <iostream>
#include <vector>

bool TextureStore::load(int textureId, const std::string& path)
{
    SDL_Surface* loadedSurface = SDL_LoadBMP(path.c_str());

    if (loadedSurface == nullptr)
    {
        std::cerr << "Failed to load texture: "
                  << path << "\n"
                  << SDL_GetError() << '\n';

        return false;
    }

    SDL_Surface* convertedSurface =
            SDL_ConvertSurface(
                    loadedSurface,
                    SDL_PIXELFORMAT_ARGB8888
            );

    SDL_DestroySurface(loadedSurface);

    if (convertedSurface == nullptr)
    {
        std::cerr << "Failed to convert texture: "
                  << path << "\n"
                  << SDL_GetError() << '\n';

        return false;
    }

    if (!SDL_LockSurface(convertedSurface))
    {
        std::cerr << "Failed to lock texture surface: "
                  << path << "\n"
                  << SDL_GetError() << '\n';

        SDL_DestroySurface(convertedSurface);
        return false;
    }

    Texture texture;

    texture.width = convertedSurface->w;
    texture.height = convertedSurface->h;

    texture.pixels.resize(
            static_cast<std::size_t>(texture.width) *
            static_cast<std::size_t>(texture.height)
    );

    const auto* source =
            static_cast<const std::uint8_t*>(
                    convertedSurface->pixels
            );

    for (int y = 0; y < texture.height; ++y)
    {
        const auto* row =
                reinterpret_cast<const std::uint32_t*>(
                        source + y * convertedSurface->pitch
                );

        for (int x = 0; x < texture.width; ++x)
        {
            texture.pixels[
                    static_cast<std::size_t>(y) *
                    texture.width + x
            ] = row[x];
        }
    }

    SDL_UnlockSurface(convertedSurface);
    SDL_DestroySurface(convertedSurface);

    textures.insert_or_assign(textureId, std::move(texture));

    return true;
}

const Texture* TextureStore::get(int textureId) const
{
    auto it = textures.find(textureId);

    if (it == textures.end())
    {
        return nullptr;
    }

    return &it->second;
}

bool TextureStore::contains(int textureId) const
{
    return textures.find(textureId) != textures.end();
}

void TextureStore::clear()
{
    textures.clear();
}

std::size_t TextureStore::size() const
{
    return textures.size();
}
