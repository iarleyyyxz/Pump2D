// Application.h
#pragma once
#include "Window.h"
#include "Ui/ImGuiLayer.h"
#include "Scene/Scene.h"
#include "Ui/ScenePanel.h"
#include "Ui/AssetBrowserPanel.h"

class Application {
public:
    Application(int width, int height, const char* title);
    ~Application();

    void Run();

private:
    Window window;
    ImGuiLayer imguiLayer;
    Renderer::Scene scene;
    ScenePanel scenePanel;
    AssetBrowserPanel assetBrowserPanel;

    void OnFileDropped(const std::vector<std::string>& paths);
    void RenderDockspace();
};