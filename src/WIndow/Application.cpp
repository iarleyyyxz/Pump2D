// Application.cpp
#include "Application.h"
#include "Renderer/Renderer2D.h"
#include "Renderer/cache/TextureManager.h"
#include <imgui.h>

Application::Application(int width, int height, const char* title)
    : window(width, height, title), scene(), scenePanel(scene), assetBrowserPanel(scene)
{
    imguiLayer.Init(window.GetHandle());
    Renderer::Renderer2D::Get().Init(width, height);

    window.SetDropCallback([this](const std::vector<std::string>& paths) {
        OnFileDropped(paths);
    });
}

Application::~Application() {
    imguiLayer.Shutdown();
}

void Application::OnFileDropped(const std::vector<std::string>& paths) {
    for (auto& path : paths) {
        auto texture = Renderer::TextureManager::Get().Load(path);
        if (texture) scene.AddSprite(texture);
    }
}

void Application::RenderDockspace() {
    ImGuiWindowFlags flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking
        | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize
        | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

    ImGui::Begin("DockSpaceRoot", nullptr, flags);
    ImGui::PopStyleVar(3);

    ImGui::DockSpace(ImGui::GetID("MainDockSpace"), ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);
    ImGui::End();
}

void Application::Run() {
    while (!window.ShouldClose()) {
        window.PollEvents();

        imguiLayer.Begin();
        RenderDockspace();

        scenePanel.OnImGuiRender();
        assetBrowserPanel.OnImGuiRender();

        imguiLayer.End();
        window.SwapBuffers();
    }
}