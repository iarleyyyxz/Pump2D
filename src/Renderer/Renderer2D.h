// Renderer2D.h
#pragma once
#include <glm/glm.hpp>
#include <memory>
#include "Shader.h"
#include "Comp/Sprite.h"

namespace Renderer {

class Renderer2D {
public:
    static Renderer2D& Get();

    void Init(int screenWidth, int screenHeight);
    void Resize(int screenWidth, int screenHeight);
    void DrawSprite(const Sprite& sprite);

private:
    Renderer2D() = default;

    unsigned int VAO = 0, VBO = 0;
    std::unique_ptr<Shader> shader;
    glm::mat4 projection{1.0f};

    void SetupQuad();
};

}