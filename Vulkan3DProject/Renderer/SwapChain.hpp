#pragma once
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include "../Platform/Window.hpp"
#include "../Renderer/VulkanContext.hpp"

#include <vulkan/vulkan_raii.hpp>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>


class SwapChain {

public:
    
    uint32_t queueIndex = ~0;

    vk::raii::SwapchainKHR swapChain = nullptr;
    std::vector<vk::Image> swapChainImages;
    vk::SurfaceFormatKHR   swapChainSurfaceFormat;
    vk::Extent2D           swapChainExtent;

	std::vector<vk::raii::ImageView> swapChainImageViews;

    vk::raii::Image        depthImage = nullptr;
    vk::raii::DeviceMemory depthImageMemory = nullptr;
    vk::raii::ImageView    depthImageView = nullptr;

    void cleanupSwapChain();

    void createSwapChain(Window& appWindow, VulkanContext& vkContext);

    void recreateSwapChain(Window& appWindow, VulkanContext& vkContext);

    void createImageViews(VulkanContext& vkContext);

    void createDepthResources(VulkanContext& vkContext);

    vk::Format findDepthFormat(VulkanContext& vkContext);

    vk::raii::ImageView createImageView(vk::Image image, vk::Format format, vk::ImageAspectFlags aspectFlags, VulkanContext& vkContext);

};