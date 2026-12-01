#pragma once

#include <wolf/core/Color.hpp>

#include <algorithm>
#include <vector>

namespace wolf
{
struct Texture
{
    int width = 0, height = 0;
    std::vector<Pixel> pixels;

    bool empty() const
    {
        return width <= 0 || height <= 0 || pixels.empty();
    }

    Pixel sample(int x, int y) const
    {
        if (empty())
        {
            return rgba(255, 0, 255);
        }

        x = std::clamp(x, 0, width - 1);
        y = std::clamp(y, 0, height - 1);

        return pixels[static_cast<std::size_t>(y) * width + x];
    }
};
}
