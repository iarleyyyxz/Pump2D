#pragma once
#include <iostream>

#include <glad/glad.h>

namespace Renderer {

    class Texture {
    public:
        Texture(const char* path);
        ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        Texture(Texture&& other) noexcept;
        Texture& operator=(Texture&& other) noexcept;

        void Bind(unsigned int slot = 0) const;
        void Unbind() const;

        unsigned int GetID() const { return id; }
        int GetWidth() const { return width; }
        int GetHeight() const { return height; }

    private:
        unsigned int id;

        int width, height;
    };

}