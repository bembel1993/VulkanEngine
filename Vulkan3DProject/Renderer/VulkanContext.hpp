#pragma once

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include "../Platform/Window.hpp"

#include <vulkan/vulkan_raii.hpp>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <stdexcept>


class VulkanContext {

public:
    vk::raii::Context m_context; // RAII free memory automaticly 
    vk::raii::Instance instance = nullptr;

    uint32_t queueIndex = ~0;

    vk::raii::SurfaceKHR surface = nullptr;

    vk::raii::PhysicalDevice physicalDevice = nullptr;
    vk::raii::Device device = nullptr;
    vk::raii::Queue queue = nullptr;

    vk::raii::CommandPool commandPool = nullptr;

    uint32_t findMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties);

    std::pair<vk::raii::Image, vk::raii::DeviceMemory> createImage(
        uint32_t width, uint32_t height, vk::Format format, vk::ImageTiling tiling, vk::ImageUsageFlags usage, vk::MemoryPropertyFlags properties);


    void initVulkan(Window& appWindow);
    void createInstance();
    void createSurface(Window& appWindow);
    void pickPhysicalDevice();
    void createLogicalDevice();
    void createCommandPool();
    void createCommandBuffer();

    std::pair<vk::raii::Buffer, vk::raii::DeviceMemory> createBuffer(
        vk::DeviceSize size,
        vk::BufferUsageFlags usage,
        vk::MemoryPropertyFlags properties);

    void copyBuffer(vk::raii::Buffer& srcBuffer, 
        vk::raii::Buffer& dstBuffer, 
        vk::DeviceSize size);

    vk::raii::CommandBuffer beginSingleTimeCommands();
    void endSingleTimeCommands(vk::raii::CommandBuffer& commandBuffer);

    
};