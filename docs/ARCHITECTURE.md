# Project Architecture & Dependencies

## 1. Class Dependency Diagram

```mermaid
classDiagram
    class TriangleApplication {
        -Window appWindow
        -VulkanContext vkContext
        -SwapChain appSwapChain
        -Pipeline appPipeline
        -Mesh appMesh
        -Buffer appBuffer
        -CameraSec appCamera
        -Gui appGui
        +run()
    }

    class Window {
        +GLFWwindow* window
        +bool framebufferResized
        +initWindow()
        +cleanup()
    }

    class VulkanContext {
        +vk::raii::Instance instance
        +vk::raii::PhysicalDevice physicalDevice
        +vk::raii::Device device
        +vk::raii::Queue queue
        +vk::raii::CommandPool commandPool
        +initVulkan(Window)
        +createBuffer()
        +createImage()
    }

    class SwapChain {
        +vk::raii::SwapchainKHR swapChain
        +vk::Extent2D swapChainExtent
        +vk::raii::ImageView depthImageView
        +createSwapChain(Window, VulkanContext)
        +recreateSwapChain(Window, VulkanContext)
    }

    class Pipeline {
        +vk::raii::DescriptorSetLayout descriptorSetLayout
        +vk::raii::PipelineLayout pipelineLayout
        +vk::raii::Pipeline graphicsPipeline
        +vk::raii::Pipeline wireframePipeline
        +createGraphicsPipeline(VulkanContext, SwapChain)
    }

    class Mesh {
        +vector~Vertex~ vertices
        +vector~uint32_t~ indices
        +vector~SubMesh~ subMeshes
        +vector~Texture~ textures
        +loadModel()
        +createVertexBuffer(VulkanContext)
        +createIndexBuffer(VulkanContext)
    }

    class Texture {
        +vk::raii::Image textureImage
        +vk::raii::ImageView textureImageView
        +vk::raii::Sampler textureSampler
        +createTextureImage(VulkanContext, path)
    }

    class Buffer {
        +vk::raii::DescriptorPool descriptorPool
        +vector~vector~DescriptorSet~~ descriptorSets
        +drawFrame(...)
        -recordCommandBuffer(...)
        -updateUniformBuffer(...)
    }

    class CameraSec {
        +glm::vec3 position
        +float yaw, pitch, zoom
        +getViewMatrix()
        +getProjectionMatrix()
    }

    class Gui {
        +vk::raii::DescriptorPool imguiPool
        +float modelScale
        +bool wireframeMode
        +init(Window, VulkanContext, SwapChain)
        +newFrame(...)
        +render(CommandBuffer)
    }

    TriangleApplication *-- Window
    TriangleApplication *-- VulkanContext
    TriangleApplication *-- SwapChain
    TriangleApplication *-- Pipeline
    TriangleApplication *-- Mesh
    TriangleApplication *-- Buffer
    TriangleApplication *-- CameraSec
    TriangleApplication *-- Gui

    Mesh *-- Texture
    SwapChain ..> Window : uses
    SwapChain ..> VulkanContext : uses
    Pipeline ..> VulkanContext : uses
    Pipeline ..> SwapChain : uses
    Buffer ..> VulkanContext : uses
    Buffer ..> SwapChain : uses
    Buffer ..> Pipeline : uses
    Buffer ..> Mesh : uses
    Buffer ..> CameraSec : uses
    Buffer ..> Gui : uses
    Gui ..> Window : uses
    Gui ..> VulkanContext : uses
    Gui ..> SwapChain : uses
```

## 2. Per-Frame Execution Pipeline

```mermaid
flowchart LR
    A[glfwPollEvents] --> B{ImGui Captures Mouse?}
    B -- No --> C[CameraSec Update]
    B -- Yes --> D[Gui::newFrame]
    C --> D
    D --> E[Buffer::drawFrame]
    E --> F[Wait Fence & Acquire Image]
    F --> G[updateUniformBuffer MVP]
    G --> H[recordCommandBuffer: Mesh + Gui]
    H --> I[Submit Queue & Present KHR]
```

## 3. RAII Destruction Order (Critical Rules)

1. **`VulkanContext` must be declared before all GPU resources** (`SwapChain`, `Pipeline`, `Mesh`, `Buffer`, `Gui`) in `TriangleApplication` so `vk::raii::Device` is destroyed last.
2. **Runtime Model Reloading:** Always call `vkContext.device.waitIdle()` before clearing `descriptorSets`, `descriptorPool`, and `Mesh` buffers.
