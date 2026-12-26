#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS

#include "Platform/Window.hpp"
#include "Renderer/VulkanContext.hpp"
#include "Renderer/SwapChain.hpp"
#include "Renderer/Pipeline.hpp"
#include "Renderer/Texture.hpp"
#include "Renderer/Mesh.hpp"
#include "Renderer/Buffer.hpp"


#include <chrono>
#include <stdexcept>
#include <cassert>
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>


const std::string MODEL_PATH = std::string(MODELS_DIR) + "viking_room.obj";
const std::string TEXTURE_PATH = std::string(TEXTURES_DIR) + "viking_room.png";

class TriangleApplication {
    Window        appWindow;
    VulkanContext vkContext;
    SwapChain     appSwapChain;
    Pipeline      appPipeline;
    Texture       appTexture;
    Mesh          appMesh;
    Buffer        appBuffer;

public:
    void run() {
        appWindow.initWindow();
        initVulkan();
        mainLoop();
        cleanup();
    }

private:
    void initVulkan() {
        vkContext.initVulkan(appWindow);
        appSwapChain.createSwapChain(appWindow, vkContext);
        appSwapChain.createImageViews(vkContext);
        appPipeline.createDescriptorSetLayout(vkContext);
        appPipeline.createGraphicsPipeline(vkContext, appSwapChain);
        appSwapChain.createDepthResources(vkContext);
        appTexture.createTextureImage(vkContext, TEXTURE_PATH);
        appTexture.createTextureImageView(vkContext, appSwapChain);
        appTexture.createTextureSampler(vkContext);
        appMesh.loadModel(MODEL_PATH);
        appMesh.createVertexBuffer(vkContext);
        appMesh.createIndexBuffer(vkContext);

        appBuffer.createUniformBuffers(vkContext);
        appBuffer.createDescriptorPool(vkContext);
        appBuffer.createDescriptorSets(vkContext, appPipeline, appTexture);
        appBuffer.createCommandBuffers(vkContext);
        appBuffer.createSyncObjects(vkContext, appSwapChain);
    }

    void mainLoop() {
        while (!glfwWindowShouldClose(appWindow.window)) {
            glfwPollEvents();
            appBuffer.drawFrame(appWindow, vkContext, appSwapChain, appPipeline, appMesh);
        }
        vkContext.device.waitIdle();
    }

    void cleanup() {
        appSwapChain.cleanupSwapChain();
        appWindow.cleanup();
    }

};

