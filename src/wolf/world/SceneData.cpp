
#include "world/SceneData.hpp"

void SceneData::addSprite(const Sprite& sprite)
{
    sprites.push_back(sprite);
}

const std::vector<Sprite>& SceneData::getSprites() const
{
    return sprites;
}

std::vector<Sprite>& SceneData::getSprites()
{
    return sprites;
}

void SceneData::clear()
{
    sprites.clear();
}

std::size_t SceneData::size() const
{
    return sprites.size();
}

void SceneData::initialize() {
    clear();

    // --ВСТАВИТЬ РЕАЛЬНЫЕ ДАННЫЕ ДЛЯ СПРАЙТОВ--
    addSprite(Sprite({3.5, 3.5}, 10));
    addSprite(Sprite({6.5, 4.5}, 11, 0.8));
}
