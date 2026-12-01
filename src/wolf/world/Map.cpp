#include <wolf/world/Map.hpp>

#include <fstream>
#include <string>

namespace wolf
{
bool Map::load(const std::string& path)
{
    std::ifstream file(path);

    if (!file)
    {
        return false;
    }

    std::vector<std::vector<int>> cells;
    std::string line;
    int expectedWidth = -1;

    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (line.empty())
        {
            continue;
        }

        std::vector<int> row;
        row.reserve(line.size());

        for (char c : line)
        {
            if (c < '0' || c > '9')
            {
                return false;
            }

            row.push_back(c - '0');
        }

        if (expectedWidth < 0)
        {
            expectedWidth = static_cast<int>(row.size());
        }

        if (static_cast<int>(row.size()) != expectedWidth)
        {
            return false;
        }

        cells.push_back(std::move(row));
    }

    if (cells.empty() || expectedWidth <= 0)
    {
        return false;
    }

    cells_ = std::move(cells);
    return true;
}

int Map::width() const
{
    return cells_.empty() ? 0 : static_cast<int>(cells_.front().size());
}

int Map::height() const
{
    return static_cast<int>(cells_.size());
}

bool Map::inside(int x, int y) const
{
    return x >= 0 && y >= 0 && x < width() && y < height();
}

int Map::cell(int x, int y) const
{
    if (!inside(x, y))
    {
        return 1;
    }

    return cells_[y][x];
}

bool Map::isWall(int x, int y) const
{
    return cell(x, y) != 0;
}
}
