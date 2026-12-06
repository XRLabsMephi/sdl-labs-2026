#include "texture/TextureStore.hpp"
#include "core/Color.hpp"

#include <SDL3/SDL.h>

#include <cassert>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    TextureStore store;

    assert(store.size() == 0);
    assert(!store.contains(1));

    SDL_Surface* surface = SDL_CreateSurface(
            2, 2, SDL_PIXELFORMAT_ARGB8888
    );

    assert(surface != nullptr);

    const auto redPixel = SDL_MapSurfaceRGB(surface, 255, 0, 0);

    const bool fillResult = SDL_FillSurfaceRect(
            surface, nullptr, redPixel
    );

    assert(fillResult);

    const std::string testPath = "TextureStoreTest.bmp";

    const bool saveResult = SDL_SaveBMP(
            surface, testPath.c_str()
    );

    assert(saveResult);

    SDL_DestroySurface(surface);

    const bool loaded = store.load(1, testPath);

    assert(loaded);
    assert(store.contains(1));
    assert(store.size() == 1);

    const Texture& texture = store.get_texture(1);

    assert(texture.width == 2);
    assert(texture.height == 2);
    assert(texture.pixels.size() == 4);

    const std::uint32_t pixel = texture.sample(0, 0);

    assert(red(pixel) == 255);
    assert(green(pixel) == 0);
    assert(blue(pixel) == 0);

    SDL_SetLogPriority(
            SDL_LOG_CATEGORY_ERROR,
            SDL_LOG_PRIORITY_CRITICAL
    );

    const bool missingFileLoaded = store.load(
            99, "missing_texture.bmp"
    );

    SDL_SetLogPriority(
            SDL_LOG_CATEGORY_ERROR,
            SDL_LOG_PRIORITY_INFO
    );

    assert(!missingFileLoaded);
    assert(!store.contains(99));
    assert(store.size() == 1);

    bool exceptionThrown = false;

    try {
        store.get_texture(99);
    } catch (const std::out_of_range&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    store.clear();

    assert(store.size() == 0);
    assert(!store.contains(1));

    std::filesystem::remove(testPath);

    std::cout << "TextureStore tests passed!\n";

    return 0;
}