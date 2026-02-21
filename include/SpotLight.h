#pragma once

#include "GL/glew.h"
#include "glm/ext/vector_float3.hpp"
#include "Light.h"

class SpotLight : public Light {
    public:
        SpotLight();
        SpotLight(glm::vec3 color, GLfloat ambientIntensity, GLfloat diffuseIntensity,
                  glm::vec3 position, glm::vec3 direction,
                  GLfloat constant, GLfloat linear, GLfloat exponent,
                  GLfloat edge);

        void useLight(GLuint ambientColorLocation, GLuint ambientIntensityLocation,
                      GLuint diffuseIntensityLocation,
                      GLuint positionLocation, GLuint directionLocation,
                      GLuint constantLocation, GLuint linearLocation, GLuint exponentLocation,
                      GLuint edgeLocation);

        void setFlash(glm::vec3 position, glm::vec3 direction);

        ~SpotLight();

    private:
        glm::vec3 position;
        glm::vec3 direction;

        GLfloat constant;
        GLfloat linear;
        GLfloat exponent;

        GLfloat edge;
        GLfloat procEdge;
};
