// AssetBrowserPanel.h
#pragma once
#include "Scene/Scene.h"

class AssetBrowserPanel {
public:
    AssetBrowserPanel(Renderer::Scene& scene);
    void OnImGuiRender();

private:
    Renderer::Scene& scene;
};