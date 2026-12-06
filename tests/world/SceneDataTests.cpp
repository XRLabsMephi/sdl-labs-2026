#include "world/SceneData.hpp"
#include <cassert>
#include <iostream>

int main() {
    SceneData scene;

    assert(scene.size() == 0);

    Sprite s1;
    s1.position = {2.0, 3.0};
    s1.textureId = 1;

    Sprite s2;
    s2.position = {5.0, 6.0};
    s2.textureId = 2;

    scene.addSprite(s1);
    scene.addSprite(s2);

    assert(scene.size() == 2);
    assert(scene.getSprites()[0].textureId == 1);
    assert(scene.getSprites()[1].textureId == 2);
    assert(scene.getSprites()[0].position.x == 2.0);

    scene.clear();
    assert(scene.size() == 0);

    std::cout << "SceneData tests passed!\n";

    return 0;
}