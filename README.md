# Vulkan 3D Model Viewer

A modular, real-time 3D model viewer and rendering engine written in **C++20** using the **Vulkan 1.3 API** (`vulkan_raii`) and **Slang** shaders. Built from scratch without high-level game engines, featuring Dynamic Rendering, multi-material `.obj` loading, free-fly camera controls, and an integrated **Dear ImGui** inspector.

![Bedroom Photogrammetry](screenshots/Screenshot1.png)
![Bedroom Photogrammetry](screenshots/Screenshot2.png)
![Bedroom Photogrammetry](screenshots/Screenshot3.png)

## ✨ Key Features

* **Modern Vulkan 1.3 Pipeline:**
  * Built with C++20 `vulkan_raii` wrappers for deterministic RAII resource management.
  * Uses **Dynamic Rendering** (`VK_KHR_dynamic_rendering`) and **Synchronization2** (`VK_KHR_synchronization2`)—eliminating legacy `VkRenderPass` and `VkFramebuffer` boilerplate.
  * Shader pipeline written in **Slang** and compiled to SPIR-V (`spirv_1_4`).
* **Multi-Material 3D Model Loader:**
  * Powered by `tinyobjloader` and `stb_image` with vertex deduplication (`std::unordered_map`).
  * Supports complex scenes with dozens of textures (e.g., *Crytek Sponza*, 260k+ triangles) via sub-mesh material batching.
  * Smart fallback texture resolution: automatically locates textures alongside `.mtl` files, matches diffuse textures by model filename, or generates a default white texture.
* **Interactive Inspector & Runtime Tools (Dear ImGui):**
  * **Live Model Loading:** Native Windows File Dialog (`Open Model (.obj)...`) to load any `.obj` scene from disk at runtime with safe GPU resource cleanup (`vkDeviceWaitIdle`).
  * **Wireframe Mode:** Instant toggle between solid textured rendering (`VK_POLYGON_MODE_FILL`) and wireframe mesh inspection (`VK_POLYGON_MODE_LINE`).
  * **Real-Time Diagnostics & Controls:** Displays FPS, frame time (`ms`), vertex/triangle counts, texture count, camera position, FOV, movement speed, model scale/rotation, and background clear color.

| Sponza Palace (Multi-Material) | Wireframe Mesh Inspection |
| :---: | :---: |
| ![Sponza](screenshots/sponza_textured.png) | ![Wireframe](screenshots/breakfast_wireframe.png) |

---

## 🏗️ Project Architecture

The codebase is decoupled into clean, single-responsibility modules:

```text
Vulkan3DProject/
├── Core/           # Application lifecycle and main loop coordination
├── Platform/       # GLFW window management, input polling, and Dear ImGui wrapper (Gui)
├── Renderer/       # VulkanContext, SwapChain, Pipeline (Fill + Wireframe), Buffer, Mesh, Texture
├── Scene/          # Free-fly Camera (CameraSec), transforms, and scene entities
└── assets/         # Slang shaders, default 3D models, and textures
```

---

## 🎮 Controls

* **`W` `A` `S` `D`** — Move camera forward, left, backward, right
* **`Q` / `E`** (or `Space` / `Ctrl`) — Move camera down / up
* **Right Mouse Button (Hold) + Mouse Move** — Look around (pitch & yaw)
* **Mouse Scroll** — Adjust camera FOV (Zoom)
* **Left Mouse Button** — Interact with the ImGui Inspector panel

---

## 🛠️ Tech Stack & Dependencies

* **Language:** C++20
* **Graphics API:** Vulkan SDK 1.3+ (`vulkan.hpp` / `vulkan_raii.hpp`)
* **Shading Language:** Slang (`slangc` -> SPIR-V)
* **Windowing & Input:** [GLFW 3.5](https://glfw.org)
* **Math:** [GLM](https://github.com)
* **UI:** [Dear ImGui](https://github.com) (Docking / Dynamic Rendering backend)
* **Asset Loading:** [tinyobjloader](https://github.com) & [stb_image](https://github.com)
* **Build System:** CMake 3.10+

---

## 🚀 Building from Source (Windows)

### Prerequisites
1. **Vulkan SDK** (1.3 or newer) installed with the `VULKAN_SDK` environment variable set.
2. **CMake** (3.10+) and a C++20-compatible compiler (Visual Studio 2022 with MSVC).

### Build Steps
```bash
git clone https://github.com
cd Vulkan3DProject
mkdir build && cd build
cmake ..
cmake --build . --config Release
```
*(Note: CMake automatically invokes `slangc` during the build to compile `shader.slang` into `slang.spv`.)*
