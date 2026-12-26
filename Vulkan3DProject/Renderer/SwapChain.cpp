
#include "SwapChain.hpp"


static uint32_t chooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const& surfaceCapabilities) {
    auto minImageCount = std::max(3u, surfaceCapabilities.minImageCount);
    if ((0 < surfaceCapabilities.maxImageCount) && (surfaceCapabilities.maxImageCount < minImageCount)) {
        minImageCount = surfaceCapabilities.maxImageCount;
    }
    return minImageCount;
}

static vk::SurfaceFormatKHR chooseSwapSurfaceFormat(std::vector<vk::SurfaceFormatKHR> const& availableFormats) {
    for (const auto& availableFormat : availableFormats) {
        if (availableFormat.format == vk::Format::eB8G8R8A8Srgb &&
            availableFormat.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear) {
            return availableFormat;
        }
    }
    return availableFormats[0];
}

static vk::PresentModeKHR chooseSwapPresentMode(const std::vector<vk::PresentModeKHR>& availablePresentModes) {
    for (const auto& availablePresentMode : availablePresentModes) {
        if (availablePresentMode == vk::PresentModeKHR::eMailbox) {
            return availablePresentMode;
        }
    }
    return vk::PresentModeKHR::eFifo;
}

vk::Extent2D chooseSwapExtent(const vk::SurfaceCapabilitiesKHR& capabilities, Window& appWindow) {
    if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
        return capabilities.currentExtent;
    }
    int width, height;
    glfwGetFramebufferSize(appWindow.window, &width, &height);

    return {
        std::clamp<uint32_t>(width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width),
        std::clamp<uint32_t>(height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height)
    };
}


void SwapChain::cleanupSwapChain() {
    swapChainImageViews.clear();
    swapChain = nullptr;
}

//--------------------SWAP CHAIN IS SYNHRONIZATION AND BUFFERIZATION OF FRAME WITH MONITOR
void SwapChain::createSwapChain(Window& appWindow, VulkanContext& vkContext) {
    vk::SurfaceCapabilitiesKHR surfaceCapabilities = vkContext.physicalDevice.getSurfaceCapabilitiesKHR(*vkContext.surface);
    swapChainExtent = chooseSwapExtent(surfaceCapabilities, appWindow);
    uint32_t minImageCount = chooseSwapMinImageCount(surfaceCapabilities);

    std::vector<vk::SurfaceFormatKHR> availableFormats = vkContext.physicalDevice.getSurfaceFormatsKHR(*vkContext.surface);
    swapChainSurfaceFormat = chooseSwapSurfaceFormat(availableFormats);

    vk::SwapchainCreateInfoKHR swapChainCreateInfo{
        .surface = *vkContext.surface,
        .minImageCount = chooseSwapMinImageCount(surfaceCapabilities),
        .imageFormat = swapChainSurfaceFormat.format,
        .imageColorSpace = swapChainSurfaceFormat.colorSpace,
        .imageExtent = swapChainExtent,
        .imageArrayLayers = 1,
        .imageUsage = vk::ImageUsageFlagBits::eColorAttachment,
        .imageSharingMode = vk::SharingMode::eExclusive,
        .preTransform = surfaceCapabilities.currentTransform,
        .compositeAlpha = vk::CompositeAlphaFlagBitsKHR::eOpaque,
        .presentMode = chooseSwapPresentMode(vkContext.physicalDevice.getSurfacePresentModesKHR(*vkContext.surface)),
        .clipped = true
    };

    // First create Swapchain
    swapChain = vk::raii::SwapchainKHR(vkContext.device, swapChainCreateInfo);
    // After that get from it image
    swapChainImages = swapChain.getImages();
}


//-----------SWAP CHAIN RECREATION
//void SwapChain::cleanupSwapChain()
//{
//    swapChainImageViews.clear();
//    swapChain = nullptr;
//}

