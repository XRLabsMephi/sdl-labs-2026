#pragma once

#include <algorithm>
#include <cstdint>

namespace wolf
{
using Pixel = std::uint32_t;

constexpr Pixel rgba(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a = 255)
{
    return (static_cast<Pixel>(a) << 24) | (static_cast<Pixel>(r) << 16) | (static_cast<Pixel>(g) << 8) | static_cast<Pixel>(b);
}

constexpr std::uint8_t red(Pixel color)
{
    return static_cast<std::uint8_t>((color >> 16) & 0xff);
}

constexpr std::uint8_t green(Pixel color)
{
    return static_cast<std::uint8_t>((color >> 8) & 0xff);
}

constexpr std::uint8_t blue(Pixel color)
{
    return static_cast<std::uint8_t>(color & 0xff);
}

constexpr std::uint8_t alpha(Pixel color)
{
    return static_cast<std::uint8_t>((color >> 24) & 0xff);
}
}
