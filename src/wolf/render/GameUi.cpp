#include "wolf/render/GameUi.hpp"
#include <algorithm>
#include <array>
#include <map>
#include <string>

namespace wolf {

    namespace {
    const std::map<char, std::array<int, 7>> font{
        {'A', {14,17,17,31,17,17,17}},
        {'B', {30,17,17,30,17,17,30}},
        {'C', {14,17,16,16,16,17,14}},
        {'D', {30,17,17,17,17,17,30}},
        {'E', {31,16,16,30,16,16,31}},
        {'F', {31,16,16,30,16,16,16}},
        {'G', {14,17,16,23,17,17,14}},
        {'H', {17,17,17,31,17,17,17}},
        {'I', {31,4,4,4,4,4,31}},
        {'J', {7,2,2,2,18,18,12}},
        {'K', {17,18,20,24,20,18,17}},
        {'L', {16,16,16,16,16,16,31}},
        {'M', {17,27,21,21,17,17,17}},
        {'N', {17,25,21,19,17,17,17}},
        {'O', {14,17,17,17,17,17,14}},
        {'P', {30,17,17,30,16,16,16}},
        {'Q', {14,17,17,17,21,18,13}},
        {'R', {30,17,17,30,20,18,17}},
        {'S', {15,16,16,14,1,1,30}},
        {'T', {31,4,4,4,4,4,4}},
        {'U', {17,17,17,17,17,17,14}},
        {'V', {17,17,17,17,17,10,4}},
        {'W', {17,17,17,21,21,21,10}},
        {'X', {17,17,10,4,10,17,17}},
        {'Y', {17,17,10,4,4,4,4}},
        {'Z', {31,1,2,4,8,16,31}},
        {'0', {14,17,19,21,25,17,14}},
        {'1', {4,12,4,4,4,4,14}},
        {'2', {14,17,1,2,4,8,31}},
        {'3', {30,1,1,14,1,1,30}},
        {'4', {2,6,10,18,31,2,2}},
        {'5', {31,16,16,30,1,1,30}},
        {'6', {14,16,16,30,17,17,14}},
        {'7', {31,1,2,4,8,8,8}},
        {'8', {14,17,17,14,17,17,14}},
        {'9', {14,17,17,15,1,1,14}},
        {':', {0,4,4,0,4,4,0}},
        {'/', {1,2,2,4,8,8,16}}
    };
    int text_width(const std::string& text, int scale) {
        return text.empty() ? 0 : (static_cast<int>(text.size()) * 6 - 1) * scale;
    }
    void draw_text(FrameBuffer& frame, const std::string& text,
                   int x, int y, int scale, Color color) {
        for (char c : text) {
            auto it = font.find(c);
            if (it != font.end()) {
                for (int row = 0; row < 7; ++row) {
                    for (int col = 0; col < 5; ++col) {
                        if (it->second[row] & (1 << (4 - col))) {
                            frame.fillRect(x + col * scale, y + row * scale,
                                           scale, scale, color);
                        }
                    }
                }
            }
            x += 6 * scale;
        }
    }
    void draw_centered(FrameBuffer& frame, const std::string& text,
                       int y, int scale, Color color) {
        draw_text(frame, text, (frame.width() - text_width(text, scale)) / 2,
                  y, scale, color);
    }
    }
    void draw_game_ui(FrameBuffer& frame, int collected, int total,
                      unsigned long long seconds, bool won) {
        const int w = frame.width();
        const int h = frame.height();
        const Color gold{255, 207, 87, 255};
        const Color white{235, 240, 250, 255};
        const Color dark{15, 20, 32, 255};
        if (won) {
            for (int y = 0; y < h; ++y) {
                for (int x = 0; x < w; ++x) {
                    Color c = frame.data()[static_cast<std::size_t>(y) * w + x];
                    c.r /= 3;
                    c.g /= 3;
                    c.b /= 3;
                    frame.setPixel(x, y, c);
                }
            }
        }
        const int padding = std::max(8, w / 80);
        const int hud_scale = std::max(1, std::min(w / 180, h / 70));
        const std::string time = std::to_string(seconds / 60) +
            (seconds % 60 < 10 ? ":0" : ":") + std::to_string(seconds % 60);
        const std::string hud = "KEYS " + std::to_string(collected) + "/" +
            std::to_string(total) + "   TIME " + time;
        const int hud_width = text_width(hud, hud_scale) + 2 * padding;
        frame.fillRect(padding, padding, hud_width, 7 * hud_scale + 2 * padding, dark);
        frame.fillRect(padding, padding, 3, 7 * hud_scale + 2 * padding, gold);
        draw_text(frame, hud, 2 * padding, 2 * padding, hud_scale, white);
        if (!won) {
            if (total > 0 && collected == total) {
                int y = h - 7 * hud_scale - 2 * padding;
                int width = text_width("FIND THE EXIT", hud_scale) + 2 * padding;
                frame.fillRect((w - width) / 2, y - padding, width,
                               7 * hud_scale + 2 * padding, dark);
                draw_centered(frame, "FIND THE EXIT", y, hud_scale, gold);
            }
            return;
        }
        const int panel_width = w * 4 / 5;
        const int title_scale = std::max(1, std::min((panel_width - 40) / 42, h / 30));
        const int hint_scale = std::max(1, title_scale / 3);
        const int gap = 4 * hint_scale;
        const int panel_height = 7 * title_scale + 7 * hint_scale + gap + 48;
        const int panel_x = (w - panel_width) / 2;
        const int panel_y = (h - panel_height) / 2;
        frame.fillRect(panel_x + 8, panel_y + 8, panel_width, panel_height, {5, 7, 12, 255});
        frame.fillRect(panel_x, panel_y, panel_width, panel_height, gold);
        frame.fillRect(panel_x + 3, panel_y + 3, panel_width - 6, panel_height - 6, dark);
        const int title_y = panel_y + 24;
        const int shadow = std::max(1, title_scale / 6);
        draw_text(frame, "VICTORY",
                  (w - text_width("VICTORY", title_scale)) / 2 + shadow,
                  title_y + shadow, title_scale, {110, 64, 20, 255});
        draw_centered(frame, "VICTORY", title_y, title_scale, gold);
        draw_centered(frame, "PRESS T TO RESTART",
                      title_y + 7 * title_scale + gap, hint_scale, white);
    }

}
