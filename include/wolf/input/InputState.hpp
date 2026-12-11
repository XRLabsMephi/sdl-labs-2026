#pragma once

namespace wolf
{
struct InputState
{
    bool forward = false, backward = false;
    bool strafeLeft = false, strafeRight = false;
    bool turnLeft = false, turnRight = false;
    bool quit = false;
};
}
