// Window.cpp
#include "Window.h"
#include <glad/glad.h>
#include <iostream>

Window::Window(int width, int height, const char* title) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return;
    }

    glViewport(0, 0, width, height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glfwSetWindowUserPointer(window, this);
    glfwSetDropCallback(window, DropCallbackThunk);
}

Window::~Window() {
    glfwDestroyWindow(window);
    glfwTerminate();
}

bool Window::ShouldClose() const { return glfwWindowShouldClose(window); }
void Window::PollEvents() const  { glfwPollEvents(); }
void Window::SwapBuffers() const { glfwSwapBuffers(window); }

void Window::SetDropCallback(std::function<void(const std::vector<std::string>&)> callback) {
    dropCallback = std::move(callback);
}

void Window::DropCallbackThunk(GLFWwindow* win, int count, const char** paths) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win));
    if (!self || !self->dropCallback) return;

    std::vector<std::string> pathList(paths, paths + count);
    self->dropCallback(pathList);
}