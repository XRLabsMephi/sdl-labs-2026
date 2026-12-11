#pragma once

namespace wolf
{
struct RayHit
{
    bool hit = false;
    double depth = 0.0;
    double wallU = 0.0;
    int mapX = 0, mapY = 0;
    int wallId = 0;
    int side = 0;
};
}
