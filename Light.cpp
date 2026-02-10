#include "include/Light.h"

Light::Light(){
    color = glm::vec3(1.0f, 1.0f, 1.0f);
    ambientIntensity = 1.0f;
}

Light::Light(glm::vec3 color, GLfloat ambientIntensity, glm::vec3 direction, GLfloat diffuseIntensity){
    this->color = color;
    this->ambientIntensity = ambientIntensity;

    this->direction = direction;
    this->diffuseIntensity = diffuseIntensity;
}

void Light::useLight(GLfloat ambientColorLocation, GLfloat ambientIntensityLocation, GLfloat directionLocation, GLfloat diffuseIntensityLocation){
    glUniform3f(ambientColorLocation, color.x, color.y, color.z);
    glUniform1f(ambientIntensityLocation, ambientIntensity);
    glUniform3f(directionLocation, direction.x, direction.y, direction.z);
    glUniform1f(diffuseIntensityLocation, diffuseIntensity);
}
