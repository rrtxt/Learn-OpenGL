#pragma once

#include "GL/glew.h"
#include "glm/ext/vector_float3.hpp"
#include "Light.h"

class PointLight : public Light {
    public:
        PointLight();
        PointLight(glm::vec3 color, GLfloat ambientIntensity, GLfloat diffuseIntensity,
                   glm::vec3 position,
                   GLfloat constant, GLfloat linear, GLfloat exponent);

        void useLight(GLuint ambientColorLocation, GLuint ambientIntensityLocation,
                      GLuint diffuseIntensityLocation,
                      GLuint positionLocation,
                      GLuint constantLocation, GLuint linearLocation, GLuint exponentLocation);

        ~PointLight();

    protected:
        glm::vec3 position;

        GLfloat constant;
        GLfloat linear;
        GLfloat exponent;
};
