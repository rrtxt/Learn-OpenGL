#include "Windows.h"
#include <GLFW/glfw3.h>
#include <cstdio>

Windows::Windows(){
    bufferWidth = 800;
    bufferHeight = 600;

    xChange = 0.0f;
    yChange = 0.0f;

    firstMouseMove = true;
    lastX = (float) bufferWidth / 2;
    lastY = (float) bufferHeight / 2;
}

Windows::Windows(GLint width, GLint height){
    bufferWidth = width;
    bufferHeight = height;

    xChange = 0.0f;
    yChange = 0.0f;

    firstMouseMove = true;
    lastX = (float) bufferWidth / 2;
    lastY = (float) bufferHeight / 2;
}

void Windows::Initialize(){
    if(!glfwInit()){
       std::printf("GLFW Initialization failed....");
       glfwTerminate();
       return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    mainWindow = glfwCreateWindow(bufferWidth, bufferHeight, "Test Window", NULL, NULL);
    if(!mainWindow){
        printf("GLFW Window creation failed....");
        glfwTerminate();
        return;
    }

    glfwGetFramebufferSize(mainWindow, &bufferWidth, &bufferHeight);
    glfwMakeContextCurrent(mainWindow);

    createCallbacks();
    glfwSetInputMode(mainWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glewExperimental = GL_TRUE;

    if(glewInit() != GLEW_OK){
        printf("GLEW Initialization failed....");
        glfwDestroyWindow(mainWindow);
        glfwTerminate();
        return;
    }

    glfwSetWindowUserPointer(mainWindow, this);

    glViewport(0, 0, bufferWidth, bufferHeight);
    glEnable(GL_DEPTH_TEST);
}

void Windows::createCallbacks(){
   glfwSetKeyCallback(mainWindow, handleKeys);
   glfwSetCursorPosCallback(mainWindow, handleMouse);
   glfwSetFramebufferSizeCallback(mainWindow, handleResize);
}

GLfloat Windows::getXChange(){
   GLfloat changes = xChange;
   xChange = 0;
   return changes;
}

GLfloat Windows::getYChange(){
    GLfloat changes = yChange;
    yChange = 0;
    return changes;
}

void Windows::handleKeys(GLFWwindow* window, int key, int code, int action, int mode){
   Windows* theWindows = static_cast<Windows*>(glfwGetWindowUserPointer(window));

   if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS){
       glfwSetWindowShouldClose(window, GL_TRUE);
   }

   if (key >= 0 && key < 1024){
       if (action == GLFW_PRESS){
           theWindows->keys[key] = true;
       } else if (action == GLFW_RELEASE){
           theWindows->keys[key] = false;
       }
   }
}

void Windows::handleMouse(GLFWwindow* window, double xPos, double yPos){
    Windows* theWindows = static_cast<Windows*>(glfwGetWindowUserPointer(window));

    if (theWindows->firstMouseMove){
        theWindows->lastX = xPos;
        theWindows->lastY = yPos;
        theWindows->firstMouseMove = false;
    }

    theWindows->xChange = xPos - theWindows->lastX;
    theWindows->yChange = theWindows->lastY - yPos;

    theWindows->lastX = xPos;
    theWindows->lastY = yPos;
}

void Windows::handleResize(GLFWwindow* window, int width, int height){
    Windows* theWindows = static_cast<Windows*>(glfwGetWindowUserPointer(window));
    theWindows->bufferWidth = width;
    theWindows->bufferHeight = height;
    glViewport(0, 0, width, height);
}
