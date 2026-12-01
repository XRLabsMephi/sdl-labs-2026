#pragma once

#include <wolf/core/Color.hpp>

#include <algorithm>

namespace wolf
{
class Fog
{
public:
    Fog(double start, double end, Pixel color) : start_(start), end_(end), color_(color)
    {
    }

    Pixel apply(Pixel source, double depth) const
    {
        const double factor = std::clamp((depth - start_) / (end_ - start_), 0.0, 1.0);
        const auto mix = [factor](std::uint8_t a, std::uint8_t b)
        {
            return static_cast<std::uint8_t>(std::clamp(static_cast<int>(a * (1.0 - factor) + b * factor), 0, 255));
        };

        return rgba(mix(red(source), red(color_)), mix(green(source), green(color_)), mix(blue(source), blue(color_)), alpha(source));
    }

    Pixel color() const
    {
        return color_;
    }

private:
    double start_ = 0.0, end_ = 1.0;
    Pixel color_ = rgba(0, 0, 0);
};
}
