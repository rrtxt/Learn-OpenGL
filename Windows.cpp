#include "include/Windows.h"
#include "include/Mesh.h"
#include <cstdio>
#include <sec_api/stdio_s.h>

Windows::Windows(){
    bufferWidth = 600;
    bufferHeight = 800;
}

Windows::Windows(GLint width, GLint height){
    bufferWidth = width;
    bufferHeight = height;
}

void Windows::Initialize(){
    // Initi GLFW
    if(!glfwInit()){
       std::printf("GLFW Initialization failed....");
       glfwTerminate();
       return;
    }

    // Setup GFLW Window properties
    // OpenGL Version
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    // CORE PROFILE = no backwards compatibility
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // Allow forward compatibility
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    mainWindow = glfwCreateWindow(bufferWidth, bufferHeight, "Test Window", NULL, NULL);
    if(!mainWindow){
        printf("GLFW Window creation failed....");
        glfwTerminate();
        return;
    }

    // Get Buffer size information
    glfwGetFramebufferSize(mainWindow, &bufferWidth, &bufferHeight);

    // Get context for GLFW to use
    glfwMakeContextCurrent(mainWindow);

    // Allow modern extension features
    glewExperimental = GL_TRUE;

    if(glewInit() != GLEW_OK){
        printf("GLEW Initialization failed....");
        glfwDestroyWindow(mainWindow);
        glfwTerminate();
        return;
    }

    // Setup viewport size
    glViewport(0, 0, bufferWidth, bufferHeight);

    glEnable(GL_DEPTH_TEST);

}
