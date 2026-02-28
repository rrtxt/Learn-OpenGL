#pragma once

#include "GL/glew.h"
#include "GL/gl.h"
#include "ShadowMap.h"
#include "glm/ext/vector_float3.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include <glm/fwd.hpp>

class Light {
    public:
        Light();
        Light(glm::vec3 color, GLfloat ambientIntensity, GLfloat diffuseIntensity,
            float shadowWidth, float shadowHeight);
        ShadowMap* GetShadowMap() { return shadowMap; };
        ~Light();

    protected:
        glm::vec3 color;
        GLfloat ambientIntensity;
        GLfloat diffuseIntensity;

        glm::mat4 lightProj;

        ShadowMap* shadowMap;
};