void SwapChain::recreateSwapChain(Window& appWindow, VulkanContext& vkContext)
{
    int width = 0, height = 0;
    glfwGetFramebufferSize(appWindow.window, &width, &height);
    while (width == 0 || height == 0)
    {
        glfwGetFramebufferSize(appWindow.window, &width, &height);
        glfwWaitEvents();
    }

    vkContext.device.waitIdle();

    cleanupSwapChain();
    createSwapChain(appWindow, vkContext);
    createImageViews(vkContext);
    createDepthResources(vkContext);
}

//--------------IMAGE VIEWS
vk::raii::ImageView SwapChain::createImageView(
    vk::Image image,
    vk::Format format,
    vk::ImageAspectFlags aspectFlags,
    VulkanContext& vkContext)
{
    vk::ImageViewCreateInfo viewInfo{
        .image = image,
        .viewType = vk::ImageViewType::e2D,
        .format = format,
        .subresourceRange = {
            .aspectMask = aspectFlags,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = 1
        }
    };

    return vk::raii::ImageView(vkContext.device, viewInfo);
}

void SwapChain::createImageViews(VulkanContext& vkContext)
{
    assert(swapChainImageViews.empty());

    swapChainImageViews.reserve(swapChainImages.size());
    for (auto& image : swapChainImages)
    {
        swapChainImageViews.emplace_back(createImageView(image, swapChainSurfaceFormat.format, vk::ImageAspectFlagBits::eColor, vkContext));

    }
}

//static uint32_t chooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const& surfaceCapabilities) {
//    auto minImageCount = std::max(3u, surfaceCapabilities.minImageCount);
//    if ((0 < surfaceCapabilities.maxImageCount) && (surfaceCapabilities.maxImageCount < minImageCount)) {
//        minImageCount = surfaceCapabilities.maxImageCount;
//    }
//    return minImageCount;
//}

//static vk::SurfaceFormatKHR chooseSwapSurfaceFormat(std::vector<vk::SurfaceFormatKHR> const& availableFormats) {
//    for (const auto& availableFormat : availableFormats) {
//        if (availableFormat.format == vk::Format::eB8G8R8A8Srgb &&
//            availableFormat.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear) {
//            return availableFormat;
//        }
//    }
//    return availableFormats[0];
//}
//
//static vk::PresentModeKHR chooseSwapPresentMode(const std::vector<vk::PresentModeKHR>& availablePresentModes) {
//    for (const auto& availablePresentMode : availablePresentModes) {
//        if (availablePresentMode == vk::PresentModeKHR::eMailbox) {
//            return availablePresentMode;
//        }
//    }
//    return vk::PresentModeKHR::eFifo;
//}


//--------------DEPTH BUFFERING
vk::Format findSupportedFormat(VulkanContext& vkContext, const std::vector<vk::Format>& candidates,
    vk::ImageTiling tiling,
    vk::FormatFeatureFlags features)
{
    for (const auto format : candidates) {
        vk::FormatProperties props = vkContext.physicalDevice.getFormatProperties(format);

        if (((tiling == vk::ImageTiling::eLinear) && ((props.linearTilingFeatures & features) == features)) ||
            ((tiling == vk::ImageTiling::eOptimal) && ((props.optimalTilingFeatures & features) == features)))
        {
            return format;
        }
    }

    throw std::runtime_error("failed to find supported format!");

}

vk::Format SwapChain::findDepthFormat(VulkanContext& vkContext)
{
    return findSupportedFormat(
        vkContext, {
        vk::Format::eD32Sfloat,
        vk::Format::eD32SfloatS8Uint,
        vk::Format::eD24UnormS8Uint },
        vk::ImageTiling::eOptimal,
        vk::FormatFeatureFlagBits::eDepthStencilAttachment);
}

void SwapChain::createDepthResources(VulkanContext& vkContext)
{
    vk::Format depthFormat = findDepthFormat(vkContext);
    std::tie(depthImage, depthImageMemory) = vkContext.createImage(
        swapChainExtent.width, swapChainExtent.height, depthFormat,
        vk::ImageTiling::eOptimal, vk::ImageUsageFlagBits::eDepthStencilAttachment,
        vk::MemoryPropertyFlagBits::eDeviceLocal);

    depthImageView = createImageView(*depthImage, depthFormat,
        vk::ImageAspectFlagBits::eDepth, vkContext);


}