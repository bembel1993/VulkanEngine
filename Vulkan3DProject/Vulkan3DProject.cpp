#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS

#include "Platform/Window.hpp"
#include "Renderer/VulkanContext.hpp"
#include "Renderer/SwapChain.hpp"
#include "Renderer/Pipeline.hpp"
#include "Renderer/Texture.hpp"
#include "Renderer/Mesh.hpp"
#include "Renderer/Buffer.hpp"
#include "Scene/Camera.hpp"
#include "Scene/CameraSec.hpp"

#include <iostream>
#include <cstdlib>
#include <stdexcept>

//const std::string MODEL_PATH = std::string(MODELS_DIR) + "viking_room.obj";
//const std::string TEXTURE_PATH = std::string(TEXTURES_DIR) + "viking_room.png";

const std::string MODEL_PATH = std::string(MODELS_DIR) + "sponza.obj";
//const std::string TEXTURE_PATH = std::string(TEXTURES_DIR) + "background.png";


class TriangleApplication {
    Window        appWindow;
    VulkanContext vkContext;
    SwapChain     appSwapChain;
    Pipeline      appPipeline;
    //Texture       appTexture;
    Mesh          appMesh;
    Buffer        appBuffer;
    CameraSec        appCamera;

public:
    void run() {
        appWindow.initWindow();
        setupInputCallbacks(appWindow.window, appCamera);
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
        //appTexture.createTextureImage(vkContext, TEXTURE_PATH);
        //appTexture.createTextureImageView(vkContext, appSwapChain);
        //appTexture.createTextureSampler(vkContext);
        appMesh.loadModel(MODEL_PATH, std::string(MODELS_DIR), std::string(TEXTURES_DIR), vkContext, appSwapChain);
        appMesh.createVertexBuffer(vkContext);
        appMesh.createIndexBuffer(vkContext);

        appBuffer.createUniformBuffers(vkContext);
        appBuffer.createDescriptorPool(vkContext, appMesh);
        appBuffer.createDescriptorSets(vkContext, appPipeline, appMesh);
        appBuffer.createCommandBuffers(vkContext);
        appBuffer.createSyncObjects(vkContext, appSwapChain);
    }

    void mainLoop() {
        float lastFrame = 0.0f;
        while (!glfwWindowShouldClose(appWindow.window)) {
            float currentFrame = static_cast<float>(glfwGetTime());
            float deltaTime = currentFrame - lastFrame;
            lastFrame = currentFrame;

            glfwPollEvents();
            processInput(appWindow.window, appCamera, deltaTime);
            appBuffer.drawFrame(appWindow, vkContext, appSwapChain, appPipeline, appMesh, appCamera);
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
