#pragma once

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>
#include <vector>
#include <string>
#include <fstream>
#include "../Renderer/VulkanContext.hpp"
#include "../Renderer/SwapChain.hpp"
#include "../Scene/Vertex.hpp"

class Pipeline {
public:
    vk::raii::DescriptorSetLayout descriptorSetLayout = nullptr;
    vk::raii::PipelineLayout      pipelineLayout = nullptr;
    vk::raii::Pipeline            graphicsPipeline = nullptr;
    vk::raii::Pipeline wireframePipeline = nullptr;

    void createDescriptorSetLayout(VulkanContext& vkContext);
    void createGraphicsPipeline(VulkanContext& vkContext, SwapChain& appSwapChain);
};
