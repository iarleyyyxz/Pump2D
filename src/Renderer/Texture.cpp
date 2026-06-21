#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "Texture.h"

namespace Renderer {

Texture::Texture(const char* path) {
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_REPEAT
    );

    glTexParameteri(GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_REPEAT
    );

    glTexParameteri(GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_NEAREST
    );

    glTexParameteri( GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_NEAREST
    );

    int channels;
    
    unsigned char* data = stbi_load(

        path,

        &width,

        &height,

        &channels,

        STBI_rgb_alpha

        );

    glTexImage2D(

    GL_TEXTURE_2D,

    0,

    GL_RGBA8,

    width,

    height,

    0,

    GL_RGBA,

    GL_UNSIGNED_BYTE,

    data

    );

    glGenerateMipmap(GL_TEXTURE_2D);
    

    stbi_image_free(data);

    glBindTexture(GL_TEXTURE_2D, 0);
}

Texture::~Texture() {
    glDeleteTextures(1, &id);}

Texture::Texture(Texture&& other) noexcept
    : id(other.id), width(other.width), height(other.height) {
    other.id = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept {
    if (this != &other) {
        glDeleteTextures(1, &id);
        id = other.id; width = other.width; height = other.height;
        other.id = 0;
    }
    return *this;
}


void Texture::Bind(unsigned int slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, id);
}

void Texture::Unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}

}