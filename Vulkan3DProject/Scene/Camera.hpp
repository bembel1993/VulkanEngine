#pragma once
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    glm::vec3 position = glm::vec3(0.0f, 2.0f, 5.0f);
    glm::vec3 front = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    float yaw = -90.0f; // поворот влево-вправо
    float pitch = 0.0f;   // наклон вверх-вниз
    float speed = 5.0f;   // скорость полёта
    float sensitivity = 0.1f;   // чувствительность мыши

    bool   firstMouse = true;
    double lastX = 400.0;
    double lastY = 300.0;

    void processInput(GLFWwindow* window, float deltaTime);
    glm::mat4 getViewMatrix() const;

private:
    void updateCameraVectors();
};
