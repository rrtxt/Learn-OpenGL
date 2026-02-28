#include "SpotLight.h"
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

SpotLight::SpotLight() : Light() {
    position = glm::vec3(0.0f, 0.0f, 0.0f);
    direction = glm::vec3(0.0f, -1.0f, 0.0f);
    constant = 1.0f;
    linear = 0.0f;
    exponent = 0.0f;
    edge = 0.0f;
    procEdge = cosf(glm::radians(edge));
}

SpotLight::SpotLight(glm::vec3 color, GLfloat ambientIntensity, GLfloat diffuseIntensity,
                     glm::vec3 position, glm::vec3 direction,
                     GLfloat constant, GLfloat linear, GLfloat exponent,
                     GLfloat edge)
    : Light(color, ambientIntensity, diffuseIntensity, 1024, 1024) {
    this->position = position;
    this->direction = glm::normalize(direction);
    this->constant = constant;
    this->linear = linear;
    this->exponent = exponent;
    this->edge = edge;
    this->procEdge = cosf(glm::radians(edge));
}

void SpotLight::useLight(GLuint ambientColorLocation, GLuint ambientIntensityLocation,
                         GLuint diffuseIntensityLocation,
                         GLuint positionLocation, GLuint directionLocation,
                         GLuint constantLocation, GLuint linearLocation, GLuint exponentLocation,
                         GLuint edgeLocation) {
    glUniform3f(ambientColorLocation, color.x, color.y, color.z);
    glUniform1f(ambientIntensityLocation, ambientIntensity);
    glUniform1f(diffuseIntensityLocation, diffuseIntensity);

    glUniform3f(positionLocation, position.x, position.y, position.z);
    glUniform3f(directionLocation, direction.x, direction.y, direction.z);

    glUniform1f(constantLocation, constant);
    glUniform1f(linearLocation, linear);
    glUniform1f(exponentLocation, exponent);

    glUniform1f(edgeLocation, procEdge);
}

void SpotLight::setFlash(glm::vec3 position, glm::vec3 direction) {
    this->position = position;
    this->direction = direction;
}

SpotLight::~SpotLight() {
}
