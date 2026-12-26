#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vulkan/vulkan_raii.hpp>

#include <cstdint>
#include <string>
#include <stdexcept>

struct GlfwGuard {
    GlfwGuard() {
        if (!glfwInit()) {
            throw std::runtime_error("failed to initialize GLFW!");
        }
    }
    ~GlfwGuard() {
        glfwTerminate();
    }
};

class Window {

	static constexpr uint32_t WIDTH = 1400;
	static constexpr uint32_t HEIGHT = 800;

public:

    GlfwGuard glfwGuard;
    GLFWwindow* window = nullptr;

    uint32_t frameIndex = 0;

	void initWindow();
	void cleanup();

};