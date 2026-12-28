#pragma once

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>
#include <glm/glm.hpp>
#include <vector>
#include <cstdint>
#include <chrono>
#include <cstring>
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/gtc/matrix_transform.hpp>

#include "../Platform/Window.hpp"
#include "../Scene/CameraSec.hpp"
#include "VulkanContext.hpp"
#include "SwapChain.hpp"
#include "Pipeline.hpp"
#include "Texture.hpp"
#include "Mesh.hpp"
#include "../Platform/Gui.hpp"

constexpr int MAX_FRAMES_IN_FLIGHT = 2;

struct UniformBufferObject {
    alignas(16) glm::mat4 model;
    alignas(16) glm::mat4 view;
    alignas(16) glm::mat4 proj;
};

class Buffer {
public:
    std::vector<vk::raii::Buffer>       uniformBuffers;
    std::vector<vk::raii::DeviceMemory> uniformBuffersMemory;
    std::vector<void*>                  uniformBuffersMapped;

    vk::raii::DescriptorPool             descriptorPool = nullptr;
    //std::vector<vk::raii::DescriptorSet> descriptorSets;
    std::vector<std::vector<vk::raii::DescriptorSet>> descriptorSets;


    std::vector<vk::raii::CommandBuffer> commandBuffers;
    std::vector<vk::raii::Semaphore>     presentCompleteSemaphores;
    std::vector<vk::raii::Semaphore>     renderFinishedSemaphores;
    std::vector<vk::raii::Fence>         inFlightFences;
    uint32_t                             frameIndex = 0;

    void init(VulkanContext& vkContext, SwapChain& appSwapChain, Pipeline& appPipeline, Texture& appTexture);
    void drawFrame(Window& appWindow, VulkanContext& vkContext, SwapChain& appSwapChain, Pipeline& appPipeline, Mesh& appMesh, CameraSec& appCamera, Gui& appGui);

    void createUniformBuffers(VulkanContext& vkContext);
    void updateUniformBuffer(uint32_t currentImage, vk::Extent2D swapChainExtent, CameraSec& appCamera, const Gui& appGui);
    void createDescriptorPool(VulkanContext& vkContext, Mesh& appMesh);
    void createDescriptorSets(VulkanContext& vkContext, Pipeline& appPipeline, Mesh& appMesh);
    void createCommandBuffers(VulkanContext& vkContext);
    void createSyncObjects(VulkanContext& vkContext, SwapChain& appSwapChain);
    void recordCommandBuffer(uint32_t imageIndex, SwapChain& appSwapChain, Pipeline& appPipeline, Mesh& appMesh, Gui& appGui);
    void transition_image_layout(
        vk::Image image, vk::ImageLayout old_layout, vk::ImageLayout new_layout,
        vk::AccessFlags2 src_access_mask, vk::AccessFlags2 dst_access_mask,
        vk::PipelineStageFlags2 src_stage_mask, vk::PipelineStageFlags2 dst_stage_mask,
        vk::ImageAspectFlags image_aspect_flags);
};