// AssetBrowserPanel.cpp
#include "AssetBrowserPanel.h"
#include "Renderer/cache/TextureManager.h"
#include <imgui.h>
#include <tinyfiledialogs.h>

AssetBrowserPanel::AssetBrowserPanel(Renderer::Scene& scene) : scene(scene) {}

void AssetBrowserPanel::OnImGuiRender() {
    ImGui::Begin("Assets");

    if (ImGui::Button("Importar Textura")) {
        const char* filters[] = { "*.png", "*.jpg", "*.jpeg", "*.bmp" };
        const char* path = tinyfd_openFileDialog("Selecionar textura", "", 4, filters, "Imagens", 0);
        if (path) Renderer::TextureManager::Get().Load(path);
    }

    ImGui::Separator();
    ImGui::TextDisabled("Arraste uma miniatura pra dentro da Scene");
    ImGui::Spacing();

    float thumb = 64.0f;
    float panelWidth = ImGui::GetContentRegionAvail().x;
    int columns = std::max(1, (int)(panelWidth / (thumb + 16.0f)));
    int i = 0;

    for (auto& [path, texture] : Renderer::TextureManager::Get().GetLoaded()) {
        ImGui::PushID(path.c_str());

        ImTextureID texID = (ImTextureID)(intptr_t)texture->GetID();
        ImGui::ImageButton("##thumb", texID, ImVec2(thumb, thumb));

        if (ImGui::BeginDragDropSource()) {
            ImGui::SetDragDropPayload("TEXTURE_PATH", path.c_str(), path.size() + 1);
            ImGui::Image(texID, ImVec2(48, 48));
            ImGui::EndDragDropSource();
        }

        if ((++i % columns) != 0) ImGui::SameLine();
        ImGui::PopID();
    }

    ImGui::End();
}