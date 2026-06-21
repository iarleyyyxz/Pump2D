#pragma once

#include "Renderer/Framebuffer.h"
#include "Scene/Scene.h"

class ScenePanel {

public:

    ScenePanel(Renderer::Scene& scene);

    void OnImGuiRender();

private:

    Renderer::Scene& scene;

    Renderer::Framebuffer framebuffer;

    int viewportWidth = 1280;

    int viewportHeight = 720;

};