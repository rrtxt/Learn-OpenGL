#include "Light.h"
#include "ShadowMap.h"

Light::Light(){
    color = glm::vec3(1.0f, 1.0f, 1.0f);
    ambientIntensity = 1.0f;
    diffuseIntensity = 0.0f;
}

Light::Light(glm::vec3 color, GLfloat ambientIntensity, GLfloat diffuseIntensity, float shadowWidth, float shadowHeight){
    this->color = color;
    this->ambientIntensity = ambientIntensity;
    this->diffuseIntensity = diffuseIntensity;

    shadowMap = new ShadowMap();
    shadowMap->init(shadowWidth, shadowHeight);
}

Light::~Light(){
}
