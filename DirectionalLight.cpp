#include "include/DirectionalLight.h"

DirectionalLight::DirectionalLight() : Light() {
    direction = glm::vec3(0.0f, -1.0f, 0.0f);
}

DirectionalLight::DirectionalLight(glm::vec3 color, GLfloat ambientIntensity, 
                                   glm::vec3 direction, GLfloat diffuseIntensity)
    : Light(color, ambientIntensity, diffuseIntensity) {
    this->direction = direction;
}

void DirectionalLight::useLight(GLuint ambientColorLocation, GLuint ambientIntensityLocation, 
                                GLuint directionLocation, GLuint diffuseIntensityLocation) {
    glUniform3f(ambientColorLocation, color.x, color.y, color.z);
    glUniform1f(ambientIntensityLocation, ambientIntensity);
    glUniform3f(directionLocation, direction.x, direction.y, direction.z);
    glUniform1f(diffuseIntensityLocation, diffuseIntensity);
}

DirectionalLight::~DirectionalLight() {
}
