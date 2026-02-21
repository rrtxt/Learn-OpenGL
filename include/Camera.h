#pragma once

#include "GL/glew.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include <glm/ext/vector_float3.hpp>

class Camera{
    public:
        Camera(glm::vec3 startPos,
            glm::vec3 startUp,
            GLfloat startYaw,
            GLfloat startPitch,
            GLfloat startMoveSpeed,
            GLfloat startTurnSpeed
        );
        void keyControl(bool* keys, GLfloat deltatime);
        void mouseControl(GLfloat xChange, GLfloat yChange);
        glm::vec3 getPosition();
        glm::vec3 getDirection();
        glm::mat4 calculateViewMatrix();
        ~Camera();

    private:
        glm::vec3 position;
        glm::vec3 front;
        glm::vec3 up;
        glm::vec3 right;
        glm::vec3 worldUp;

        GLfloat yaw;
        GLfloat pitch;

        GLfloat movementSpeed;
        GLfloat turnSpeed;

        void update();
};
