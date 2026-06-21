// Window.h
#pragma once
#include <GLFW/glfw3.h>
#include <functional>
#include <string>
#include <vector>

class Window {
public:
    Window(int width, int height, const char* title);
    ~Window();

    bool ShouldClose() const;
    void PollEvents() const;
    void SwapBuffers() const;

    GLFWwindow* GetHandle() const { return window; }

    void SetDropCallback(std::function<void(const std::vector<std::string>&)> callback);

private:
    GLFWwindow* window;
    std::function<void(const std::vector<std::string>&)> dropCallback;

    static void DropCallbackThunk(GLFWwindow* win, int count, const char** paths);
};