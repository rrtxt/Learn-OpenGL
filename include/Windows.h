#pragma once

#include "GL/glew.h"
#include <GLFW/glfw3.h>

class Windows {
    public:
    Windows();
    Windows(GLint width, GLint height);
    void Initialize();
    GLfloat getBufferWidth(){ return bufferWidth; };
    GLfloat getBufferHeight(){ return bufferHeight; };

    bool* getKeys() { return keys; };
    GLfloat getXChange();
    GLfloat getYChange();

    void swapBuffer(){ glfwSwapBuffers(mainWindow); };
    bool getShouldClose(){ return glfwWindowShouldClose(mainWindow); };

    private:
    GLFWwindow *mainWindow;
    GLint bufferWidth, bufferHeight;

    GLfloat lastX;
    GLfloat lastY;
    GLfloat xChange;
    GLfloat yChange;
    bool firstMouseMove;

    bool keys[1024];

    void createCallbacks();
    static void handleKeys(GLFWwindow* window, int keys, int code, int action, int mode);
    static void handleMouse(GLFWwindow* window, double xPos, double yPos);
};
