#include <stdio.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <GLFW/glfw3.h>

// Window Dimensions
const GLint WIDTH = 800, HEIGHT = 600;

int main() {
   // Initi GLFW
   if(!glfwInit()){
      printf("GLFW Initialization failed....");
      glfwTerminate();
      return 1;
   }

   // Setup GFLW Window properties
   // OpenGL Version
   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

   // CORE PROFILE = no backwards compatibility
   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
   // Allow forward compatibility
   glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

   GLFWwindow *mainWindow = glfwCreateWindow(WIDTH, HEIGHT, "Test Window", NULL, NULL);
   if(!mainWindow){
       printf("GLFW Window creation failed....");
       glfwTerminate();
       return 1;
   }

   // Get Buffer size information
   int bufferWidth, bufferHeight;
   glfwGetFramebufferSize(mainWindow, &bufferWidth, &bufferHeight);

   // Get context for GLFW to use
   glfwMakeContextCurrent(mainWindow);

   // Allow modern extension features
   glewExperimental = GL_TRUE;

   if(glewInit() != GLEW_OK){
       printf("GLEW Initialization failed....");
       glfwDestroyWindow(mainWindow);
       glfwTerminate();
       return 1;
   }

   // Setup viewport size
   glViewport(0, 0, bufferWidth, bufferHeight);

   // Loop until window closed
   while(!glfwWindowShouldClose(mainWindow)){
       // Get and handle user input
       glfwPollEvents();

       // Clear window
       glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
       glClear(GL_COLOR_BUFFER_BIT);

       glfwSwapBuffers(mainWindow);
   }

    return 0;
}
