#include "ScenePanel.h"

#include <imgui.h>
#include <Renderer/Renderer2D.h>
#include <Renderer/cache/TextureManager.h>

ScenePanel::ScenePanel(Renderer::Scene& scene) : scene(scene), framebuffer(1280, 720)
{

}

void ScenePanel::OnImGuiRender()
{
    ImGui::Begin("Scene");

    ImVec2 size = ImGui::GetContentRegionAvail();

    if(size.x > 0 && size.y > 0)
    {
        if(viewportWidth  != (int)size.x || viewportHeight != (int)size.y)
        {
            viewportWidth = (int)size.x;

            viewportHeight = (int)size.y;

            framebuffer.Resize(viewportWidth, viewportHeight);

            Renderer::Renderer2D::Get()

            .Resize(viewportWidth,viewportHeight);
        }
    }

    framebuffer.Bind();

    glClearColor(0.15f,0.15f,0.15f,1.0f);

    glClear(GL_COLOR_BUFFER_BIT);

    scene.Draw();

    framebuffer.Unbind(viewportWidth,viewportHeight);

    ImGui::Image((ImTextureID)(uintptr_t)framebuffer.GetColorAttachment(),
                ImVec2(viewportWidth,viewportHeight), ImVec2(0,1), ImVec2(1,0)
            );

            if (ImGui::BeginDragDropTarget()) {
    if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("TEXTURE_PATH")) {
        std::string path((const char*)payload->Data);
        auto texture = Renderer::TextureManager::Get().Load(path);
        scene.AddSprite(texture);
    }
    ImGui::EndDragDropTarget();
}

    ImGui::End();
}