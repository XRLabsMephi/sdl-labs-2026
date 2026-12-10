#pragma once

#include "core/Color.hpp"

struct Fog {
    bool enabled = true;
    double start = 2.0;
    double end = 16.0;
    Color color = rgb(40, 44, 52);

    [[nodiscard]] double factor(double depth) const noexcept;
    [[nodiscard]] Color apply(Color base_color, double depth) const noexcept;
};