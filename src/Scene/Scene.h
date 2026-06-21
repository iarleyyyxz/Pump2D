// Scene.h
#pragma once
#include <vector>
#include <memory>

#include "Comp/Sprite.h"

namespace Renderer {

class Scene {
public:
    Sprite& AddSprite(std::shared_ptr<Texture> texture);
    void Draw();
    std::vector<Sprite>& GetSprites();

private:
    std::vector<Sprite> sprites;
};

}