// ImGuiLayer.h
#pragma once
#include <GLFW/glfw3.h>

class ImGuiLayer {
public:
    void Init(GLFWwindow* window);
    void Shutdown();
    void Begin();
    void End();
};