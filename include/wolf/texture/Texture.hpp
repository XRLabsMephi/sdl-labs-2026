#pragma once
#include <vector>
#include <cstdint>

struct Texture {
    int width = 0;
    int height = 0;
    std::vector<std::uint32_t> pixels;

    [[nodiscard]] std::uint32_t sample(int x, int y) const {
        if (pixels.empty() || width == 0 || height == 0) {
            return 0;
        }
        if (x < 0) {
            x = 0;
        } else if (x >= width) {
            x = width - 1;
        }
        if (y < 0) {
            y = 0;
        } else if (y >= height) {
            y = height - 1;
        }
        return pixels[y * width + x];
    }
};