int main() {
    TriangleApplication app;

    try {
        app.run();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
//#define NOMINMAX
//#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
//#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
//
//#if defined(__INTELLISENSE__) || !defined(USE_CPP20_MODULES)
//#include <vulkan/vulkan_raii.hpp>
//#else
//import vulkan_hpp;
//#endif
//
//#define GLM_ENABLE_EXPERIMENTAL
//#include <glm/gtx/hash.hpp>
//#define TINYOBJLOADER_IMPLEMENTATION
//#include <tiny_obj_loader.h>
//#define GLM_FORCE_DEPTH_ZERO_TO_ONE
//#define STB_IMAGE_IMPLEMENTATION
//#include <stb_image.h>
//#define GLM_FORCE_RADIANS
//#include <glm/glm.hpp>
//#include <glm/gtc/matrix_transform.hpp>
//#include <chrono>
//#include <array>
//#include <fstream>
//#include "Vulkan3DProject.h"
//#include <cassert>
//#define GLFW_INCLUDE_VULKAN
//#define VK_USE_PLATFORM_WIN32_KHR
//#include <GLFW/glfw3.h>
//#define GLFW_EXPOSE_NATIVE_WIN32
//#include <GLFW/glfw3native.h>
//#define GLM_FORCE_RADIANS
//#define GLM_FORCE_DEPTH_ZERO_TO_ONE
//#include <glm/vec4.hpp>
//#include <glm/mat4x4.hpp>
//#include <map>
//#include <iostream>
//#include <stdexcept>
//#include <cstdlib>
//#include <vector>
//#include <algorithm>
//#include <cstring>
//#include <cstdint> // Necessary for uint32_t
//#include <limits> // Necessary for std::numeric_limits
//
//
//struct UniformBufferObject
//{
//    glm::mat4 model;
//    glm::mat4 view;
//    glm::mat4 proj;
//};
////--------------VERTEX INPUT DESC
//struct Vertex
//{
//    glm::vec3 pos;
//    glm::vec3 color;
//    glm::vec2 texCoord;
//
//    static vk::VertexInputBindingDescription getBindingDescription()
//    {
//        return { 
//            .binding = 0, 
//            .stride = sizeof(Vertex), 
//            .inputRate = vk::VertexInputRate::eVertex };
//    }
//
//    static std::array<vk::VertexInputAttributeDescription, 3> getAttributeDescriptions() {
//        return {
//            vk::VertexInputAttributeDescription(0, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex, pos)),
//            vk::VertexInputAttributeDescription(1, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex, color)),
//            vk::VertexInputAttributeDescription(2, 0, vk::Format::eR32G32Sfloat, offsetof(Vertex, texCoord))
//        };
//    }
//
//    bool operator==(const Vertex& other) const
//    {
//        return pos == other.pos && color == other.color && texCoord == other.texCoord;
//    }
//};
//
//namespace std
//{
//    template<> struct hash<Vertex>
//    {
//        size_t operator()(Vertex const& vertex) const
//        {
//            return ((hash<glm::vec3>()(vertex.pos) ^ (hash<glm::vec3>()(vertex.color) << 1)) >> 1) ^ (hash<glm::vec2>()(vertex.texCoord) << 1);
//        }
//    };
//}
//
////-------------------------------------------------------------------
//struct GlfwGuard {
//    GlfwGuard() {
//        if (!glfwInit()) {
//            throw std::runtime_error("failed to initialize GLFW!");
//        }
//    }
//    ~GlfwGuard() {
//        glfwTerminate();
//    }
//};
//
//class TriangleApplication {
//    //const uint32_t WIDTH = 800;
//    //const uint32_t HEIGHT = 600;
//    static constexpr uint32_t WIDTH = 800;
//    static constexpr uint32_t HEIGHT = 600;
//
//public:
//    void run() {
//        initWindow();
//        initVulkan();
//        mainLoop();
//        cleanup();
//    }
//
//private:
//    GlfwGuard glfwGuard;
//    GLFWwindow *window = nullptr;
//
//    vk::raii::Context m_context; // RAII free memory automaticly 
//    vk::raii::Instance instance = nullptr;
//    vk::raii::SurfaceKHR surface = nullptr;
//
//    vk::raii::PhysicalDevice physicalDevice = nullptr;
//    vk::raii::Device device = nullptr;
//    vk::raii::Queue queue = nullptr;
//    uint32_t queueIndex = ~0;
//
//    vk::raii::SwapchainKHR swapChain = nullptr;
//    std::vector<vk::Image> swapChainImages;
//    vk::SurfaceFormatKHR   swapChainSurfaceFormat;
//    vk::Extent2D           swapChainExtent;
//
//    std::vector<vk::raii::ImageView> swapChainImageViews;
//
//    vk::raii::Pipeline graphicsPipeline = nullptr;
//
//    vk::raii::CommandPool commandPool = nullptr;
//    vk::raii::CommandBuffer commandBuffer = nullptr;
//
//    vk::raii::Buffer vertexBuffer = nullptr;
//    vk::raii::DeviceMemory vertexBufferMemory = nullptr;
//
//    vk::raii::Buffer       indexBuffer = nullptr;
//    vk::raii::DeviceMemory indexBufferMemory = nullptr;
//
//    vk::raii::DescriptorSetLayout descriptorSetLayout = nullptr;
//    vk::raii::PipelineLayout      pipelineLayout = nullptr;
//
//    std::vector<vk::raii::Buffer>       uniformBuffers;
//    std::vector<vk::raii::DeviceMemory> uniformBuffersMemory;
//    std::vector<void*>                 uniformBuffersMapped;
//
//    vk::raii::DescriptorPool descriptorPool = nullptr;
//    std::vector<vk::raii::DescriptorSet> descriptorSets;
//
//    vk::raii::Image        textureImage = nullptr;
//    vk::raii::DeviceMemory textureImageMemory = nullptr;
//
//    vk::raii::ImageView textureImageView = nullptr;
//    vk::raii::Sampler      textureSampler = nullptr;
//
//    vk::raii::Image        depthImage = nullptr;
//    vk::raii::DeviceMemory depthImageMemory = nullptr;
//    vk::raii::ImageView    depthImageView = nullptr;
//
//    const std::string MODEL_PATH = std::string(MODELS_DIR) + "viking_room.obj";
//    const std::string TEXTURE_PATH = std::string(TEXTURES_DIR) + "viking_room.png";
//
//
//    std::vector<Vertex>    vertices;
//    std::vector<uint32_t>  indices;
//
//
//    static constexpr int MAX_FRAMES_IN_FLIGHT = 2;
//    uint32_t frameIndex = 0;
////---------------DAISPLAY WINDOW
//    void initWindow() {
//        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
//        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
//
//        window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan", nullptr, nullptr);
//        if (!window) {
//            throw std::runtime_error("failed to create GLFW window!");
//        }
//    }
//
//    void initVulkan() {
//        createInstance();
//        createSurface();
//        pickPhysicalDevice();
//        createLogicalDevice();
//        createSwapChain();
//        createImageViews();
//        createDescriptorSetLayout();
//        createGraphicsPipeline();
//        createCommandPool();
//        createDepthResources();
//        createTextureImage();
//        createTextureImageView();
//        createTextureSampler();
//        loadModel();
//        createVertexBuffer();
//        createIndexBuffer();
//        createUniformBuffers();
//        createDescriptorPool();
//        createDescriptorSets();
//        createCommandBuffer();
//        createSyncObjects();
//    }
////-------------MAIN LOOP LET TO WINDOW WORK BEFORE IT IS CLOSED 
//    void mainLoop() {
//        while (!glfwWindowShouldClose(window)) {
//            glfwPollEvents();
//            drawFrame();
//        }
//
//        device.waitIdle();
//    }
////-------------CLEAR MEMORY BEFORE CLOSING THE APPLICATION
//    void cleanup() {
//        cleanupSwapChain();
//
//        if (window) {
//            glfwDestroyWindow(window);
//        }
//    }
////---------------CREATING an Instance is the connection between your application and the Vulkan library
//    void createInstance() {
//        constexpr vk::ApplicationInfo appInfo{
//            .pApplicationName = "Triangle",
//            .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
//            .pEngineName = "No Engine",
//            .engineVersion = VK_MAKE_VERSION(1, 0, 0),
//            .apiVersion = vk::ApiVersion14
//        };
//
//        uint32_t glfwExtensionCount = 0;
//        const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
//
//        std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);
//        extensions.push_back(vk::KHRPortabilityEnumerationExtensionName);
//
//        vk::InstanceCreateInfo createInfo{
//            .flags = vk::InstanceCreateFlagBits::eEnumeratePortabilityKHR,
//            .pApplicationInfo = &appInfo,
//            .enabledExtensionCount = static_cast<uint32_t>(extensions.size()),
//            .ppEnabledExtensionNames = extensions.data()
//        };
//
//        instance = vk::raii::Instance(m_context, createInfo);
//    }
//   
////----------------CHECKING DEVICE GPU COMPACIBILITY WITH VULKAN
//    void pickPhysicalDevice()
//    {
//        std::vector<vk::raii::PhysicalDevice> physicalDevices = instance.enumeratePhysicalDevices();
//        auto const devIter = std::ranges::find_if(physicalDevices, [&](auto const& physicalDevice) { 
//            return isDeviceSuitable(physicalDevice); 
//        });
//        if (devIter == physicalDevices.end())
//        {
//            throw std::runtime_error("failed to find a suitable GPU!");
//        }
//        physicalDevice = *devIter;
//    }
//
//    std::vector<const char*> requiredDeviceExtension = { vk::KHRSwapchainExtensionName };
//
//    bool isDeviceSuitable(vk::raii::PhysicalDevice const& physicalDevice)
//    {
//        // Check if the physicalDevice supports the Vulkan 1.3 API version
//        bool supportsVulkan1_3 = physicalDevice.getProperties().apiVersion >= vk::ApiVersion13;
//
//        // Check if any of the queue families support graphics operations
//        auto queueFamilies = physicalDevice.getQueueFamilyProperties();
//        bool supportsGraphics = std::ranges::any_of(queueFamilies, [](auto const& qfp) { return !!(qfp.queueFlags & vk::QueueFlagBits::eGraphics); });
//
//        // Check if all required physicalDevice extensions are available
//        auto availableDeviceExtensions = physicalDevice.enumerateDeviceExtensionProperties();
//        bool supportsAllRequiredExtensions =
//            std::ranges::all_of(requiredDeviceExtension,
//                [&availableDeviceExtensions](auto const& requiredDeviceExtension)
//                {
//                    return std::ranges::any_of(availableDeviceExtensions,
//                        [requiredDeviceExtension](auto const& availableDeviceExtension)
//                        { return strcmp(availableDeviceExtension.extensionName, requiredDeviceExtension) == 0; });
//                });
//
//        // Check if the physicalDevice supports the required features (shader draw parameters, dynamic rendering and extended dynamic state)
//        auto features = physicalDevice.template getFeatures2<vk::PhysicalDeviceFeatures2,
//            vk::PhysicalDeviceVulkan13Features,
//            vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>();
//        bool supportsRequiredFeatures = features.template get<vk::PhysicalDeviceFeatures2>().features.samplerAnisotropy &&
//            features.template get<vk::PhysicalDeviceVulkan13Features>().dynamicRendering &&
//            features.template get<vk::PhysicalDeviceVulkan13Features>().synchronization2 &&
//            features.template get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>().extendedDynamicState;
//
//        // Return true if the physicalDevice meets all the criteria
//        return supportsVulkan1_3 && supportsGraphics && supportsAllRequiredExtensions && supportsRequiredFeatures;
//    }
//
////------------------LOGICAL DEVICE AND QUEUES, LD set up to interface with physical device 
//    void createLogicalDevice() {
//        // find the index of the first queue family that supports graphics
//        std::vector<vk::QueueFamilyProperties> queueFamilyProperties = physicalDevice.getQueueFamilyProperties();
//
//        // get the first index into queueFamilyProperties which supports both graphics and present
//        queueIndex = ~0;
//        for (uint32_t qfpIndex = 0; qfpIndex < queueFamilyProperties.size(); qfpIndex++)
//        {
//            if ((queueFamilyProperties[qfpIndex].queueFlags & vk::QueueFlagBits::eGraphics) &&
//                physicalDevice.getSurfaceSupportKHR(qfpIndex, *surface))
//            {
//                // found a queue family that supports both graphics and present
//                queueIndex = qfpIndex;
//                break;
//            }
//        }
//        if (queueIndex == ~0)
//        {
//            throw std::runtime_error("Could not find a queue for graphics and present -> terminating");
//        }
//
//        // query for Vulkan 1.3 features
//        vk::StructureChain<vk::PhysicalDeviceFeatures2,
//            vk::PhysicalDeviceVulkan11Features,
//            vk::PhysicalDeviceVulkan13Features,
//            vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>
//            featureChain = {
//                { .features = { .samplerAnisotropy = true } },
//                { .shaderDrawParameters = true },
//                { .synchronization2 = true, .dynamicRendering = true },
//                { .extendedDynamicState = true }
//        };
//
//        // create a Device
//        float                     queuePriority = 0.5f;
//        vk::DeviceQueueCreateInfo deviceQueueCreateInfo{ .queueFamilyIndex = queueIndex, .queueCount = 1, .pQueuePriorities = &queuePriority };
//        vk::DeviceCreateInfo      deviceCreateInfo{ .pNext = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
//                                                   .queueCreateInfoCount = 1,
//                                                   .pQueueCreateInfos = &deviceQueueCreateInfo,
//                                                   .enabledExtensionCount = static_cast<uint32_t>(requiredDeviceExtension.size()),
//                                                   .ppEnabledExtensionNames = requiredDeviceExtension.data() };
//
//        device = vk::raii::Device(physicalDevice, deviceCreateInfo);
//        queue = vk::raii::Queue(device, queueIndex, 0);
//
//    }
//
////--------------------WINDOW SURFACE
//    void createSurface() {
//        VkSurfaceKHR _surface; // it extension between window system and vulkan
//        if (glfwCreateWindowSurface(*instance, window, nullptr, &_surface) != 0) {
//            throw std::runtime_error("failed to create window surface!");
//        }
//        surface = vk::raii::SurfaceKHR(instance, _surface);
//
//    }
//
////--------------------SWAP CHAIN IS SYNHRONIZATION AND BUFFERIZATION OF FRAME WITH MONITOR
//    void createSwapChain() {
//        vk::SurfaceCapabilitiesKHR surfaceCapabilities = physicalDevice.getSurfaceCapabilitiesKHR(*surface);
//        swapChainExtent = chooseSwapExtent(surfaceCapabilities);
//        uint32_t minImageCount = chooseSwapMinImageCount(surfaceCapabilities);
//
//        std::vector<vk::SurfaceFormatKHR> availableFormats = physicalDevice.getSurfaceFormatsKHR(*surface);
//        swapChainSurfaceFormat = chooseSwapSurfaceFormat(availableFormats);
//
//        vk::SwapchainCreateInfoKHR swapChainCreateInfo{
//            .surface = *surface,
//            .minImageCount = chooseSwapMinImageCount(surfaceCapabilities),
//            .imageFormat = swapChainSurfaceFormat.format,
//            .imageColorSpace = swapChainSurfaceFormat.colorSpace,
//            .imageExtent = swapChainExtent,
//            .imageArrayLayers = 1,
//            .imageUsage = vk::ImageUsageFlagBits::eColorAttachment,
//            .imageSharingMode = vk::SharingMode::eExclusive,
//            .preTransform = surfaceCapabilities.currentTransform,
//            .compositeAlpha = vk::CompositeAlphaFlagBitsKHR::eOpaque,
//            .presentMode = chooseSwapPresentMode(physicalDevice.getSurfacePresentModesKHR(*surface)),
//            .clipped = true
//        };
//
//        // First create Swapchain
//        swapChain = vk::raii::SwapchainKHR(device, swapChainCreateInfo);
//        // After that get from it image
//        swapChainImages = swapChain.getImages();
//    }
//
//    static uint32_t chooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const& surfaceCapabilities) {
//        auto minImageCount = std::max(3u, surfaceCapabilities.minImageCount);
//        if ((0 < surfaceCapabilities.maxImageCount) && (surfaceCapabilities.maxImageCount < minImageCount)) {
//            minImageCount = surfaceCapabilities.maxImageCount;
//        }
//        return minImageCount;
//    }
//
//    static vk::SurfaceFormatKHR chooseSwapSurfaceFormat(std::vector<vk::SurfaceFormatKHR> const& availableFormats) {
//        for (const auto& availableFormat : availableFormats) {
//            if (availableFormat.format == vk::Format::eB8G8R8A8Srgb &&
//                availableFormat.colorSpace == vk::ColorSpaceKHR::eSrgbNonlinear) {
//                return availableFormat;
//            }
//        }
//        return availableFormats[0];
//    }
//
//    static vk::PresentModeKHR chooseSwapPresentMode(const std::vector<vk::PresentModeKHR>& availablePresentModes) {
//        for (const auto& availablePresentMode : availablePresentModes) {
//            if (availablePresentMode == vk::PresentModeKHR::eMailbox) {
//                return availablePresentMode;
//            }
//        }
//        return vk::PresentModeKHR::eFifo;
//    }
//
//    vk::Extent2D chooseSwapExtent(const vk::SurfaceCapabilitiesKHR& capabilities) {
//        if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
//            return capabilities.currentExtent;
//        }
//        int width, height;
//        glfwGetFramebufferSize(window, &width, &height);
//
//        return {
//            std::clamp<uint32_t>(width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width),
//            std::clamp<uint32_t>(height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height)
//        };
//    }
//
////--------------IMAGE VIEWS
//    void createImageViews()
//    {
//        assert(swapChainImageViews.empty());
//
//        swapChainImageViews.reserve(swapChainImages.size());
//        for (auto& image : swapChainImages)
//        {
//            swapChainImageViews.emplace_back(createImageView(image, swapChainSurfaceFormat.format, vk::ImageAspectFlagBits::eColor));
//
//        }
//    }
//
//    vk::raii::ImageView createImageView(
//        vk::Image image,
//        vk::Format format,
//        vk::ImageAspectFlags aspectFlags)
//    {
//        vk::ImageViewCreateInfo viewInfo{
//            .image = image,
//            .viewType = vk::ImageViewType::e2D,
//            .format = format,
//            .subresourceRange = {
//                .aspectMask = aspectFlags,
//                .baseMipLevel = 0,
//                .levelCount = 1,
//                .baseArrayLayer = 0,
//                .layerCount = 1
//            }
//        };
//
//        return vk::raii::ImageView(device, viewInfo);
//    }
//
////--------------GRAPHICS PIPELINE--SHADER MODULES
//    void createGraphicsPipeline() {
//        vk::raii::ShaderModule shaderModule = createShaderModule(readFile(std::string(SHADERS_DIR) + "slang.spv"));
//    
//        vk::PipelineShaderStageCreateInfo vertShaderStageInfo{ 
//            .stage = vk::ShaderStageFlagBits::eVertex, 
//            .module = shaderModule,  
//            .pName = "vertMain" };
//
//        vk::PipelineShaderStageCreateInfo fragShaderStageInfo{ 
//            .stage = vk::ShaderStageFlagBits::eFragment, 
//            .module = shaderModule, 
//            .pName = "fragMain" };
//
//        vk::PipelineShaderStageCreateInfo shaderStages[] = { 
//            vertShaderStageInfo, 
//            fragShaderStageInfo };
//
//        vk::PipelineLayoutCreateInfo pipelineLayoutInfo{ 
//            .setLayoutCount = 1, 
//            .pSetLayouts = &*descriptorSetLayout, 
//            .pushConstantRangeCount = 0 };
//
//        pipelineLayout = vk::raii::PipelineLayout(device, pipelineLayoutInfo);
//
//    //--------------FIXED FUNCTION---DYNAMIC STATE
//        std::vector<vk::DynamicState> dynamicStates = {
//            vk::DynamicState::eViewport,
//            vk::DynamicState::eScissor };
//
//        vk::PipelineDynamicStateCreateInfo dynamicState{
//            .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
//            .pDynamicStates = dynamicStates.data() };
//
//        auto bindingDescription = Vertex::getBindingDescription();
//        auto attributeDescriptions = Vertex::getAttributeDescriptions();
//        vk::PipelineVertexInputStateCreateInfo vertexInputInfo{ 
//            .vertexBindingDescriptionCount = 1,
//            .pVertexBindingDescriptions = &bindingDescription,
//            .vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size()),
//            .pVertexAttributeDescriptions = attributeDescriptions.data() };
//
//        // create triangle 
//        vk::PipelineInputAssemblyStateCreateInfo inputAssembly{
//            .topology = vk::PrimitiveTopology::eTriangleList };
//        // in pipeline we point quatity area of view
//        vk::PipelineViewportStateCreateInfo viewportState{
//            .viewportCount = 1,
//            .scissorCount = 1 };
//
//        // rasteriztor take geometry created vertex and make it to fragments
//        vk::PipelineRasterizationStateCreateInfo rasterizer{
//            .depthClampEnable = vk::False,
//            .rasterizerDiscardEnable = vk::False,
//            .polygonMode = vk::PolygonMode::eFill,
//            .cullMode = vk::CullModeFlagBits::eBack,
//            .frontFace = vk::FrontFace::eCounterClockwise,
//            .depthBiasEnable = vk::False,
//            .lineWidth = 1.0f };
//
//        vk::PipelineMultisampleStateCreateInfo multisampling{
//            .rasterizationSamples = vk::SampleCountFlagBits::e1,
//            .sampleShadingEnable = vk::False };
//        //color mix
//        vk::PipelineColorBlendAttachmentState colorBlendAttachment{
//            .blendEnable = vk::False,
//            .colorWriteMask = vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG | vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA };
//
//        vk::PipelineColorBlendStateCreateInfo colorBlending{
//            .logicOpEnable = vk::False,
//            .logicOp = vk::LogicOp::eCopy,
//            .attachmentCount = 1,
//            .pAttachments = &colorBlendAttachment };
//
//        vk::PipelineDepthStencilStateCreateInfo depthStencil{
//           .depthTestEnable = vk::True,
//           .depthWriteEnable = vk::True,
//           .depthCompareOp = vk::CompareOp::eLess,
//           .depthBoundsTestEnable = vk::False,
//           .stencilTestEnable = vk::False };
//        
//        vk::Format depthFormat = findDepthFormat();
//        //all these combined fully define the functionality of the graphics pipeline
//        vk::StructureChain<vk::GraphicsPipelineCreateInfo, vk::PipelineRenderingCreateInfo> pipelineCreateInfoChain = {
//            { .stageCount = 2,
//             .pStages = shaderStages,
//             .pVertexInputState = &vertexInputInfo,
//             .pInputAssemblyState = &inputAssembly,
//             .pViewportState = &viewportState,
//             .pRasterizationState = &rasterizer,
//             .pMultisampleState = &multisampling,
//             .pDepthStencilState = &depthStencil,
//             .pColorBlendState = &colorBlending,
//             .pDynamicState = &dynamicState,
//             .layout = pipelineLayout,
//             .renderPass = nullptr },
//            {   .colorAttachmentCount = 1,
//                .pColorAttachmentFormats = &swapChainSurfaceFormat.format,
//                .depthAttachmentFormat = depthFormat } };
//
//        graphicsPipeline = vk::raii::Pipeline(device, nullptr, pipelineCreateInfoChain.get<vk::GraphicsPipelineCreateInfo>());
//
//
//    }
//    // read file
//    static std::vector<char> readFile(const std::string& filename) {
//        std::ifstream file(filename, std::ios::ate | std::ios::binary);
//
//        if (!file.is_open()) {
//            throw std::runtime_error("failed to open file! " + filename);
//        }
//
//        std::vector<char> buffer(file.tellg());
//
//        file.seekg(0, std::ios::beg);
//        file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
//
//        file.close();
//
//        return buffer;
//    }
//    //
//    [[nodiscard]] vk::raii::ShaderModule createShaderModule(const std::vector<char>& code) const
//    {
//        vk::ShaderModuleCreateInfo createInfo{
//           .codeSize = code.size() * sizeof(char),
//           .pCode = reinterpret_cast<const uint32_t*>(code.data())
//        };
//        vk::raii::ShaderModule shaderModule{ device, createInfo };
//
//        return shaderModule;
//    }
//
////-----------DYNAMIC RENDERING
//    void recordCommandBuffer(uint32_t imageIndex)
//    {
//        auto& commandBuffer = commandBuffers[frameIndex];
//        commandBuffer.begin({});
//
//        // Transition the image layout for rendering
//        transition_image_layout(
//            swapChainImages[imageIndex],
//            vk::ImageLayout::eUndefined,
//            vk::ImageLayout::eColorAttachmentOptimal,
//            {},
//            vk::AccessFlagBits2::eColorAttachmentWrite,
//            vk::PipelineStageFlagBits2::eColorAttachmentOutput,
//            vk::PipelineStageFlagBits2::eColorAttachmentOutput,
//            vk::ImageAspectFlagBits::eColor
//        );
//
//        transition_image_layout(
//            *depthImage,
//            vk::ImageLayout::eUndefined,
//            vk::ImageLayout::eDepthAttachmentOptimal,
//            vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
//            vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
//            vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests,
//            vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests,
//            vk::ImageAspectFlagBits::eDepth);
//
//        // Set up the color attachment
//        vk::ClearValue clearColor = vk::ClearColorValue(0.0f, 0.0f, 0.0f, 1.0f);
//        vk::ClearValue clearDepth = vk::ClearDepthStencilValue(1.0f, 0);
//        
//        vk::RenderingAttachmentInfo attachmentInfo = {
//                .imageView = swapChainImageViews[imageIndex],
//                .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
//                .loadOp = vk::AttachmentLoadOp::eClear,
//                .storeOp = vk::AttachmentStoreOp::eStore,
//                .clearValue = clearColor };
//
//        vk::RenderingAttachmentInfo depthAttachmentInfo = {
//                .imageView = depthImageView,
//                .imageLayout = vk::ImageLayout::eDepthAttachmentOptimal,
//                .loadOp = vk::AttachmentLoadOp::eClear,
//                .storeOp = vk::AttachmentStoreOp::eDontCare,
//                .clearValue = clearDepth };
//
//        // Set up the rendering info
//        vk::RenderingInfo renderingInfo = {
//                .renderArea = { .offset = { 0, 0 }, .extent = swapChainExtent },
//                .layerCount = 1,
//                .colorAttachmentCount = 1,
//                .pColorAttachments = &attachmentInfo, 
//                .pDepthAttachment = &depthAttachmentInfo };
//
//        // Begin rendering
//        commandBuffer.beginRendering(renderingInfo);
//
//        // Rendering commands will go here
//        commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *graphicsPipeline);
//        commandBuffer.setViewport(0, vk::Viewport(0.0f, 0.0f, static_cast<float>(swapChainExtent.width), static_cast<float>(swapChainExtent.height), 0.0f, 1.0f));
//        commandBuffer.setScissor(0, vk::Rect2D(vk::Offset2D(0, 0), swapChainExtent));
//        commandBuffer.bindVertexBuffers(0, *vertexBuffer, { 0 });
//        commandBuffer.bindIndexBuffer(*indexBuffer, 0, vk::IndexTypeValue<decltype(indices)::value_type>::value);
//        commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, pipelineLayout, 0, *descriptorSets[frameIndex], nullptr);
//        commandBuffer.drawIndexed(static_cast<uint32_t>(indices.size()), 1, 0, 0, 0);
//        // End rendering
//        commandBuffer.endRendering();
//
//        // Transition the image layout for presentation
//        transition_image_layout(
//            swapChainImages[imageIndex],
//            vk::ImageLayout::eColorAttachmentOptimal,
//            vk::ImageLayout::ePresentSrcKHR,
//            vk::AccessFlagBits2::eColorAttachmentWrite,
//            {},
//            vk::PipelineStageFlagBits2::eColorAttachmentOutput,
//            vk::PipelineStageFlagBits2::eBottomOfPipe,
//            vk::ImageAspectFlagBits::eColor
//        );
//
//        commandBuffer.end();
//    }
//
//    void transition_image_layout(
//        vk::Image               image,
//        vk::ImageLayout         old_layout,
//        vk::ImageLayout         new_layout,
//        vk::AccessFlags2        src_access_mask,
//        vk::AccessFlags2        dst_access_mask,
//        vk::PipelineStageFlags2 src_stage_mask,
//        vk::PipelineStageFlags2 dst_stage_mask,
//        vk::ImageAspectFlags    image_aspect_flags)
//    {
//        vk::ImageMemoryBarrier2 barrier = {
//            .srcStageMask = src_stage_mask,
//            .srcAccessMask = src_access_mask,
//            .dstStageMask = dst_stage_mask,
//            .dstAccessMask = dst_access_mask,
//            .oldLayout = old_layout,
//            .newLayout = new_layout,
//            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
//            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
//            .image = image,
//            .subresourceRange = {
//                   .aspectMask = image_aspect_flags,
//                   .baseMipLevel = 0,
//                   .levelCount = 1,
//                   .baseArrayLayer = 0,
//                   .layerCount = 1 } };
//
//        vk::DependencyInfo dependency_info = {
//            .dependencyFlags = {},
//            .imageMemoryBarrierCount = 1,
//            .pImageMemoryBarriers = &barrier };
//
//        commandBuffers[frameIndex].pipelineBarrier2(dependency_info);
//    }
//
////-------------Command Buffers
//    void createCommandPool()
//    {
//        vk::CommandPoolCreateInfo poolInfo{ 
//            .flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer,
//            .queueFamilyIndex = queueIndex };
//        commandPool = vk::raii::CommandPool(device, poolInfo);
//    }
//
//    void createCommandBuffer()
//    {
//        vk::CommandBufferAllocateInfo allocInfo{ .commandPool = commandPool, 
//            .level = vk::CommandBufferLevel::ePrimary, 
//            .commandBufferCount = MAX_FRAMES_IN_FLIGHT };
//        commandBuffers = vk::raii::CommandBuffers(device, allocInfo);
//    }
//
////-----------RENDERING AND PRESENTATION-----//---FRAMES IN FLIGHT
//    std::vector<vk::raii::CommandBuffer> commandBuffers;
//    std::vector<vk::raii::Semaphore> presentCompleteSemaphores;
//    std::vector<vk::raii::Semaphore> renderFinishedSemaphores;
//    std::vector<vk::raii::Fence> inFlightFences;
//
//
//    void drawFrame()
//    {
//        auto fenceResult = device.waitForFences(*inFlightFences[frameIndex], vk::True, UINT64_MAX);
//        if (fenceResult != vk::Result::eSuccess)
//        {
//            throw std::runtime_error("failed to wait for fence!");
//        }
//
//        auto [result, imageIndex] = swapChain.acquireNextImage(UINT64_MAX, *presentCompleteSemaphores[frameIndex], nullptr);
//
//        if (result == vk::Result::eErrorOutOfDateKHR)
//        {
//            recreateSwapChain();
//            return;
//        }
//        if (result != vk::Result::eSuccess && result != vk::Result::eSuboptimalKHR)
//        {
//            assert(result == vk::Result::eTimeout || result == vk::Result::eNotReady);
//            throw std::runtime_error("failed to acquire swap chain image!");
//        }
//
//        // Only reset the fence if we are submitting work
//        device.resetFences(*inFlightFences[frameIndex]);
//
//        updateUniformBuffer(frameIndex);
//
//        commandBuffers[frameIndex].reset();
//        recordCommandBuffer(imageIndex);
//
//        vk::PipelineStageFlags waitDestinationStageMask(vk::PipelineStageFlagBits::eColorAttachmentOutput);
//        const vk::SubmitInfo   submitInfo{ .waitSemaphoreCount = 1,
//                                          .pWaitSemaphores = &*presentCompleteSemaphores[frameIndex],
//                                          .pWaitDstStageMask = &waitDestinationStageMask,
//                                          .commandBufferCount = 1,
//                                          .pCommandBuffers = &*commandBuffers[frameIndex],
//                                          .signalSemaphoreCount = 1,
//                                          .pSignalSemaphores = &*renderFinishedSemaphores[imageIndex] };
//        queue.submit(submitInfo, *inFlightFences[frameIndex]);
//        
//        const vk::PresentInfoKHR presentInfoKHR{
//            .waitSemaphoreCount = 1,
//            .pWaitSemaphores = &*renderFinishedSemaphores[imageIndex],
//            .swapchainCount = 1,
//            .pSwapchains = &*swapChain,
//            .pImageIndices = &imageIndex };
//
//        result = queue.presentKHR(presentInfoKHR);
//
//        frameIndex = (frameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
//    }
//
//    void createSyncObjects()
//    {
//        assert(presentCompleteSemaphores.empty() && renderFinishedSemaphores.empty() && inFlightFences.empty());
//
//        for (size_t i = 0; i < swapChainImages.size(); i++)
//        {
//            renderFinishedSemaphores.emplace_back(device, vk::SemaphoreCreateInfo());
//        }
//
//        for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
//        {
//            presentCompleteSemaphores.emplace_back(device, vk::SemaphoreCreateInfo());
//            inFlightFences.emplace_back(device, vk::FenceCreateInfo{ .flags = vk::FenceCreateFlagBits::eSignaled });
//        }
//    }
//
////-----------SWAP CHAIN RECREATION
//    void cleanupSwapChain()
//    {
//        swapChainImageViews.clear();
//        swapChain = nullptr;
//    }
//
//    void recreateSwapChain()
//    {
//        int width = 0, height = 0;
//        glfwGetFramebufferSize(window, &width, &height);
//        while (width == 0 || height == 0)
//        {
//            glfwGetFramebufferSize(window, &width, &height);
//            glfwWaitEvents();
//        }
//
//        device.waitIdle();
//
//        cleanupSwapChain();
//
//        cleanupSwapChain();
//        createSwapChain();
//        createImageViews();
//        createDepthResources();
//    }
//
////--------------VERTEX BUFFER CREATION
//    void createVertexBuffer()
//    {
//        vk::DeviceSize bufferSize = sizeof(vertices[0]) * vertices.size();
//
//        auto [stagingBuffer, stagingBufferMemory] =
//            createBuffer(bufferSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);
//
//        void* dataStaging = stagingBufferMemory.mapMemory(0, bufferSize);
//        memcpy(dataStaging, vertices.data(), bufferSize);
//        stagingBufferMemory.unmapMemory();
//
//        std::tie(vertexBuffer, vertexBufferMemory) =
//            createBuffer(bufferSize, vk::BufferUsageFlagBits::eVertexBuffer | vk::BufferUsageFlagBits::eTransferDst, vk::MemoryPropertyFlagBits::eDeviceLocal);
//
//        copyBuffer(stagingBuffer, vertexBuffer, bufferSize);
//
//
//    }
//
//    uint32_t findMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties) {
//        vk::PhysicalDeviceMemoryProperties memProperties = physicalDevice.getMemoryProperties();
//    
//        for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++)
//        {
//            if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties)
//            {
//                return i;
//            }
//        }
//
//        throw std::runtime_error("failed to find suitable memory type!");
//    }
//
////--------------STAGING BUFFER
//    std::pair<vk::raii::Buffer, vk::raii::DeviceMemory> createBuffer(
//        vk::DeviceSize size,
//        vk::BufferUsageFlags usage,
//        vk::MemoryPropertyFlags properties)
//    {
//        vk::BufferCreateInfo bufferInfo{
//            .size = size,
//            .usage = usage,
//            .sharingMode = vk::SharingMode::eExclusive
//        };
//        vk::raii::Buffer buffer = vk::raii::Buffer(device, bufferInfo);
//        vk::MemoryRequirements memRequirements = buffer.getMemoryRequirements();
//        vk::MemoryAllocateInfo allocInfo{
//            .allocationSize = memRequirements.size,
//            .memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, properties)
//        };
//        vk::raii::DeviceMemory bufferMemory = vk::raii::DeviceMemory(device, allocInfo);
//        buffer.bindMemory(*bufferMemory, 0);
//        return { std::move(buffer), std::move(bufferMemory) };
//    }
//
//    void copyBuffer(vk::raii::Buffer& srcBuffer, vk::raii::Buffer& dstBuffer, vk::DeviceSize size)
//    {
//        vk::raii::CommandBuffer commandCopyBuffer = beginSingleTimeCommands();
//        commandCopyBuffer.copyBuffer(*srcBuffer, *dstBuffer, vk::BufferCopy{ .size = size });
//        endSingleTimeCommands(commandCopyBuffer);
//    }
//
////------------------INDEX BUFFER
//    void createIndexBuffer()
//    {
//        vk::DeviceSize bufferSize = sizeof(indices[0]) * indices.size();
//
//        auto [stagingBuffer, stagingBufferMemory] =
//            createBuffer(bufferSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);
//
//        void* data = stagingBufferMemory.mapMemory(0, bufferSize);
//        memcpy(data, indices.data(), (size_t)bufferSize);
//        stagingBufferMemory.unmapMemory();
//
//        std::tie(indexBuffer, indexBufferMemory) =
//            createBuffer(bufferSize, vk::BufferUsageFlagBits::eIndexBuffer | vk::BufferUsageFlagBits::eTransferDst, vk::MemoryPropertyFlagBits::eDeviceLocal);
//
//        copyBuffer(stagingBuffer, indexBuffer, bufferSize);
//    }
//
////-------------------DESCRIPTION LAYOUT AND BUFFER
//    void createDescriptorSetLayout()
//    {
//        std::array<vk::DescriptorSetLayoutBinding, 2> bindings{
//                    { {
//                        .binding = 0,
//                        .descriptorType = vk::DescriptorType::eUniformBuffer,
//                        .descriptorCount = 1,
//                        .stageFlags = vk::ShaderStageFlagBits::eVertex
//                    },
//                    {
//                        .binding = 1,
//                        .descriptorType = vk::DescriptorType::eCombinedImageSampler,
//                        .descriptorCount = 1,
//                        .stageFlags = vk::ShaderStageFlagBits::eFragment
//                    } }
//        };
//
//        vk::DescriptorSetLayoutCreateInfo layoutInfo{
//            .bindingCount = static_cast<uint32_t>(bindings.size()),
//            .pBindings = bindings.data()
//        };
//
//        descriptorSetLayout = vk::raii::DescriptorSetLayout(device, layoutInfo);
//    }
//
//    void createUniformBuffers() // refrech frame of matrix and through shaders roll and paint image
//    {
//        for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
//        {
//            vk::DeviceSize bufferSize = sizeof(UniformBufferObject);
//            auto [buffer, bufferMem] = createBuffer(
//                bufferSize, vk::BufferUsageFlagBits::eUniformBuffer, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);
//            uniformBuffers.emplace_back(std::move(buffer));
//            uniformBuffersMemory.emplace_back(std::move(bufferMem));
//            uniformBuffersMapped.emplace_back(uniformBuffersMemory.back().mapMemory(0, bufferSize));
//        }
//    }
//
//    void updateUniformBuffer(uint32_t currentImage)
//    {
//        static auto startTime = std::chrono::high_resolution_clock::now();
//
//        auto currentTime = std::chrono::high_resolution_clock::now();
//        float time = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();
//        
//        UniformBufferObject ubo{};
//        ubo.model = rotate(glm::mat4(1.0f), time * glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
//
//        ubo.view = lookAt(glm::vec3(2.0f, 2.0f, 2.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
//        ubo.proj =
//            glm::perspective(glm::radians(45.0f), static_cast<float>(swapChainExtent.width) / static_cast<float>(swapChainExtent.height), 0.1f, 10.0f);
//
//        ubo.proj[1][1] *= -1;
//        memcpy(uniformBuffersMapped[currentImage], &ubo, sizeof(ubo));
//    }
//
////--------------DESCRIPTOR POOL AND SETS
//    void createDescriptorPool()
//    {
//        std::array<vk::DescriptorPoolSize, 2> poolSize{
//            { {
//                .type = vk::DescriptorType::eUniformBuffer,
//                .descriptorCount = MAX_FRAMES_IN_FLIGHT
//            },
//            {
//                .type = vk::DescriptorType::eCombinedImageSampler,
//                .descriptorCount = MAX_FRAMES_IN_FLIGHT
//            } }
//        };
//
//        vk::DescriptorPoolCreateInfo poolInfo{
//            .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
//            .maxSets = MAX_FRAMES_IN_FLIGHT,
//            .poolSizeCount = static_cast<uint32_t>(poolSize.size()),
//            .pPoolSizes = poolSize.data()
//        };
//
//        descriptorPool = vk::raii::DescriptorPool(device, poolInfo);
//
//    }
//
//    void createDescriptorSets()
//    {
//        std::vector<vk::DescriptorSetLayout> layouts(MAX_FRAMES_IN_FLIGHT, *descriptorSetLayout);
//        vk::DescriptorSetAllocateInfo allocInfo{ 
//            .descriptorPool = descriptorPool,
//            .descriptorSetCount = static_cast<uint32_t>(layouts.size()),
//            .pSetLayouts = layouts.data() };
//
//        descriptorSets = device.allocateDescriptorSets(allocInfo);
//
//        for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
//        {
//            vk::DescriptorBufferInfo bufferInfo{ 
//                .buffer = uniformBuffers[i], 
//                .offset = 0, 
//                .range = sizeof(UniformBufferObject) };
//            vk::DescriptorImageInfo  imageInfo{ 
//                .sampler = textureSampler, 
//                .imageView = textureImageView, 
//                .imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal };
//
//            std::array<vk::WriteDescriptorSet, 2> descriptorWrites{
//                { {
//                    .dstSet = descriptorSets[i],
//                    .dstBinding = 0,
//                    .dstArrayElement = 0,
//                    .descriptorCount = 1,
//                    .descriptorType = vk::DescriptorType::eUniformBuffer,
//                    .pBufferInfo = &bufferInfo
//                },
//                {
//                    .dstSet = descriptorSets[i],
//                    .dstBinding = 1,
//                    .dstArrayElement = 0,
//                    .descriptorCount = 1,
//                    .descriptorType = vk::DescriptorType::eCombinedImageSampler,
//                    .pImageInfo = &imageInfo
//                } }
//            };
//
//            device.updateDescriptorSets(descriptorWrites, {});
//
//        }
//    }
//
////---------------------TEXTURE MAPPING
////-------------------------IMAGE
//    void createTextureImage()
//    {
//        int            texWidth, texHeight, texChannels;
//        //stbi_uc* pixels = stbi_load((std::string(TEXTURES_DIR) + "texture.jpg").c_str(), &texWidth, &texHeight, &texChannels, STBI_rgb_alpha);
//        
//        stbi_uc* pixels = stbi_load(TEXTURE_PATH.c_str(), &texWidth, &texHeight, &texChannels, STBI_rgb_alpha);
//        
//        vk::DeviceSize imageSize = texWidth * texHeight * 4;
//
//        if (!pixels)
//        {
//            throw std::runtime_error("failed to load texture image!");
//        }
//
//        auto [stagingBuffer, stagingBufferMemory] =
//            createBuffer(imageSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);
//
//        void* data = stagingBufferMemory.mapMemory(0, imageSize);
//        memcpy(data, pixels, imageSize);
//        stagingBufferMemory.unmapMemory();
//
//        stbi_image_free(pixels);
//
//        std::tie(textureImage, textureImageMemory) = createImage(texWidth,
//            texHeight,
//            vk::Format::eR8G8B8A8Srgb,
//            vk::ImageTiling::eOptimal,
//            vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eSampled,
//            vk::MemoryPropertyFlagBits::eDeviceLocal);
//
//        transitionImageLayout(textureImage, vk::ImageLayout::eUndefined, vk::ImageLayout::eTransferDstOptimal);
//
//        copyBufferToImage(stagingBuffer, textureImage, static_cast<uint32_t>(texWidth), static_cast<uint32_t>(texHeight));
//
//        transitionImageLayout(textureImage, vk::ImageLayout::eTransferDstOptimal, vk::ImageLayout::eShaderReadOnlyOptimal);
//    }
//
//    std::pair<vk::raii::Image, vk::raii::DeviceMemory> createImage(
//        uint32_t width, uint32_t height, vk::Format format, vk::ImageTiling tiling, vk::ImageUsageFlags usage, vk::MemoryPropertyFlags properties)
//    {
//        vk::ImageCreateInfo imageInfo{ .imageType = vk::ImageType::e2D,
//                                      .format = format,
//                                      .extent = { width, height, 1 },
//                                      .mipLevels = 1,
//                                      .arrayLayers = 1,
//                                      .samples = vk::SampleCountFlagBits::e1,
//                                      .tiling = tiling,
//                                      .usage = usage,
//                                      .sharingMode = vk::SharingMode::eExclusive };
//
//        vk::raii::Image image = vk::raii::Image(device, imageInfo);
//
//        vk::MemoryRequirements memRequirements = image.getMemoryRequirements();
//        vk::MemoryAllocateInfo allocInfo{ .allocationSize = memRequirements.size,
//                                         .memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, properties) };
//        vk::raii::DeviceMemory imageMemory = vk::raii::DeviceMemory(device, allocInfo);
//        image.bindMemory(imageMemory, 0);
//
//        return { std::move(image), std::move(imageMemory) };
//    }
//
//    vk::raii::CommandBuffer beginSingleTimeCommands() {
//        vk::CommandBufferAllocateInfo allocInfo{
//            .commandPool = commandPool,
//            .level = vk::CommandBufferLevel::ePrimary,
//            .commandBufferCount = 1
//        };
//        vk::raii::CommandBuffer commandBuffer = std::move(vk::raii::CommandBuffers(device, allocInfo).front());
//
//        vk::CommandBufferBeginInfo beginInfo{
//            .flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit
//        };
//        commandBuffer.begin(beginInfo);
//
//        return commandBuffer;
//    }
//
//    void endSingleTimeCommands(vk::raii::CommandBuffer& commandBuffer)
//    {
//        commandBuffer.end();
//
//        vk::SubmitInfo submitInfo{ 
//            .commandBufferCount = 1, 
//            .pCommandBuffers = &*commandBuffer };
//        queue.submit(submitInfo, nullptr);
//        queue.waitIdle();
//    }
//
//    void transitionImageLayout(const vk::raii::Image& image, vk::ImageLayout oldLayout, vk::ImageLayout newLayout)
//    {
//        auto commandBuffer = beginSingleTimeCommands();
//
//        vk::ImageMemoryBarrier barrier{
//            .oldLayout = oldLayout,
//            .newLayout = newLayout,
//            .srcQueueFamilyIndex = vk::QueueFamilyIgnored,
//            .dstQueueFamilyIndex = vk::QueueFamilyIgnored,
//            .image = image,
//            .subresourceRange = {
//                .aspectMask = vk::ImageAspectFlagBits::eColor,
//                .levelCount = 1,
//                .layerCount = 1
//            }
//        };
//
//        vk::PipelineStageFlags sourceStage;
//        vk::PipelineStageFlags destinationStage;
//
//        if (oldLayout == vk::ImageLayout::eUndefined && newLayout == vk::ImageLayout::eTransferDstOptimal)
//        {
//            barrier.srcAccessMask = {};
//            barrier.dstAccessMask = vk::AccessFlagBits::eTransferWrite;
//
//            sourceStage = vk::PipelineStageFlagBits::eTopOfPipe;
//            destinationStage = vk::PipelineStageFlagBits::eTransfer;
//        }
//        else if (oldLayout == vk::ImageLayout::eTransferDstOptimal && newLayout == vk::ImageLayout::eShaderReadOnlyOptimal)
//        {
//            barrier.srcAccessMask = vk::AccessFlagBits::eTransferWrite;
//            barrier.dstAccessMask = vk::AccessFlagBits::eShaderRead;
//
//            sourceStage = vk::PipelineStageFlagBits::eTransfer;
//            destinationStage = vk::PipelineStageFlagBits::eFragmentShader;
//        }
//        else
//        {
//            throw std::invalid_argument("unsupported layout transition!");
//        }
//
//        commandBuffer.pipelineBarrier(sourceStage, destinationStage, {}, {}, {}, barrier);
//
//        endSingleTimeCommands(commandBuffer);
//    }
//
//    void copyBufferToImage(const vk::raii::Buffer& buffer, vk::raii::Image& image, uint32_t width, uint32_t height)
//    {
//        auto commandBuffer = beginSingleTimeCommands();
//
//        vk::BufferImageCopy region{
//            .bufferOffset = 0,
//            .bufferRowLength = 0,
//            .bufferImageHeight = 0,
//            .imageSubresource = {
//                .aspectMask = vk::ImageAspectFlagBits::eColor,
//                .mipLevel = 0,
//                .baseArrayLayer = 0,
//                .layerCount = 1
//            },
//            .imageOffset = { 0, 0, 0 },
//            .imageExtent = { width, height, 1 }
//        };
//
//        commandBuffer.copyBufferToImage(buffer, image, vk::ImageLayout::eTransferDstOptimal, { region });
//
//        endSingleTimeCommands(commandBuffer);
//    }
//
////------------IMAGE VIEW AND SAMPLER
//    void createTextureImageView()
//    {
//        textureImageView = createImageView(*textureImage, 
//            vk::Format::eR8G8B8A8Srgb, 
//            vk::ImageAspectFlagBits::eColor);
//    }
//
//    vk::raii::ImageView createImageView(vk::Image image, vk::Format format)
//    {
//        vk::ImageViewCreateInfo viewInfo{
//            .image = image,
//            .viewType = vk::ImageViewType::e2D,
//            .format = format,
//            .subresourceRange = {
//                .aspectMask = vk::ImageAspectFlagBits::eColor,
//                .baseMipLevel = 0,
//                .levelCount = 1,
//                .baseArrayLayer = 0,
//                .layerCount = 1
//            }
//        };
//
//        return vk::raii::ImageView(device, viewInfo);
//    }
//
//    void createTextureSampler()
//    {
//        vk::PhysicalDeviceProperties properties = physicalDevice.getProperties();
//        vk::SamplerCreateInfo        samplerInfo{ .magFilter = vk::Filter::eLinear,
//                                                 .minFilter = vk::Filter::eLinear,
//                                                 .mipmapMode = vk::SamplerMipmapMode::eLinear,
//                                                 .addressModeU = vk::SamplerAddressMode::eRepeat,
//                                                 .addressModeV = vk::SamplerAddressMode::eRepeat,
//                                                 .addressModeW = vk::SamplerAddressMode::eRepeat,
//                                                 .anisotropyEnable = vk::True,
//                                                 .maxAnisotropy = properties.limits.maxSamplerAnisotropy,
//                                                 .compareEnable = vk::False,
//                                                 .compareOp = vk::CompareOp::eAlways };
//    
//        samplerInfo.borderColor = vk::BorderColor::eIntOpaqueBlack;
//        samplerInfo.unnormalizedCoordinates = vk::False;
//        samplerInfo.compareEnable = vk::False;
//        samplerInfo.compareOp = vk::CompareOp::eAlways;
//        samplerInfo.mipmapMode = vk::SamplerMipmapMode::eLinear;
//        samplerInfo.mipLodBias = 0.0f;
//        samplerInfo.minLod = 0.0f;
//        samplerInfo.maxLod = 0.0f;
//
//        textureSampler = vk::raii::Sampler(device, samplerInfo);
//    }
//
////--------------COMBINED IMAGE SAMPLER
//
////--------------DEPTH BUFFERING
//    void createDepthResources()
//    {
//        vk::Format depthFormat = findDepthFormat();
//        std::tie(depthImage, depthImageMemory) = createImage(
//            swapChainExtent.width, 
//            swapChainExtent.height,depthFormat, 
//            vk::ImageTiling::eOptimal, 
//            vk::ImageUsageFlagBits::eDepthStencilAttachment, 
//            vk::MemoryPropertyFlagBits::eDeviceLocal);
//
//        depthImageView = createImageView(depthImage, depthFormat, 
//            vk::ImageAspectFlagBits::eDepth);
//
//
//    }
//
//    vk::Format findSupportedFormat(const std::vector<vk::Format>& candidates, 
//        vk::ImageTiling tiling, 
//        vk::FormatFeatureFlags features)
//    {
//        for (const auto format : candidates) {
//            vk::FormatProperties props = physicalDevice.getFormatProperties(format);
//        
//            if (((tiling == vk::ImageTiling::eLinear) && ((props.linearTilingFeatures & features) == features)) ||
//                ((tiling == vk::ImageTiling::eOptimal) && ((props.optimalTilingFeatures & features) == features)))
//            {
//                return format;
//            }
//        }
//
//        throw std::runtime_error("failed to find supported format!");
//
//    }
//
//    vk::Format findDepthFormat()
//    {
//        return findSupportedFormat({ 
//            vk::Format::eD32Sfloat, 
//            vk::Format::eD32SfloatS8Uint, 
//            vk::Format::eD24UnormS8Uint },
//                vk::ImageTiling::eOptimal,
//                vk::FormatFeatureFlagBits::eDepthStencilAttachment);
//    }
//
////--------------LOADING MODELS
//    void loadModel()
//    {
//        tinyobj::attrib_t                attrib;
//        std::vector<tinyobj::shape_t>    shapes;
//        std::vector<tinyobj::material_t> materials;
//        std::string                      warn, err;
//
//        if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, MODEL_PATH.c_str()))
//        {
//            throw std::runtime_error(warn + err);
//        }
//
//        for (const auto& shape : shapes)
//        {
//            for (const auto& index : shape.mesh.indices)
//            {
//                Vertex vertex{};
//
//                vertex.pos = {
//                    attrib.vertices[3 * index.vertex_index + 0],
//                    attrib.vertices[3 * index.vertex_index + 1],
//                    attrib.vertices[3 * index.vertex_index + 2]
//                };
//
//                vertex.texCoord = {
//                    attrib.texcoords[2 * index.texcoord_index + 0],
//                    1.0f - attrib.texcoords[2 * index.texcoord_index + 1]
//                };
//
//                vertex.color = { 1.0f, 1.0f, 1.0f };
//
//                vertices.push_back(vertex);
//                indices.push_back(indices.size());
//            }
//        }
//
//    }
//
//};
//
//
//
//int main() {
//
//    try {
//        TriangleApplication app;
//        app.run();
//    }
//    catch (const std::exception& e) {
//        std::cerr << e.what() << std::endl;
//        return EXIT_FAILURE;
//    }
//
//    return EXIT_SUCCESS;
//}