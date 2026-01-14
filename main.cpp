#include <iostream>
#include <cmath>
#include <iterator>
#include <numbers>
#include <stdio.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <string.h>
#include <vector>

// Window Dimensions
const GLfloat WIDTH = 800, HEIGHT = 600;

GLuint VBO, VAO, shader;
GLuint EBO;

// Vertex Shader
static const char* vShader = " \n\
#version 330 \n\
layout (location = 0) in vec3 pos; \n\
void main(){ \n\
    gl_Position = vec4(0.4 * pos.x, 0.4 * pos.y, pos.z, 1.0); \n\
} \n\
";

// Fragment Shader
static const char* fShader =" \n\
#version 330 \n\
out vec4 color; \n\
void main(){ \n\
    color = vec4(1.0, 0.0, 0.0, 1.0); \n\
} \n\
";

void createTriangle(){
    GLfloat vertices[] = {
        -1.0f, -1.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        1.0f, -1.0f, 0.0f,
    };

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
}

void createRectangle(){
    GLfloat vertices[] = {
        -1.0f, 1.0f, 0.0f, // v1
        -1.0f, -1.0f, 0.0f, // v2
        1.0f, -1.0f, 0.0f, // v3
        1.0f, 1.0f, 0.0f, // v4
    };

    GLint indices[] = {
        0, 1, 2, // Triangle 1
        0, 2, 3 // Triangle 2
    };

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
}

void createTrapezoid(){
    GLfloat vertices[] = {
        -1.0f, 1.0f, 0.0f, // 0 v1
        -1.0f, -1.0f, 0.0f, // 1 v2
        1.0f, -1.0f, 0.0f, // 2 v3
        1.0f, 1.0f, 0.0f, // 3 v4
        2.0f, -1.0f, 0.0f, // 4 v5
        -2.0f, -1.0f, 0.0f // 5 v6
    };

    GLint indices[] = {
        0, 1, 2, // Triangle 1
        0, 2, 3, // Triangle 2
        0, 1, 5, // Triangle 3
        2, 3, 4 // Triangle 4
    };

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
}

void createCircle(float radius, int totalRadius){
    std::vector<GLfloat> vertices = {
       0.0f, 0.0f, 0.0f // Center point
    };

    // Calculate vertex point for circle
    float angleDegrees = 360.0/totalRadius;
    printf("Angle: %f\n", angleDegrees);
    for(int i = 0; i < totalRadius; i++){
        float angle = angleDegrees * i;
        printf("Angle degree: %f\n", angle);
        double angleRadians =  angle * (M_PI / 180);
        printf("Radians degree: %f\n", angleRadians);
        float y = radius * std::sin(angleRadians);
        float x = radius * std::cos(angleRadians);
        float z = 0.0f;

        vertices.push_back(x);
        vertices.push_back(y);
        vertices.push_back(z);
    }

    for(int i = 0; i < vertices.size(); i+=3){
        printf("Vertex: [%f %f %f]\n", vertices[i], vertices[i+1], vertices[i+2]);
    }

    std::vector<GLint> indices;
    int verticesAmount = vertices.size()/3;

    // Build circle from vertices
    for (int i = 1; i < verticesAmount; i++){
        indices.push_back(0); // Center point
        indices.push_back(i); // First Point
        indices.push_back(i == verticesAmount - 1 ? 1 : i + 1);// Second point
    }

    for(int i = 0; i < indices.size(); i+=3){
        printf("Indices: [%d %d %d]\n", indices[i], indices[i+1], indices[i+2]);
    }
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLint), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
}


void addShader(GLuint program, const char* shaderCode, GLenum shaderType){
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

void compileShader() {
    shader = glCreateProgram();

    if(!shader) {
        printf("Error creating shader....\n");
        return;
    }

    addShader(shader, vShader, GL_VERTEX_SHADER);
    addShader(shader, fShader, GL_FRAGMENT_SHADER);

    GLint result = 0;
    GLchar eLog[1024] = { 0 };

    glLinkProgram(shader);
    glGetProgramiv(shader, GL_LINK_STATUS, &result);
    if(!result) {
        glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
        printf("Error linking program: '%s' \n", eLog);
        return;
    }

    glValidateProgram(shader);
    glGetProgramiv(shader, GL_VALIDATE_STATUS, &result);
    if(!result) {
        glGetProgramInfoLog(shader, sizeof(eLog), NULL, eLog);
        printf("Error validating program: '%s' \n", eLog);
        return;
    }
}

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

   int radiusNumbers = 36;
   float radius = 1.0f;
   // createTriangle();
   // createRectangle();
   // createTrapezoid();
   createCircle(radius, radiusNumbers);
   compileShader();

   // Loop until window closed
   while(!glfwWindowShouldClose(mainWindow)){
       // Get and handle user input
       glfwPollEvents();

       // Clear window
       glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
       glClear(GL_COLOR_BUFFER_BIT);

       glUseProgram(shader);

       glBindVertexArray(VAO);
       // glDrawArrays(GL_TRIANGLES, 0, 6);
       glDrawElements(GL_TRIANGLES, radiusNumbers * 3, GL_UNSIGNED_INT, 0);
       glBindVertexArray(0);

       glUseProgram(0);

       glfwSwapBuffers(mainWindow);
   }

    return 0;
}
