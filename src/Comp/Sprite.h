#pragma once
#include <memory>
#include <glm/glm.hpp>
#include "Renderer/Texture.h"

namespace Renderer {

class Sprite {
public:
    Sprite(std::shared_ptr<Texture> texture);

    void SetPosition(const glm::vec2& pos) { position = pos; }
    void SetSize(const glm::vec2& sz)      { size = sz; }
    void SetRotation(float degrees)        { rotation = degrees; }

    const glm::vec2& GetPosition() const { return position; }
    const glm::vec2& GetSize() const     { return size; }
    float GetRotation() const            { return rotation; }

    std::shared_ptr<Texture> GetTexture() const { return texture; }

private:
    std::shared_ptr<Texture> texture;
    glm::vec2 position{0.0f, 0.0f};
    glm::vec2 size{100.0f, 100.0f};
    float rotation = 0.0f;
};

}