#pragma once
#include "wolf/render/FrameBuffer.hpp"
namespace wolf {
void draw_game_ui(FrameBuffer& frame, int collected, int total,
                  unsigned long long seconds, bool won);
}
