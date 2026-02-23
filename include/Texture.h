#pragma once
#include <GL/glew.h>
#include <GL/glu.h>
#include <string>

class Texture{
    public:
    Texture(const std::string fileLocation);
    bool loadTexture();
    bool loadTextureA();
    void useTexture();
    void clearTexture();

    ~Texture();

    private:
    GLuint textureID;
    int width, height, bitDepth;

    std::string fileLocation;
};
