#include "PointLight.h"

PointLight::PointLight() : Light() {
    position = glm::vec3(0.0f, 0.0f, 0.0f);
    constant = 1.0f;
    linear = 0.0f;
    exponent = 0.0f;
}

PointLight::PointLight(glm::vec3 color, GLfloat ambientIntensity, GLfloat diffuseIntensity,
                       glm::vec3 position,
                       GLfloat constant, GLfloat linear, GLfloat exponent)
    : Light(color, ambientIntensity, diffuseIntensity, 1024, 1024) {
    this->position = position;
    this->constant = constant;
    this->linear = linear;
    this->exponent = exponent;
}

void PointLight::useLight(GLuint ambientColorLocation, GLuint ambientIntensityLocation,
                          GLuint diffuseIntensityLocation,
                          GLuint positionLocation,
                          GLuint constantLocation, GLuint linearLocation, GLuint exponentLocation) {
    glUniform3f(ambientColorLocation, color.x, color.y, color.z);
    glUniform1f(ambientIntensityLocation, ambientIntensity);
    glUniform1f(diffuseIntensityLocation, diffuseIntensity);

    glUniform3f(positionLocation, position.x, position.y, position.z);

    glUniform1f(constantLocation, constant);
    glUniform1f(linearLocation, linear);
    glUniform1f(exponentLocation, exponent);
}

PointLight::~PointLight() {
}
