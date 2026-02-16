#include "include/Material.h"
Material::Material(){
    specularIntensity = 1.0f;
    shininess = 4;
}

Material::Material(GLfloat specularIntensity, GLfloat shininess){
    this->specularIntensity = specularIntensity;
    this->shininess = shininess;
}

void Material::useMaterial(GLfloat specularIntensityLocation, GLfloat shininessLocation){
    glUniform1f(specularIntensityLocation, specularIntensity);
    glUniform1f(shininessLocation, shininess);
}
