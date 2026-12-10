#pragma once
#include "core/Vector2.hpp"

struct Sprite {
    Vector2 position = {0, 0};
    int textureId = 0;
    double scale = 1.0;

    double distanceToPlayer = 0.0;

    Sprite() = default;

    Sprite(Vector2 position, int textureId, double scale = 1.0)
            : position(position),
              textureId(textureId),
              scale(scale) {}
};