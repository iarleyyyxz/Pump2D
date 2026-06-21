// Renderer2D.cpp
#include "Renderer2D.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

namespace Renderer {

Renderer2D& Renderer2D::Get() {
    static Renderer2D instance;
    return instance;
}

void Renderer2D::Init(int screenWidth, int screenHeight) {
    SetupQuad();
    shader = std::make_unique<Shader>("shaders/sprite.vert", "shaders/sprite.frag");
    Resize(screenWidth, screenHeight);
}

void Renderer2D::Resize(int screenWidth, int screenHeight) {
    // origem (0,0) no canto superior esquerdo, y cresce pra baixo — igual coordenadas de tela
    projection = glm::ortho(0.0f, (float)screenWidth, (float)screenHeight, 0.0f, -1.0f, 1.0f);
}

void Renderer2D::SetupQuad() {
    float vertices[] = {

    // pos      // uv

    0.f, 0.f,   0.f, 0.f,

    1.f, 0.f,   1.f, 0.f,

    1.f, 1.f,   1.f, 1.f,

    0.f, 0.f,   0.f, 0.f,

    1.f, 1.f,   1.f, 1.f,

    0.f, 1.f,   0.f, 1.f

    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Renderer2D::DrawSprite(const Sprite& sprite) {
    shader->Use();

    glm::vec2 pos  = sprite.GetPosition();
    glm::vec2 size = sprite.GetSize();

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(pos, 0.0f));
    model = glm::translate(model, glm::vec3(0.5f * size.x, 0.5f * size.y, 0.0f));
    model = glm::rotate(model, glm::radians(sprite.GetRotation()), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::translate(model, glm::vec3(-0.5f * size.x, -0.5f * size.y, 0.0f));
    model = glm::scale(model, glm::vec3(size, 1.0f));

    shader->SetMat4("model", model);
    shader->SetMat4("projection", projection);
    shader->SetInt("image", 0);

    sprite.GetTexture()->Bind(0);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

}