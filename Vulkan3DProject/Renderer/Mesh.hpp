#pragma once

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>
#include <vector>
#include <string>
#include <cstdint>
#include "../Renderer/VulkanContext.hpp"
#include "../Scene/Vertex.hpp"

class Mesh {
public:
    std::vector<Vertex>   vertices;
    std::vector<uint32_t> indices;

    vk::raii::Buffer       vertexBuffer = nullptr;
    vk::raii::DeviceMemory vertexBufferMemory = nullptr;
    vk::raii::Buffer       indexBuffer = nullptr;
    vk::raii::DeviceMemory indexBufferMemory = nullptr;

    void loadModel(const std::string& modelPath);
    void createVertexBuffer(VulkanContext& vkContext);
    void createIndexBuffer(VulkanContext& vkContext);
};
