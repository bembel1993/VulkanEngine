#pragma once

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>
#include <string>
#include "../Renderer/VulkanContext.hpp"
#include "../Renderer/SwapChain.hpp"

class Texture {
public:
    vk::raii::Image        textureImage = nullptr;
    vk::raii::DeviceMemory textureImageMemory = nullptr;
    vk::raii::ImageView    textureImageView = nullptr;
    vk::raii::Sampler      textureSampler = nullptr;

    void createTextureImage(VulkanContext& vkContext, const std::string& texturePath);
    void createTextureImageView(VulkanContext& vkContext, SwapChain& appSwapChain);
    void createTextureSampler(VulkanContext& vkContext);

    void transitionImageLayout(VulkanContext& vkContext, const vk::raii::Image& image, vk::ImageLayout oldLayout, vk::ImageLayout newLayout);
    void copyBufferToImage(VulkanContext& vkContext, const vk::raii::Buffer& buffer, vk::raii::Image& image, uint32_t width, uint32_t height);

    void createDefaultTexture(VulkanContext& vkContext, SwapChain& appSwapChain);
};
