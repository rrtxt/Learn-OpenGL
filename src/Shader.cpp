#include "Shader.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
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

void Shader::SetTexture(GLuint textureUnit){
    glUniform1i(uniformtTexture, textureUnit);
}

void Shader::SetDirectionalShadowMap(GLuint textureUnit){
    glUniform1i(uniformDirectionalShadowMap, textureUnit);
}

void Shader::SetDirectionalLightTransform(glm::mat4 transform){
    glUniformMatrix4fv(uniformDirectionalLightTransform, 1, GL_FALSE, glm::value_ptr(transform));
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

GLuint Shader::getShininessLocation(){
    return uniformShininess;
}

GLuint Shader::getSpecularIntensityLocation(){
    return uniformSpecularIntensity;
}

GLuint Shader::getEyePositionLocation(){
    return uniformEyePosition;
}

GLuint Shader::getPointLightCountLocation(){
    return uniformPointLightCount;
}

GLuint Shader::getPointLightColorLocation(int index){
    return uniformPointLights[index].uniformColor;
}

GLuint Shader::getPointLightAmbientIntensityLocation(int index){
    return uniformPointLights[index].uniformAmbientIntensity;
}

GLuint Shader::getPointLightDiffuseIntensityLocation(int index){
    return uniformPointLights[index].uniformDiffuseIntensity;
}

GLuint Shader::getPointLightPositionLocation(int index){
    return uniformPointLights[index].uniformPosition;
}

GLuint Shader::getPointLightConstantLocation(int index){
    return uniformPointLights[index].uniformConstant;
}

GLuint Shader::getPointLightLinearLocation(int index){
    return uniformPointLights[index].uniformLinear;
}

GLuint Shader::getPointLightExponentLocation(int index){
    return uniformPointLights[index].uniformExponent;
}

GLuint Shader::getSpotLightColorLocation(){
    return uniformSpotLightColor;
}

GLuint Shader::getSpotLightAmbientIntensityLocation(){
    return uniformSpotLightAmbientIntensity;
}

GLuint Shader::getSpotLightDiffuseIntensityLocation(){
    return uniformSpotLightDiffuseIntensity;
}

GLuint Shader::getSpotLightPositionLocation(){
    return uniformSpotLightPosition;
}

GLuint Shader::getSpotLightDirectionLocation(){
    return uniformSpotLightDirection;
}

GLuint Shader::getSpotLightConstantLocation(){
    return uniformSpotLightConstant;
}

GLuint Shader::getSpotLightLinearLocation(){
    return uniformSpotLightLinear;
}

GLuint Shader::getSpotLightExponentLocation(){
    return uniformSpotLightExponent;
}

GLuint Shader::getSpotLightEdgeLocation(){
    return uniformSpotLightEdge;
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
    uniformShininess = glGetUniformLocation(shaderID, "material.shininess");
    uniformSpecularIntensity = glGetUniformLocation(shaderID, "material.specularIntensity");
    uniformEyePosition = glGetUniformLocation(shaderID, "eyePosition");

    // PointLight uniforms
    uniformPointLightCount = glGetUniformLocation(shaderID, "pointLightCount");

    for (int i = 0; i < MAX_POINT_LIGHTS; i++) {
        char locBuff[100] = {'\0'};

        snprintf(locBuff, sizeof(locBuff), "pointLights[%d].color", i);
        uniformPointLights[i].uniformColor = glGetUniformLocation(shaderID, locBuff);

        snprintf(locBuff, sizeof(locBuff), "pointLights[%d].ambientIntensity", i);
        uniformPointLights[i].uniformAmbientIntensity = glGetUniformLocation(shaderID, locBuff);

        snprintf(locBuff, sizeof(locBuff), "pointLights[%d].diffuseIntensity", i);
        uniformPointLights[i].uniformDiffuseIntensity = glGetUniformLocation(shaderID, locBuff);

        snprintf(locBuff, sizeof(locBuff), "pointLights[%d].position", i);
        uniformPointLights[i].uniformPosition = glGetUniformLocation(shaderID, locBuff);

        snprintf(locBuff, sizeof(locBuff), "pointLights[%d].constant", i);
        uniformPointLights[i].uniformConstant = glGetUniformLocation(shaderID, locBuff);

        snprintf(locBuff, sizeof(locBuff), "pointLights[%d].linear", i);
        uniformPointLights[i].uniformLinear = glGetUniformLocation(shaderID, locBuff);

        snprintf(locBuff, sizeof(locBuff), "pointLights[%d].exponent", i);
        uniformPointLights[i].uniformExponent = glGetUniformLocation(shaderID, locBuff);
    }

    uniformtTexture = glGetUniformLocation(shaderID, "theTexture");
    uniformDirectionalLightTransform = glGetUniformLocation(shaderID, "directionalLightTransform");
    uniformDirectionalShadowMap = glGetUniformLocation(shaderID, "directionalShadowMap");

    // SpotLight uniforms
    uniformSpotLightColor = glGetUniformLocation(shaderID, "spotLight.color");
    uniformSpotLightAmbientIntensity = glGetUniformLocation(shaderID, "spotLight.ambientIntensity");
    uniformSpotLightDiffuseIntensity = glGetUniformLocation(shaderID, "spotLight.diffuseIntensity");
    uniformSpotLightPosition = glGetUniformLocation(shaderID, "spotLight.position");
    uniformSpotLightDirection = glGetUniformLocation(shaderID, "spotLight.direction");
    uniformSpotLightConstant = glGetUniformLocation(shaderID, "spotLight.constant");
    uniformSpotLightLinear = glGetUniformLocation(shaderID, "spotLight.linear");
    uniformSpotLightExponent = glGetUniformLocation(shaderID, "spotLight.exponent");
    uniformSpotLightEdge = glGetUniformLocation(shaderID, "spotLight.edge");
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
