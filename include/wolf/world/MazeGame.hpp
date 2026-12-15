#pragma once

#include <vector>

#include "wolf/core/Vec2.hpp"
#include "wolf/sprite/Sprite.hpp"

namespace wolf {

    class MazeGame {
    public:
        explicit MazeGame(std::vector<Sprite> keys);

        void collect_keys(Vec2 position);
        void reset();

        const std::vector<Sprite>& get_keys() const {
            return keys_;
        }

        int get_collected_keys() const {
            return collected_keys_;
        }

        int get_total_keys() const {
            return static_cast<int>(initial_keys_.size());
        }

        bool all_keys_collected() const {
            return collected_keys_ == get_total_keys();
        }

        void check_exit(Vec2 position, Vec2 exit_position);

        bool has_won() const {
            return won_;
        }

    private:
        std::vector<Sprite> initial_keys_;
        std::vector<Sprite> keys_;
        int collected_keys_ = 0;
        bool won_ = false;
    };

}
