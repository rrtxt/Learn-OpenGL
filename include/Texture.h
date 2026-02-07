#pragma once
#include <GL/glew.h>
#include <GL/glu.h>
#include <string>

class Texture{
    public:
    Texture(std::string fileLocation);
    void loadTexture();
    void useTexture();
    void clearTexture();

    ~Texture();

    private:
    GLuint textureID;
    int width, height, bitDepth;

    std::string fileLocation;
};
