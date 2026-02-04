#pragma once

#include "Mesh.h"
#include "stdio.h"
#include "iostream"

class Shader{
    public:
        Shader();
        void createFromString(const char* vertexCode, const char* fragmentCode);
        void createFromFile(const char* vertexFile, const char* fragmentFile);
        std::string readFile(const char* fileLocation);
        GLuint getProjectionLocation();
        GLuint getModelLocation();
        GLuint getViewLocation();
        void useShader();
        void clearShader();
        ~Shader();
    private:
        GLuint shaderID, uniformProjection, uniformModel, uniformView;

        void compileShader(const char* vertexCode, const char* fragmentCode);
        void addShader(GLuint program, const char* shaderCode, GLenum shaderType);
};
