#include "Gui.hpp"

#include "Gui.hpp"

void Gui::init(Window& appWindow, VulkanContext& vkContext, SwapChain& appSwapChain) {
    // 1. Создаём небольшой пул дескрипторов специально для ImGui
    vk::DescriptorPoolSize poolSizes[] = {
        { vk::DescriptorType::eCombinedImageSampler, 10 }
    };
    vk::DescriptorPoolCreateInfo poolInfo{
        .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
        .maxSets = 10,
        .poolSizeCount = 1,
        .pPoolSizes = poolSizes
    };
    imguiPool = vk::raii::DescriptorPool(vkContext.device, poolInfo);

    // 2. Инициализируем контекст ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    // 3. Подключаем бэкенд GLFW
    ImGui_ImplGlfw_InitForVulkan(appWindow.window, true);

    // 4. Подключаем бэкенд Vulkan с Dynamic Rendering
    VkFormat colorFormat = static_cast<VkFormat>(appSwapChain.swapChainSurfaceFormat.format);
    VkFormat depthFormat = static_cast<VkFormat>(appSwapChain.findDepthFormat(vkContext));

    ImGui_ImplVulkan_InitInfo initInfo{};
    initInfo.ApiVersion = VK_API_VERSION_1_3;
    initInfo.Instance = *vkContext.instance;
    initInfo.PhysicalDevice = *vkContext.physicalDevice;
    initInfo.Device = *vkContext.device;
    initInfo.QueueFamily = vkContext.queueIndex;
    initInfo.Queue = *vkContext.queue;
    initInfo.DescriptorPool = *imguiPool;
    initInfo.MinImageCount = 2;
    initInfo.ImageCount = static_cast<uint32_t>(appSwapChain.swapChainImages.size());
    initInfo.UseDynamicRendering = true;

    initInfo.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
    initInfo.PipelineInfoMain.PipelineRenderingCreateInfo = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
        .colorAttachmentCount = 1,
        .pColorAttachmentFormats = &colorFormat,
        .depthAttachmentFormat = depthFormat
    };

    ImGui_ImplVulkan_Init(&initInfo);
}

void Gui::newFrame(CameraSec& camera, size_t vertexCount, size_t indexCount, size_t textureCount) {
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // Окно инспектора модели и настроек камеры
    ImGui::Begin("3D Model Viewer - Inspector");

    ImGui::Text("FPS: %.1f (%.2f ms)", ImGui::GetIO().Framerate, 1000.0f / ImGui::GetIO().Framerate);
    ImGui::Separator();

    if (ImGui::CollapsingHeader("Model Stats", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("Vertices:  %zu", vertexCount);
        ImGui::Text("Triangles: %zu", indexCount / 3);
        ImGui::Text("Textures:  %zu", textureCount);
    }

    if (ImGui::CollapsingHeader("Camera Settings", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::SliderFloat("Move Speed", &camera.movementSpeed, 1.0f, 30.0f);
        ImGui::SliderFloat("FOV (Zoom)", &camera.zoom, 15.0f, 90.0f);
        ImGui::Text("Pos: X=%.1f Y=%.1f Z=%.1f", camera.position.x, camera.position.y, camera.position.z);
    }

    if (ImGui::CollapsingHeader("Environment", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::ColorEdit3("Background Color", clearColor);
    }

    if (ImGui::CollapsingHeader("Model & Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Text("File: %s", currentModelName.c_str());
        if (ImGui::Button("Open Model (.obj)...")) {
            openModelReq = true;
        }
        ImGui::SliderFloat("Scale", &modelScale, 0.001f, 2.0f, "%.3f");
        ImGui::SliderFloat("Rotation Y", &modelRotationY, -180.0f, 180.0f);
        ImGui::Checkbox("Wireframe Mode", &wireframeMode);
    }

    ImGui::End();
    ImGui::Render();
}

void Gui::render(vk::raii::CommandBuffer& commandBuffer) {
    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), *commandBuffer);
}

void Gui::cleanup() {
    ImGui_ImplVulkan_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
