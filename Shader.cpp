#include "include/Shader.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <ios>
#include <string>

Shader::Shader(){
    shaderID = 0;
    uniformModel = 0;
    uniformProjection = 0;
}

std::string Shader::readFile(const char* fileLocation){
    std::string content;
    std::ifstream fileStream(fileLocation, std::ios::in);

    if(!fileStream.is_open()){
       printf("Failed to read file %s", fileLocation);
       return "";
    }

    std::string line = "";

    while (!fileStream.eof()){
        std::getline(fileStream, line);
        content.append(line + "\n");
    }

    fileStream.close();

    return content;
}

void Shader::createFromString(const char* vertexCode, const char* fragmentCode){
    compileShader(vertexCode, fragmentCode);
}

void Shader::createFromFile(const char* vertexFile, const char* fragmentFile){
    std::string vertexStr = readFile(vertexFile);
    std::string fragmentStr = readFile(fragmentFile);

    const char* vertexCode = vertexStr.c_str();
    const char* fragmentCode = fragmentStr.c_str();

    compileShader(vertexCode, fragmentCode);
}

GLuint Shader::getModelLocation(){
   return uniformModel;
}

GLuint Shader::getProjectionLocation(){
    return uniformProjection;
}

GLuint Shader::getViewLocation(){
    return uniformView;
}

GLuint Shader::getAmbientColorLocation(){
    return uniformAmbientColor;
}

GLuint Shader::getAmbientIntensityLocation(){
    return uniformAmbientIntensity;
}

GLuint Shader::getDiffuseDirectionLocation(){
    return uniformDiffuseDirection;
}

GLuint Shader::getDiffuseIntensityLocation(){
    return uniformDiffuseIntensity;
}

void Shader::addShader(GLuint program, const char* shaderCode, GLenum shaderType){
    GLuint shader = glCreateShader(shaderType);

    const GLchar* code[1];
    code[0] = shaderCode;

    GLint codeLength[1];
    codeLength[0] = strlen(shaderCode);

    glShaderSource(shader, 1, code, codeLength);
    glCompileShader(shader);

    GLint result = 0;
    GLchar eLog[1024] = { 0 };

    glGetShaderiv(shader, GL_COMPILE_STATUS, &result);
    if(!result) {
        glGetShaderInfoLog(shader, sizeof(eLog), NULL, eLog);
        printf("Error compiling the %d shader: '%s' \n", shaderType, eLog);
        return;
    }

    glAttachShader(program, shader);
}

void Shader::compileShader(const char* vertexCode, const char* fragmentCode){
    shaderID = glCreateProgram();

    if(!shaderID) {
        printf("Error creating shaderID....\n");
        return;
    }

    addShader(shaderID, vertexCode, GL_VERTEX_SHADER);
    addShader(shaderID, fragmentCode, GL_FRAGMENT_SHADER);

    GLint result = 0;
    GLchar eLog[1024] = { 0 };

    glLinkProgram(shaderID);
    glGetProgramiv(shaderID, GL_LINK_STATUS, &result);
    if(!result) {
        glGetProgramInfoLog(shaderID, sizeof(eLog), NULL, eLog);
        printf("Error linking program: '%s' \n", eLog);
        return;
    }

    glValidateProgram(shaderID);
    glGetProgramiv(shaderID, GL_VALIDATE_STATUS, &result);
    if(!result) {
        glGetProgramInfoLog(shaderID, sizeof(eLog), NULL, eLog);
        printf("Error validating program: '%s' \n", eLog);
        return;
    }

    uniformModel = glGetUniformLocation(shaderID, "model");
    uniformProjection = glGetUniformLocation(shaderID, "projection");
    uniformView = glGetUniformLocation(shaderID, "view");
    uniformAmbientColor = glGetUniformLocation(shaderID, "directionalLight.color");
    uniformAmbientIntensity = glGetUniformLocation(shaderID, "directionalLight.ambientIntensity");
    uniformDiffuseDirection = glGetUniformLocation(shaderID, "directionalLight.direction");
    uniformDiffuseIntensity = glGetUniformLocation(shaderID, "directionalLight.diffuseIntensity");
}

void Shader::useShader(){
   glUseProgram(shaderID);
}

void Shader::clearShader(){
    if(shaderID != 0){
        glDeleteProgram(shaderID);
        shaderID = 0;
    }

    uniformModel = 0;
    uniformProjection = 0;
    uniformView = 0;
}

Shader::~Shader(){
    clearShader();
}
