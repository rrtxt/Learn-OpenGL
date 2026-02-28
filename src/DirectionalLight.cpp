#include "DirectionalLight.h"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/fwd.hpp>

DirectionalLight::DirectionalLight() : Light() {
    direction = glm::vec3(0.0f, -1.0f, 0.0f);
    lightProj = glm::ortho(-5.0f, 5.0f, -5.0f, 0.5f, 0.1f, 20.0f);
}

DirectionalLight::DirectionalLight(glm::vec3 color, GLfloat ambientIntensity,
                                   glm::vec3 direction, GLfloat diffuseIntensity,
                                   float shadowWidth, float shadowHeight)
    : Light(color, ambientIntensity, diffuseIntensity, shadowWidth, shadowHeight) {
    this->direction = direction;
    lightProj = glm::ortho(-20.0f, 20.0f, -20.0f, 20.0f, 0.1f, 100.0f);
}

void DirectionalLight::useLight(GLuint ambientColorLocation, GLuint ambientIntensityLocation,
                                GLuint directionLocation, GLuint diffuseIntensityLocation) {
    glUniform3f(ambientColorLocation, color.x, color.y, color.z);
    glUniform1f(ambientIntensityLocation, ambientIntensity);
    glUniform3f(directionLocation, direction.x, direction.y, direction.z);
    glUniform1f(diffuseIntensityLocation, diffuseIntensity);
}

glm::mat4 DirectionalLight::calculateLightTransform(){
    return lightProj * glm::lookAt(-direction * 10.0f, glm::vec3(0.0f, -1.5f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
}

DirectionalLight::~DirectionalLight() {
}
