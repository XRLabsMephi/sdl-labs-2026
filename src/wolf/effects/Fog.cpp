#include "effects/Fog.hpp"

#include <algorithm>
#include <cmath>

namespace {

inline std::uint8_t lerp_u8(std::uint8_t a, std::uint8_t b, double t) noexcept {
    const double val = static_cast<double>(a) * (1.0 - t) + static_cast<double>(b) * t;
    return static_cast<std::uint8_t>(std::clamp(std::lround(val), 0L, 255L));
}

}

double Fog::factor(double depth) const noexcept {
    if (!enabled || !std::isfinite(depth) || depth <= start) {
        return 0.0;
    }
    if (end <= start) {
        return 1.0;
    }
    const double raw = (depth - start) / (end - start);
    return std::clamp(raw, 0.0, 1.0);
}

Color Fog::apply(Color base_color, double depth) const noexcept {
    const double t = factor(depth);
    if (t <= 0.0) {
        return base_color;
    }
    if (t >= 1.0) {
        return rgb(red(color), green(color), blue(color));
    }

    return rgb(
        lerp_u8(red(base_color), red(color), t),
        lerp_u8(green(base_color), green(color), t),
        lerp_u8(blue(base_color), blue(color), t)
    );
}