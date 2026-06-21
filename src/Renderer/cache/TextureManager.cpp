#include "TextureManager.h"
namespace Renderer {

TextureManager& TextureManager::Get() {
    static TextureManager instance;
    return instance;
}

std::shared_ptr<Texture> TextureManager::Load(const std::string& path) {
    if (auto it = cache.find(path); it != cache.end())
        return it->second; 

    auto texture = std::make_shared<Texture>(path.c_str());
    cache[path] = texture;
    std::cout << ("Texture loaded: " + path) << std::endl;
    return texture;
}

void TextureManager::Unload(const std::string& path) {
    cache.erase(path);
}

}