#pragma once

#include "GL/glew.h"
#include "GL/gl.h"
#include "glm/ext/vector_float3.hpp"

class Light {
    public:
        Light();
        Light(glm::vec3 color, GLfloat ambientIntensity, GLfloat diffuseIntensity);

        ~Light();

    protected:
        glm::vec3 color;
        GLfloat ambientIntensity;
        GLfloat diffuseIntensity;
};
