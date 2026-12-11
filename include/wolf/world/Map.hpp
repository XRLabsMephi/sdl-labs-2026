#pragma once

#include <string>
#include <vector>

namespace wolf
{
class Map
{
public:
    bool load(const std::string& path);

    int width() const;
    int height() const;

    bool inside(int x, int y) const;
    int cell(int x, int y) const;
    bool isWall(int x, int y) const;

private:
    std::vector<std::vector<int>> cells_;
};
}
