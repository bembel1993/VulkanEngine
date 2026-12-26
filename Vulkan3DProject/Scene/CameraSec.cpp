#include "CameraSec.hpp"
#include <algorithm>


CameraSec::CameraSec(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
    : front(glm::vec3(0.0f, 0.0f, -1.0f)),
    movementSpeed(5.0f),
    mouseSensitivity(0.1f),
    zoom(45.0f)
{
    this->position = position;
    this->worldUp = up;
    this->yaw = yaw;
    this->pitch = pitch;
    updateCameraVectors();
}


void CameraSec::processKeyboard(CameraMovement direction, float deltaTime) {
    float velocity = movementSpeed * deltaTime;

    switch (direction) {
    case CameraMovement::FORWARD:
        position += front * velocity;
        break;
    case CameraMovement::BACKWARD:
        position -= front * velocity;
        break;
    case CameraMovement::LEFT:
        position -= right * velocity;
        break;
    case CameraMovement::RIGHT:
        position += right * velocity;
        break;
    case CameraMovement::UP:
        position += up * velocity;
        break;
    case CameraMovement::DOWN:
        position -= up * velocity;
        break;
    }
}

void CameraSec::processMouseMovement(float xOffset, float yOffset, bool constrainPitch) {
    xOffset *= mouseSensitivity;
    yOffset *= mouseSensitivity;

    yaw += xOffset;
    pitch += yOffset;

    // Constrain pitch to avoid flipping
    if (constrainPitch) {
        pitch = std::clamp(pitch, -89.0f, 89.0f);
    }

    // Update camera vectors based on updated Euler angles
    updateCameraVectors();
}

void CameraSec::updateCameraVectors() {
    // Calculate the new front vector
    glm::vec3 newFront;
    newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    newFront.y = sin(glm::radians(pitch));
    newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(newFront);

    // Recalculate the right and up vectors
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}

glm::mat4 CameraSec::getViewMatrix() const {
    return glm::lookAt(position, position + front, up);
}

glm::mat4 CameraSec::getProjectionMatrix(float aspectRatio, float nearPlane, float farPlane) const {
    glm::mat4 proj = glm::perspective(glm::radians(zoom), aspectRatio, nearPlane, farPlane);
    proj[1][1] *= -1;
    return proj;
}


// Keyboard input processing for camera translation
// Handles discrete directional commands with frame-rate independent timing
void processInput(GLFWwindow* window, CameraSec& camera, float deltaTime) {
    // WASD movement scheme following standard FPS conventions
    // Each key press translates to a specific directional movement relative to camera orientation
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.processKeyboard(CameraMovement::FORWARD, deltaTime);    // Move forward along camera's front vector
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.processKeyboard(CameraMovement::BACKWARD, deltaTime);   // Move backward opposite to front vector
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.processKeyboard(CameraMovement::LEFT, deltaTime);       // Strafe left along camera's right vector
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.processKeyboard(CameraMovement::RIGHT, deltaTime);      // Strafe right along camera's right vector

    // Vertical movement controls for 3D navigation
    // Space and Control provide intuitive up/down movement
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.processKeyboard(CameraMovement::UP, deltaTime);         // Move up along camera's up vector
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        camera.processKeyboard(CameraMovement::DOWN, deltaTime);       // Move down opposite to up vector
}

// Mouse movement callback for continuous camera rotation
// Manages state persistence and coordinate transformations for smooth rotation control
void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    // State persistence for calculating movement deltas
    // Static variables maintain state between callback invocations
    static bool firstMouse = true;          // Flag to handle initial mouse position
    static float lastX = 0.0f, lastY = 0.0f;  // Previous mouse position for delta calculation

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) != GLFW_PRESS) {
        firstMouse = true;
        return;
    }
    // Handle initial mouse position to prevent sudden camera jumps
    // First callback provides absolute position, not relative movement
    if (firstMouse) {
        lastX = xpos;               // Initialize previous position
        lastY = ypos;
        firstMouse = false;         // Disable special handling for subsequent calls
    }

    // Calculate mouse movement deltas since last callback
    // These deltas represent the amount and direction of mouse movement
    float xoffset = xpos - lastX;                   // Horizontal movement (left-right)
    float yoffset = lastY - ypos;                   // Vertical movement (inverted: screen Y increases downward, camera pitch increases upward)

    // Update state for next callback iteration
    lastX = xpos;
    lastY = ypos;

    // Convert mouse movement to camera rotation
    // Delta values drive continuous camera orientation changes
    auto* camera = static_cast<CameraSec*>(glfwGetWindowUserPointer(window));
    if (camera) {
        camera->processMouseMovement(xoffset, yoffset);
    }
}


// Scroll wheel callback for zoom control
// Provides intuitive field-of-view adjustment through scroll wheel interaction
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    // Direct scroll-to-zoom mapping
    // Positive yoffset (scroll up) typically zooms in, negative (scroll down) zooms out
    auto* camera = static_cast<CameraSec*>(glfwGetWindowUserPointer(window));
    if (camera) {
        camera->processMouseScroll(static_cast<float>(yoffset));
    }
}


// Input system initialization and callback registration
// Establishes the connection between windowing system and camera control callbacks
void setupInputCallbacks(GLFWwindow* window, CameraSec& camera) {
    // Register callback functions with the windowing system
    // These establish the event-driven connection between hardware input and camera control
    glfwSetWindowUserPointer(window, &camera);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

void CameraSec::processMouseScroll(float yOffset) {
    zoom = std::clamp(zoom - yOffset, 1.0f, 90.0f);
}