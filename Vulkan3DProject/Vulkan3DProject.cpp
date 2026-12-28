
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#define NOMINMAX
#include <windows.h>
#include <commdlg.h>
#include <string>
#include <filesystem>
#include "Platform/Window.hpp"
#include "Renderer/VulkanContext.hpp"
#include "Renderer/SwapChain.hpp"
#include "Renderer/Pipeline.hpp"
#include "Renderer/Texture.hpp"
#include "Renderer/Mesh.hpp"
#include "Renderer/Buffer.hpp"
#include "Scene/Camera.hpp"
#include "Scene/CameraSec.hpp"
#include "Platform/Gui.hpp"
#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <imgui.h>

//const std::string MODEL_PATH = std::string(MODELS_DIR) + "viking_room.obj";
//const std::string TEXTURE_PATH = std::string(TEXTURES_DIR) + "viking_room.png";

const std::string MODEL_PATH = std::string(MODELS_DIR) + "sponza.obj";
//const std::string TEXTURE_PATH = std::string(TEXTURES_DIR) + "background.png";
static std::string openObjFileDialog(GLFWwindow* window) {
    OPENFILENAMEA ofn{};
    char szFile[260] = { 0 };
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = "Wavefront OBJ (*.obj)\0*.obj\0All Files (*.*)\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileNameA(&ofn) == TRUE) {
        return std::string(ofn.lpstrFile);
    }
    return "";
}

class TriangleApplication {
    Window        appWindow;
    VulkanContext vkContext;
    Gui appGui;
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
        appGui.init(appWindow, vkContext, appSwapChain);

    }

    void mainLoop() {
        float lastFrame = 0.0f;
        while (!glfwWindowShouldClose(appWindow.window)) {
            float currentFrame = static_cast<float>(glfwGetTime());
            float deltaTime = currentFrame - lastFrame;
            lastFrame = currentFrame;

            glfwPollEvents();
            // Не двигаем камеру, если курсор сейчас кликает по окну ImGui
            if (!ImGui::GetIO().WantCaptureMouse) {
                processInput(appWindow.window, appCamera, deltaTime);
            }

            if (appGui.openModelReq) {
                appGui.openModelReq = false;
                std::string selectedPath = openObjFileDialog(appWindow.window);
                if (!selectedPath.empty()) {
                    vkContext.device.waitIdle();

                    // Безопасно очищаем старые дескрипторы и ресурсы модели
                    appBuffer.descriptorSets.clear();
                    appBuffer.descriptorPool = nullptr;

                    appMesh.subMeshes.clear();
                    appMesh.textures.clear();
                    appMesh.indices.clear();
                    appMesh.vertices.clear();
                    appMesh.indexBuffer = nullptr;
                    appMesh.indexBufferMemory = nullptr;
                    appMesh.vertexBuffer = nullptr;
                    appMesh.vertexBufferMemory = nullptr;

                    std::filesystem::path p(selectedPath);
                    std::string baseDir = p.parent_path().string() + "/";
                    appGui.currentModelName = p.filename().string();

                    appMesh.loadModel(selectedPath, baseDir, baseDir, vkContext, appSwapChain);
                    appMesh.createVertexBuffer(vkContext);
                    appMesh.createIndexBuffer(vkContext);

                    appBuffer.createDescriptorPool(vkContext, appMesh);
                    appBuffer.createDescriptorSets(vkContext, appPipeline, appMesh);
                }
            }

            appGui.newFrame(appCamera, appMesh.vertices.size(), appMesh.indices.size(), appMesh.textures.size());
            appBuffer.drawFrame(appWindow, vkContext, appSwapChain, appPipeline, appMesh, appCamera, appGui);
        }
        vkContext.device.waitIdle();
    }

    void cleanup() {
        vkContext.device.waitIdle();
        appGui.cleanup();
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
