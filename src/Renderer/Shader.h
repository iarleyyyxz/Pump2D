#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <string>

#include <glm/glm.hpp>

#define ENGINE_DEBUG
#include "Pump2D.h"

namespace Renderer {

class Shader {
public:
    Shader(const char* vertexPath, const char* fragmentPath);
    ~Shader();

    void Use() const;
    void SetInt(const std::string& name, int value) const;
    void SetMat4(const std::string& name, const glm::mat4& mat) const;

private:
    unsigned int id;

    std::string ReadFile(const char* path);
    unsigned int Compile(unsigned int type, const std::string& source);
};

}
#endif