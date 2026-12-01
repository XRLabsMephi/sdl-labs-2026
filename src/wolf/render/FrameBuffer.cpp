#include <wolf/render/FrameBuffer.hpp>

#include <algorithm>

namespace wolf
{
FrameBuffer::FrameBuffer(int width, int height) : width_(width), height_(height), pixels_(static_cast<std::size_t>(width) * height)
{
}

int FrameBuffer::width() const
{
    return width_;
}

int FrameBuffer::height() const
{
    return height_;
}

void FrameBuffer::clear(Pixel color)
{
    std::fill(pixels_.begin(), pixels_.end(), color);
}

void FrameBuffer::setPixel(int x, int y, Pixel color)
{
    if (x < 0 || y < 0 || x >= width_ || y >= height_)
    {
        return;
    }

    pixels_[static_cast<std::size_t>(y) * width_ + x] = color;
}

Pixel* FrameBuffer::data()
{
    return pixels_.data();
}

const Pixel* FrameBuffer::data() const
{
    return pixels_.data();
}
}
