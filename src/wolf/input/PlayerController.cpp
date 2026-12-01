#include <wolf/input/PlayerController.hpp>

#include <cmath>

namespace wolf
{
bool PlayerController::canStand(const Map& map, double x, double y) const
{
    constexpr double radius = 0.20;

    return !map.isWall(static_cast<int>(std::floor(x - radius)), static_cast<int>(std::floor(y - radius))) &&
           !map.isWall(static_cast<int>(std::floor(x + radius)), static_cast<int>(std::floor(y - radius))) &&
           !map.isWall(static_cast<int>(std::floor(x - radius)), static_cast<int>(std::floor(y + radius))) &&
           !map.isWall(static_cast<int>(std::floor(x + radius)), static_cast<int>(std::floor(y + radius)));
}

void PlayerController::move(Player& player, const Map& map, const Vec2& movement) const
{
    const double nextX = player.position.x + movement.x;
    const double nextY = player.position.y + movement.y;

    if (canStand(map, nextX, player.position.y))
    {
        player.position.x = nextX;
    }

    if (canStand(map, player.position.x, nextY))
    {
        player.position.y = nextY;
    }
}

void PlayerController::rotate(Player& player, double angle) const
{
    const double cosine = std::cos(angle), sine = std::sin(angle);

    const double oldDirectionX = player.direction.x;
    player.direction.x = player.direction.x * cosine - player.direction.y * sine;
    player.direction.y = oldDirectionX * sine + player.direction.y * cosine;

    const double oldPlaneX = player.cameraPlane.x;
    player.cameraPlane.x = player.cameraPlane.x * cosine - player.cameraPlane.y * sine;
    player.cameraPlane.y = oldPlaneX * sine + player.cameraPlane.y * cosine;
}

void PlayerController::update(Player& player, const Map& map, const InputState& input, double deltaTime) const
{
    constexpr double moveSpeed = 2.8;
    constexpr double rotationSpeed = 1.8;

    const double moveAmount = moveSpeed * deltaTime;
    const double rotationAmount = rotationSpeed * deltaTime;
    const Vec2 right{-player.direction.y, player.direction.x};
    double forward = static_cast<int>(input.forward) - static_cast<int>(input.backward);
    double strafe = static_cast<int>(input.strafeRight) - static_cast<int>(input.strafeLeft);
    if (forward != 0.0 && strafe != 0.0)
    {
        forward /= std::sqrt(2.0);
        strafe /= std::sqrt(2.0);
    }
    move(player, map, (player.direction * forward + right * strafe) * moveAmount);

    if (input.turnLeft)
    {
        rotate(player, -rotationAmount);
    }

    if (input.turnRight)
    {
        rotate(player, rotationAmount);
    }
}
}
