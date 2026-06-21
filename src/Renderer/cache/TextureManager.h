// TextureManager.h
#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include "Renderer/Texture.h"

namespace Renderer {

class TextureManager {
public:
    static TextureManager& Get();

    std::shared_ptr<Texture> Load(const std::string& path);
    void Unload(const std::string& path);

    const std::unordered_map<std::string, std::shared_ptr<Texture>>& GetLoaded() const {
        return cache;
    }

private:
    TextureManager() = default;
    std::unordered_map<std::string, std::shared_ptr<Texture>> cache;
};

}