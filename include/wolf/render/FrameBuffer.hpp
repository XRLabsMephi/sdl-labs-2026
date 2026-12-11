#pragma once

#include <wolf/core/Color.hpp>

#include <vector>

namespace wolf
{
class FrameBuffer
{
public:
    FrameBuffer(int width, int height);

    int width() const;
    int height() const;

    void clear(Pixel color);
    void setPixel(int x, int y, Pixel color);

    Pixel* data();
    const Pixel* data() const;

private:
    int width_ = 0, height_ = 0;
    std::vector<Pixel> pixels_;
};
}
