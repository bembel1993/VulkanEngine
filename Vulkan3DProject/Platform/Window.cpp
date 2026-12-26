
#include "Window.hpp"


void Window::initWindow() {
    glfwInit();

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan", nullptr, nullptr);
    if (!window) {
        throw std::runtime_error("failed to create GLFW window!");
    }
}

void Window::cleanup() {
    if (window) {
        glfwDestroyWindow(window);
    }
}