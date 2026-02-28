#pragma once

#include "GL/glew.h"
#include "glm/ext/vector_float3.hpp"
#include "Light.h"

class DirectionalLight : public Light {
    public:
        DirectionalLight();
        DirectionalLight(glm::vec3 color, GLfloat ambientIntensity,
                         glm::vec3 direction, GLfloat diffuseIntensity,
                         float shadowWidth, float shadowHeight);

        void useLight(GLuint ambientColorLocation, GLuint ambientIntensityLocation,
                      GLuint directionLocation, GLuint diffuseIntensityLocation);

        glm::mat4 calculateLightTransform();

        ~DirectionalLight();

    private:
        glm::vec3 direction;
};
