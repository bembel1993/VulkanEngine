# CMakeList.txt : CMake project for Vulkan3DProject, include source and define
# project specific logic here.
#

# Add source to this project's executable.
set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/Libraries/imgui")

set(IMGUI_SOURCES
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_glfw.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_vulkan.cpp"
)

add_executable (Vulkan3DProject 
    "Vulkan3DProject.cpp" 
    "Vulkan3DProject.h" 
    "Core/Engine.cpp" 
    "Platform/Window.cpp" 
    "Platform/Gui.cpp"
    "Renderer/VulkanContext.cpp" 
    "Renderer/SwapChain.cpp" 
    "Renderer/Pipeline.cpp" 
    "Renderer/Texture.cpp" 
    "Renderer/Mesh.cpp" 
    "Scene/Entity.cpp" 
    "Scene/Scene.cpp" 
    "Renderer/Buffer.cpp" 
    "Scene/Camera.cpp" 
    "Scene/CameraSec.cpp" 
    "Scene/ThirdPersonCamera.cpp"
    ${IMGUI_SOURCES}
)
#add_executable (Vulkan3DProject 
#"Vulkan3DProject.cpp" 
#"Vulkan3DProject.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Vulkan3DProject PROPERTY CXX_STANDARD 20)
endif()

find_package(Vulkan REQUIRED)
target_link_libraries(Vulkan3DProject PRIVATE Vulkan::Vulkan glfw glm::glm)
# TODO: Add tests and install targets if needed.
target_include_directories(Vulkan3DProject PRIVATE
    "${CMAKE_SOURCE_DIR}/Libraries/stb"
    "${CMAKE_SOURCE_DIR}/Libraries/tinygltf"
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
)

add_slang_shader_target(Vulkan3DProjectShaders SOURCES "${CMAKE_SOURCE_DIR}/assets/shaders/shader.slang")
add_dependencies(Vulkan3DProject Vulkan3DProjectShaders)
