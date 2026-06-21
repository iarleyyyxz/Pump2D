#include <glad/glad.h>

namespace Renderer {

class Framebuffer {

public:

    Framebuffer(int width, int height);

    ~Framebuffer();

    void Bind();

    void Unbind(int w, int h);

    void Resize(int width, int height);

    unsigned int GetColorAttachment() const
    {
        return colorTexture;
    }

    int GetWidth() const { return width; }
    int GetHeight() const { return height; }

private:

    unsigned int FBO;

    unsigned int colorTexture;

    unsigned int RBO;

    int width;

    int height;

};

}