// Scene.cpp
#include "Scene.h"
#include "Renderer/Renderer2D.h"

namespace Renderer {

Sprite& Scene::AddSprite(std::shared_ptr<Texture> texture) {
    sprites.emplace_back(texture);
    return sprites.back();
}

std::vector<Sprite>& Scene::GetSprites() {
    return sprites;
}

void Scene::Draw() {
    for (auto& sprite : sprites)
        Renderer2D::Get().DrawSprite(sprite);
}

}