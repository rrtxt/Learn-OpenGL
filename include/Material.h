#pragma once

#include "GL/glew.h"
#include "GL/gl.h"

class Material{
    public:
        Material();
        Material(GLfloat specularIntensity, GLfloat shininess);
        void useMaterial(GLfloat specularIntensityLocation, GLfloat shininessLocation);

        ~Material();

    private:
        GLfloat specularIntensity;
        GLfloat shininess;
};
