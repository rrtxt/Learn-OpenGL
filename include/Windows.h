#pragma once

#include "Mesh.h"
#include <GLFW/glfw3.h>
class Windows {
    public:
    Windows();
    Windows(GLint width, GLint height);
    void Initialize();
    GLfloat getBufferWidth(){ return bufferWidth; };
    GLfloat getBufferHeight(){ return bufferHeight; };

    void swapBuffer(){ glfwSwapBuffers(mainWindow); };
    bool getShouldClose(){ return glfwWindowShouldClose(mainWindow); };

    private:
    GLFWwindow *mainWindow;
    GLint bufferWidth, bufferHeight;
};
