#include "wolf/world/MazeGame.hpp"

#include <cmath>
#include <utility>

namespace wolf {

    MazeGame::MazeGame(std::vector<Sprite> keys)
        : initial_keys_(std::move(keys)),
          keys_(initial_keys_) {
    }

    void MazeGame::collect_keys(Vec2 position) {
        if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
            return;
        }

        const double pickup_radius = 0.45;

        for (std::size_t i = 0; i < keys_.size();) {
            const Sprite& key = keys_[i];

            bool same_cell =
                std::floor(position.x) == std::floor(key.position.x) &&
                std::floor(position.y) == std::floor(key.position.y);

            double dx = position.x - key.position.x;
            double dy = position.y - key.position.y;

            if (same_cell && dx * dx + dy * dy <= pickup_radius * pickup_radius) {
                keys_.erase(keys_.begin() + i);
                ++collected_keys_;
            } else {
                ++i;
            }
        }
    }

    void MazeGame::reset() {
        keys_ = initial_keys_;
        collected_keys_ = 0;
        won_ = false;
    }

    void MazeGame::check_exit(Vec2 position, Vec2 exit_position) {
        if (won_ || !all_keys_collected() ||
            !std::isfinite(position.x) ||
            !std::isfinite(position.y) ||
            !std::isfinite(exit_position.x) ||
            !std::isfinite(exit_position.y)) {
            return;
        }

        if (std::floor(position.x) == std::floor(exit_position.x) &&
            std::floor(position.y) == std::floor(exit_position.y)) {
            won_ = true;
            }
    }

}
