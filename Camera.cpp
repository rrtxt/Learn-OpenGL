#include "include/Camera.h"
#include "include/Mesh.h"
#include <GLFW/glfw3.h>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

Camera::Camera(glm::vec3 startPos,
    glm::vec3 startUp,
    GLfloat startYaw,
    GLfloat startPitch,
    GLfloat startMoveSpeed,
    GLfloat startTurnSpeed
){
    position = startPos;
    worldUp = startUp;
    yaw = startYaw;
    pitch = startPitch;
    front = glm::vec3(0.0f, 0.0f, -1.0f);

    movementSpeed = startMoveSpeed;
    turnSpeed = startTurnSpeed;

    update();
}

void Camera::update(){
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

    front = glm::normalize(front);

    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}

void Camera::keyControl(bool* keys, GLfloat deltatime){
    if (keys[GLFW_KEY_W]) {
        position += front * movementSpeed * deltatime;
    }
    if (keys[GLFW_KEY_A]) {
        position -= right * movementSpeed * deltatime;
    }
    if (keys[GLFW_KEY_S]) {
        position -= front * movementSpeed * deltatime;
    }
    if (keys[GLFW_KEY_D]) {
        position += right * movementSpeed * deltatime;
    }
}

void Camera::mouseControl(GLfloat xChange, GLfloat yChange){
    xChange *= turnSpeed;
    yChange *= turnSpeed;

    yaw += xChange;
    pitch += yChange;

    if (pitch > 89.0f){
        pitch = 89.0f;
    }

    if (pitch < -89.0f){
        pitch = -89.0f;
    }

    update();
}

glm::vec3 Camera::getPosition(){
    return position;
}

glm::vec3 Camera::getDirection(){
    return glm::normalize(front);
}

glm::mat4 Camera::calculateViewMatrix(){
    return glm::lookAt(position, position + front, up);
}

Camera::~Camera(){}
