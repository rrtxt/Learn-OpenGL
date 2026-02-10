#pragma once

#include "GL/glew.h"
#include "GL/gl.h"
#include "glm/ext/vector_float3.hpp"

class Light {
    public:
        Light();
        Light(glm::vec3 color, GLfloat ambientIntensity, glm::vec3 direction, GLfloat diffuseIntensity);
        void useLight(GLfloat ambientColorLocation, GLfloat ambientIntensityLocation, GLfloat directionLocation, GLfloat diffuseIntensityLocation);

        ~Light();

    private:
        glm::vec3 color;
        GLfloat ambientIntensity;

        glm::vec3 direction;
        GLfloat diffuseIntensity;
};
