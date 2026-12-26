# CMakeList.txt : CMake project for Vulkan3DProject, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (Vulkan3DProject 
"Vulkan3DProject.cpp" 
"Vulkan3DProject.h" 
"Core/Engine.cpp" 
"Platform/Window.cpp" 
"Renderer/VulkanContext.cpp" 
"Renderer/SwapChain.cpp" 
"Renderer/Pipeline.cpp" 
 
"Renderer/Texture.cpp" 
"Renderer/Mesh.cpp" 
"Scene/Entity.cpp" 
"Scene/Scene.cpp" "Renderer/Buffer.cpp" "Scene/Camera.cpp" "Scene/CameraSec.cpp")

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
     "${CMAKE_SOURCE_DIR}/Libraries/models"
)

add_slang_shader_target(Vulkan3DProjectShaders SOURCES "${CMAKE_SOURCE_DIR}/shaders/shader.slang")
add_dependencies(Vulkan3DProject Vulkan3DProjectShaders)
