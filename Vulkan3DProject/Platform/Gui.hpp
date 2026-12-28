#pragma once

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_vulkan.h>
#include "../Platform/Window.hpp"
#include "../Renderer/VulkanContext.hpp"
#include "../Renderer/SwapChain.hpp"
#include "../Scene/CameraSec.hpp"
#include <string>

class Gui {
public:
    vk::raii::DescriptorPool imguiPool = nullptr;

    // Параметры для управления сценой из окна ImGui
    float clearColor[3] = { 0.05f, 0.07f, 0.10f };
    float modelScale = 0.01f;
    float modelRotationY = 0.0f;
    bool  wireframeMode = false;
    bool  openModelReq = false;
    std::string currentModelName = "sponza.obj";

    void init(Window& appWindow, VulkanContext& vkContext, SwapChain& appSwapChain);
    void newFrame(CameraSec& camera, size_t vertexCount, size_t indexCount, size_t textureCount);
    void render(vk::raii::CommandBuffer& commandBuffer);
    void cleanup();
};
