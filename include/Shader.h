#pragma once

#include "stdio.h"
#include "GL/glew.h"
#include "glm/mat4x4.hpp"
#include "iostream"

const int MAX_POINT_LIGHTS = 3;

class Shader{
    public:
        Shader();

        void createFromString(const char* vertexCode, const char* fragmentCode);
        void createFromFile(const char* vertexFile, const char* fragmentFile);
        std::string readFile(const char* fileLocation);

        GLuint getProjectionLocation();
        GLuint getModelLocation();
        GLuint getViewLocation();
        GLuint getAmbientColorLocation();
        GLuint getAmbientIntensityLocation();
        GLuint getDiffuseDirectionLocation();
        GLuint getDiffuseIntensityLocation();
        GLuint getSpecularIntensityLocation();
        GLuint getShininessLocation();
        GLuint getEyePositionLocation();

        // PointLight uniform getters
        GLuint getPointLightCountLocation();
        GLuint getPointLightColorLocation(int index);
        GLuint getPointLightAmbientIntensityLocation(int index);
        GLuint getPointLightDiffuseIntensityLocation(int index);
        GLuint getPointLightPositionLocation(int index);
        GLuint getPointLightConstantLocation(int index);
        GLuint getPointLightLinearLocation(int index);
        GLuint getPointLightExponentLocation(int index);

        // SpotLight uniform getters
        GLuint getSpotLightColorLocation();
        GLuint getSpotLightAmbientIntensityLocation();
        GLuint getSpotLightDiffuseIntensityLocation();
        GLuint getSpotLightPositionLocation();
        GLuint getSpotLightDirectionLocation();
        GLuint getSpotLightConstantLocation();
        GLuint getSpotLightLinearLocation();
        GLuint getSpotLightExponentLocation();
        GLuint getSpotLightEdgeLocation();

        void SetTexture(GLuint textureUnit);
        void SetDirectionalShadowMap(GLuint textureUnit);
        void SetDirectionalLightTransform(glm::mat4 transform);
        void useShader();
        void clearShader();
        ~Shader();
    private:
        GLuint shaderID,
            uniformProjection, uniformModel, uniformView,
            uniformAmbientColor, uniformAmbientIntensity,
            uniformDiffuseDirection, uniformDiffuseIntensity,
            uniformSpecularIntensity, uniformShininess, uniformEyePosition,
            uniformtTexture, uniformDirectionalLightTransform, uniformDirectionalShadowMap;

        // PointLight uniforms
        GLuint uniformPointLightCount;
        struct {
            GLuint uniformColor;
            GLuint uniformAmbientIntensity;
            GLuint uniformDiffuseIntensity;
            GLuint uniformPosition;
            GLuint uniformConstant;
            GLuint uniformLinear;
            GLuint uniformExponent;
        } uniformPointLights[MAX_POINT_LIGHTS];

        // SpotLight uniforms
        GLuint uniformSpotLightColor, uniformSpotLightAmbientIntensity, uniformSpotLightDiffuseIntensity,
            uniformSpotLightPosition, uniformSpotLightDirection,
            uniformSpotLightConstant, uniformSpotLightLinear, uniformSpotLightExponent,
            uniformSpotLightEdge;

        void compileShader(const char* vertexCode, const char* fragmentCode);
        void addShader(GLuint program, const char* shaderCode, GLenum shaderType);
};
