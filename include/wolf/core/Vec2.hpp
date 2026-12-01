#pragma once

namespace wolf
{
struct Vec2
{
    double x = 0.0, y = 0.0;
};

inline Vec2 operator+(const Vec2& a, const Vec2& b)
{
    return {a.x + b.x, a.y + b.y};
}

inline Vec2 operator-(const Vec2& a, const Vec2& b)
{
    return {a.x - b.x, a.y - b.y};
}

inline Vec2 operator*(const Vec2& v, double scalar)
{
    return {v.x * scalar, v.y * scalar};
}
}
