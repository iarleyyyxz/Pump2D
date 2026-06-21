#include "Sprite.h"

namespace Renderer {

Sprite::Sprite(std::shared_ptr<Texture> texture)
    : texture(texture) {
    // tamanho padrão = tamanho real da imagem em pixels
    size = glm::vec2((float)texture->GetWidth(), (float)texture->GetHeight());
}

}