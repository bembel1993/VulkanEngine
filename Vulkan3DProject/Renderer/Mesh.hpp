#pragma once

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>
#include <vector>
#include <string>
#include <cstdint>
#include <unordered_map>
#include "../Renderer/VulkanContext.hpp"
#include "../Scene/Vertex.hpp"
#include "SwapChain.hpp"
#include "Texture.hpp"
#include <filesystem>

struct SubMesh {
    uint32_t indexOffset = 0;
    uint32_t indexCount = 0;
    int      materialId = 0;
};

class Mesh {
public:
    std::vector<Vertex>   vertices;
    std::vector<uint32_t> indices;

    std::vector<SubMesh>  subMeshes;
    std::vector<Texture>  textures;

    vk::raii::Buffer       vertexBuffer = nullptr;
    vk::raii::DeviceMemory vertexBufferMemory = nullptr;
    vk::raii::Buffer       indexBuffer = nullptr;
    vk::raii::DeviceMemory indexBufferMemory = nullptr;

    //void loadModel(const std::string& modelPath);
    void loadModel(const std::string& modelPath, const std::string& mtlDir, const std::string& texturesDir, VulkanContext& vkContext, SwapChain& appSwapChain);
    void createVertexBuffer(VulkanContext& vkContext);
    void createIndexBuffer(VulkanContext& vkContext);
};
