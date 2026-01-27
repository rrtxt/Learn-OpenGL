#include <cstdlib>
#include <glm/common.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <cmath>
#include <stdio.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string.h>
#include <vector>

// Window Dimensions
const GLfloat WIDTH = 800, HEIGHT = 600;
const float  toRadians = M_PI / 180.0f;

GLuint VBO, VAO, shader, uniformModel, uniformProjection;
GLuint EBO;

bool direction = true;
float triOffset = 0.0f;
float triIncrement = 0.0005f;
float triMaxOffset = 0.7f;

float curAngle = 0.0f;
float angleChange = 0.025f;

float curScale = 0.4f;
float scaleChange = 0.00005;
float minScale = 0.3f;
float maxScale = 1.0f;

// Vertex Shader
static const char* vShader = " \n\
#version 330 \n\
layout (location = 0) in vec3 pos; \n\
layout (location = 1) in vec3 color; \n\
out vec3 vColor; \n\
uniform mat4 model; \n\
uniform mat4 projection; \n\
void main(){ \n\
    gl_Position = projection * model * vec4(pos, 1.0); \n\
    vColor = color; \n\
} \n\
";

// Fragment Shader
static const char* fShader =" \n\
#version 330 \n\
in vec3 vColor; \n\
out vec4 color; \n\
void main(){ \n\
    color = vec4(vColor, 1.0); \n\
} \n\
";

void createTriangle(){
    GLfloat vertices[] = {
        -1.0f, -1.0f, 0.0f, 1, 0, 0,
        0.0f, 1.0f, 0.0f,   0, 1, 0,
        1.0f, -1.0f, 0.0f,  0, 0, 1
    };

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
}

void createTriangle3D(){
    GLfloat vertices[] = {
        -1.0f, -1.0f, 0.0f, 1, 0, 0,
        0.0f, 1.0f, 0.0f,   0, 1, 0,
        1.0f, -1.0f, 0.0f,  0, 0, 1,
        0.0f, -1.0f, -1.0f,  1, 1, 0
    };

    GLint indices[] = {
        0, 1, 2,
        1, 2, 3,
        0, 1, 3,
        0, 2, 3
    };

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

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

    uniformModel = glGetUniformLocation(shader, "model");
    uniformProjection = glGetUniformLocation(shader, "projection");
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

   glEnable(GL_DEPTH_TEST);

   int radiusNumbers = 36;
   float radius = 1.0f;
   // createTriangle();
   createTriangle3D();
   // createRectangle();
   // createTrapezoid();
   // createCircle(radius, radiusNumbers);
   compileShader();

   glm::mat4 projection = glm::perspective(45.0f, (GLfloat) bufferWidth / (GLfloat) bufferHeight, 0.1f, 100.0f);

   // Loop until window closed
   while(!glfwWindowShouldClose(mainWindow)){
       // Get and handle user input
       glfwPollEvents();
       if (direction){
           triOffset += triIncrement;
       } else {
           triOffset -= triIncrement;
       }

       if (abs(triOffset) >= triMaxOffset){
           direction = !direction;
       }

       curAngle += angleChange;
       if (curAngle >= 360){
           curAngle = 0;
       }

       // curScale += scaleChange;
       if(curScale >= maxScale || curScale <= minScale){
           scaleChange = -scaleChange;
       }

       // Clear window
       glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
       glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

       glUseProgram(shader);

       glm::mat4 model = glm::mat4(1.0f);

       model = glm::translate(model, glm::vec3(0.0f, 0.0f, -2.5f));
       model = glm::rotate(model, curAngle * toRadians, glm::vec3(0.0f, 1.0f, 0.0f));
       model = glm::scale(model, glm::vec3(curScale, curScale, 1.0f));

       // glUniform1f(uniformModel, triOffset);
       glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
       glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));

       glBindVertexArray(VAO);
       // glDrawArrays(GL_TRIANGLES, 0, 6);
       // glDrawElements(GL_TRIANGLES, radiusNumbers * 3, GL_UNSIGNED_INT, 0);
       glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_INT, 0);
       glBindVertexArray(0);

       glUseProgram(0);

       glfwSwapBuffers(mainWindow);
   }

    return 0;
}
