#include "include/Light.h"
#define STB_IMAGE_IMPLEMENTATION

#include "include/Camera.h"
#include "include/Mesh.h"
#include "include/Shader.h"
#include "include/Windows.h"
#include "include/Texture.h"
#include "include/stb_image.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <glm/common.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <cmath>
#include <glm/geometric.hpp>
#include <glm/gtc/constants.hpp>
#include <stdio.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <unordered_map>
#include <utility>
#include <vector>

// Window Dimensions
const GLfloat WIDTH = 800, HEIGHT = 600;
const float FLOAT_GOLDEN_RATIO = glm::golden_ratio<float>();
const float  toRadians = M_PI / 180.0f;

Windows *mainWindow;

Camera *camera;
Light *light;
glm::vec3 lightColor = glm::vec3(1.0f, 1.0f, 1.0f);
GLfloat ambientIntensity = 0.4f;
glm::vec3 diffuseDirection = glm::vec3(2.0f, 1.0f, -2.0f);
GLfloat diffuseIntensity = 1.0f;

GLfloat deltatime = 0;
GLfloat lastTime = 0;

std::vector<Mesh*> meshes;
std::vector<Shader*> shaders;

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
static const char* vShader = "./shaders/vertex.glsl";

// Fragment Shader
static const char* fShader ="./shaders/fragment.glsl";

Texture *brickTexture;
Texture *dirtTexture;

void calcAverageNormals(unsigned int * indices, unsigned int indiceCount, GLfloat * vertices, unsigned int verticeCount,
						unsigned int vLength, unsigned int normalOffset)
{
	for (size_t i = 0; i < indiceCount; i += 3)
	{
		unsigned int in0 = indices[i] * vLength;
		unsigned int in1 = indices[i + 1] * vLength;
		unsigned int in2 = indices[i + 2] * vLength;
		glm::vec3 v1(vertices[in1] - vertices[in0], vertices[in1 + 1] - vertices[in0 + 1], vertices[in1 + 2] - vertices[in0 + 2]);
		glm::vec3 v2(vertices[in2] - vertices[in0], vertices[in2 + 1] - vertices[in0 + 1], vertices[in2 + 2] - vertices[in0 + 2]);
		glm::vec3 normal = glm::cross(v1, v2);
		normal = glm::normalize(normal);

		in0 += normalOffset; in1 += normalOffset; in2 += normalOffset;
		vertices[in0] += normal.x; vertices[in0 + 1] += normal.y; vertices[in0 + 2] += normal.z;
		vertices[in1] += normal.x; vertices[in1 + 1] += normal.y; vertices[in1 + 2] += normal.z;
		vertices[in2] += normal.x; vertices[in2 + 1] += normal.y; vertices[in2 + 2] += normal.z;
	}

	for (size_t i = 0; i < verticeCount / vLength; i++)
	{
		unsigned int nOffset = i * vLength + normalOffset;
		glm::vec3 vec(vertices[nOffset], vertices[nOffset + 1], vertices[nOffset + 2]);
		vec = glm::normalize(vec);
		vertices[nOffset] = vec.x; vertices[nOffset + 1] = vec.y; vertices[nOffset + 2] = vec.z;
	}
}

void createTriangle(){
    GLfloat vertices[] = {
        -1.0f, -1.0f, 0.0f, 1, 0, 0,
        0.0f, 1.0f, 0.0f,   0, 1, 0,
        1.0f, -1.0f, 0.0f,  0, 0, 1
    };

    GLuint indices[] = { 0, 1, 2 };

    Mesh *obj = new Mesh();
    obj->CreateMesh(vertices, 18, indices, 3);
    meshes.push_back(obj);
}

void createTriangle3D(){
    GLfloat vertices[] = {
        // position             // color    // texture      // Normal (xyz)
        -1.0f, -1.0f, 0.0f,     1, 0, 0,    0.0f, 0.0f,     0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,       0, 1, 0,    0.5f, 1.0f,     0.0f, 0.0f, 0.0f,
        1.0f, -1.0f, 0.0f,      0, 0, 1,    1.0f, 0.0f,     0.0f, 0.0f, 0.0f,
        0.0f, -1.0f, -1.0f,     1, 1, 0,    0.5f, 0.0f,     0.0f, 0.0f, 0.0f
    };

    GLuint indices[] = {
        0, 1, 2,
        1, 2, 3,
        0, 1, 3,
        0, 2, 3
    };

    calcAverageNormals(indices, 12, vertices, 44, 11, 8);

    Mesh *obj = new Mesh();
    obj->CreateMesh(vertices, 44, indices, 12);
    meshes.push_back(obj);
}

void createRectangle(){
    GLfloat vertices[] = {
        // pos               // color   // texture      // Normal
        -1.0f,  1.0f, 0.0f,   1, 0, 0,  0.0f, 1.0f,     0.0f, 0.0f, 0.0f,// v0
        -1.0f, -1.0f, 0.0f,   0, 1, 0,  0.0f, 0.0f,     0.0f, 0.0f, 0.0f,// v1
         1.0f, -1.0f, 0.0f,   0, 0, 1,  1.0f, 0.0f,     0.0f, 0.0f, 0.0f,// v2
         1.0f,  1.0f, 0.0f,   1, 1, 0,  1.0f, 1.0f,     0.0f, 0.0f, 0.0f // v3
    };

    GLuint indices[] = {
        0, 1, 2,
        0, 2, 3
    };

    Mesh *obj = new Mesh();
    obj->CreateMesh(vertices, 32, indices, 6);
    meshes.push_back(obj);
}

void createTrapezoid(){
    GLfloat vertices[] = {
        // pos               // color
        -1.0f,  1.0f, 0.0f,   1, 0, 0, // 0
        -1.0f, -1.0f, 0.0f,   0, 1, 0, // 1
         1.0f, -1.0f, 0.0f,   0, 0, 1, // 2
         1.0f,  1.0f, 0.0f,   1, 1, 0, // 3
         2.0f, -1.0f, 0.0f,   0, 1, 1, // 4
        -2.0f, -1.0f, 0.0f,   1, 0, 1  // 5
    };

    GLuint indices[] = {
        0, 1, 2,
        0, 2, 3,
        0, 1, 5,
        2, 3, 4
    };

    Mesh *obj = new Mesh();
    obj->CreateMesh(vertices, 36, indices, 12);
    meshes.push_back(obj);
}

void createCircle(float radius, int totalRadius){
    std::vector<GLfloat> vertices = {
       // center point (pos + color)
       0.0f, 0.0f, 0.0f,   1, 1, 1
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

        // simple per-vertex color variation
        float r = (std::cos(angleRadians) + 1.0f) * 0.5f;
        float g = (std::sin(angleRadians) + 1.0f) * 0.5f;
        float b = 1.0f - r;

        vertices.push_back(x);
        vertices.push_back(y);
        vertices.push_back(z);
        vertices.push_back(r);
        vertices.push_back(g);
        vertices.push_back(b);
    }

    for(int i = 0; i < vertices.size(); i+=6){
        printf("Vertex: [%f %f %f] Color: [%f %f %f]\n", vertices[i], vertices[i+1], vertices[i+2], vertices[i+3], vertices[i+4], vertices[i+5]);
    }

    std::vector<GLuint> indices;
    int verticesAmount = (int)(vertices.size()/6);

    // Build circle from vertices
    for (int i = 1; i < verticesAmount; i++){
        indices.push_back(0); // Center point
        indices.push_back(i); // First Point
        indices.push_back(i == verticesAmount - 1 ? 1 : i + 1);// Second point
    }

    for(int i = 0; i < indices.size(); i+=3){
        printf("Indices: [%d %d %d]\n", indices[i], indices[i+1], indices[i+2]);
    }

    Mesh *obj = new Mesh();
    obj->CreateMesh(vertices.data(), (unsigned int)vertices.size(), indices.data(), (unsigned int)indices.size());
    meshes.push_back(obj);
}

void createIcosahedron(float radius){
    float ratio = FLOAT_GOLDEN_RATIO;

    // Generating vertex
    glm::vec3 pos[12] = {
        {0, 1, ratio}, {0, 1, -ratio}, {0, -1, ratio}, {0, -1, -ratio},
        {1, ratio, 0}, {1, -ratio, 0}, {-1, ratio, 0}, {-1, -ratio, 0},
        {ratio, 0, 1}, {ratio, 0, -1}, {-ratio, 0, 1}, {-ratio, 0, -1}
    };

    // Normalize to radisu
    for (int i =0; i < 12; i++){
        pos[i] = glm::normalize(pos[i]) * radius;
    }

    // Save to vertices with color
    std::vector<GLfloat> vertices;
    for (int i = 0; i < 12; i++) {
        vertices.push_back(pos[i].x);
        vertices.push_back(pos[i].y);
        vertices.push_back(pos[i].z);
        vertices.push_back(pos[i].x);
        vertices.push_back(pos[i].y);
        vertices.push_back(pos[i].z);
    }

    std::vector<GLuint> indices = {
        // top cap around vertex 0
        0,4,8,   0,8,2,   0,2,10,  0,10,6,  0,6,4,
        // bottom cap around vertex 3
        3,5,9,   3,9,1,   3,1,11,  3,11,7,  3,7,5,
        // band (10 triangles)
        4,8,9,   8,2,5,   2,10,7,  10,6,11, 6,4,1,
        5,9,8,   9,1,4,   1,11,6,  11,7,10, 7,5,2
    };

    Mesh *obj = new Mesh();
    obj->CreateMesh(vertices.data(), vertices.size(), indices.data(), indices.size());
    meshes.push_back(obj);
}


struct Triangle {
    uint32_t v0, v1, v2;
};

uint64_t makeEdgeKey(uint32_t a, uint32_t b){
    return (uint64_t)std::min(a, b) << 32 | std::max(a, b);
}

uint32_t getMidpoint(
    uint32_t a, uint32_t b,
    std::vector<glm::vec3>& vertices,
    std::unordered_map<uint64_t,
    uint32_t>& cache, float radius) {
        uint64_t key = makeEdgeKey(a, b);
        auto it = cache.find(key);
        if (it != cache.end()){
            return it->second;
        }

        glm::vec3 mid = glm::normalize((vertices[a] + vertices[b]) * 0.5f) * radius;

        uint32_t index = vertices.size();
        vertices.push_back(mid);
        cache[key] = index;

        return index;
}

void createIcosphere(float radius, int subDivision){
    float ratio = FLOAT_GOLDEN_RATIO;

    // Generating vertex
    std::vector<glm::vec3> vertices = {
        {0, 1, ratio}, {0, 1, -ratio}, {0, -1, ratio}, {0, -1, -ratio},
        {1, ratio, 0}, {1, -ratio, 0}, {-1, ratio, 0}, {-1, -ratio, 0},
        {ratio, 0, 1}, {ratio, 0, -1}, {-ratio, 0, 1}, {-ratio, 0, -1}
    };

    // Normalize to radisu
    for (int i = 0; i < 12; i++){
        vertices[i] = glm::normalize(vertices[i]) * radius;
    }

    std::vector<Triangle> triangles = {
        // top cap around vertex 0
        {0,4,8},   {0,8,2},   {0,2,10},  {0,10,6},  {0,6,4},
        // bottom cap around vertex 3
        {3,5,9},   {3,9,1},   {3,1,11},  {3,11,7},  {3,7,5},
        // band (10 triangles)
        {4,8,9},   {8,2,5},   {2,10,7},  {10,6,11}, {6,4,1},
        {5,9,8},   {9,1,4},   {1,11,6},  {11,7,10}, {7,5,2}
    };

    for (int i = 0; i < subDivision; i++){
        std::unordered_map<uint64_t, uint32_t> midpointCache;
        std::vector<Triangle> newTriangles;

        for (const Triangle& t : triangles) {
           uint32_t a = t.v0;
           uint32_t b = t.v1;
           uint32_t c = t.v2;

           uint32_t ab = getMidpoint(a, b, vertices, midpointCache, radius);
           uint32_t bc = getMidpoint(b, c, vertices, midpointCache, radius);
           uint32_t ca = getMidpoint(c, a, vertices, midpointCache, radius);

           newTriangles.push_back({a, ab, ca});
           newTriangles.push_back({b, ab, bc});
           newTriangles.push_back({c, bc, ca});
           newTriangles.push_back({ab, bc, ca});
        }

        triangles = std::move(newTriangles);
    }


    std::vector<GLfloat> meshVertices;
    std::vector<GLuint> meshIndices;

    for (const auto& v : vertices){
        // Triangle position
        meshVertices.push_back(v.x);
        meshVertices.push_back(v.y);
        meshVertices.push_back(v.z);

        // Triangle color
        meshVertices.push_back(glm::normalize(v).x);
        meshVertices.push_back(glm::normalize(v).y);
        meshVertices.push_back(glm::normalize(v).z);
    }

    for (const Triangle& t : triangles){
        meshIndices.push_back(t.v0);
        meshIndices.push_back(t.v1);
        meshIndices.push_back(t.v2);
    }

    Mesh *obj = new Mesh();
    obj->CreateMesh(meshVertices.data(), meshVertices.size(), meshIndices.data(), meshIndices.size());
    meshes.push_back(obj);
}


void createShader(){
    Shader *shader = new Shader();
    shader->createFromFile(vShader, fShader);
    shaders.push_back(shader);
}

int main() {
    mainWindow = new Windows(WIDTH, HEIGHT);
    mainWindow->Initialize();

   int radiusNumbers = 36;
   float radius = 1.0f;
   // createTriangle();
   createTriangle3D();
   // createRectangle();
   // createTrapezoid();
   // createCircle(radius, radiusNumbers);
   // createIcosahedron(1);
   // createIcosphere(0.5, 5);
   createShader();

   camera = new Camera(glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f, 1.0f, 0.0f), -90.0f, 0, 5.0f, 1.0f);

   brickTexture = new Texture("./assets/texture/brick.png");
   brickTexture->loadTexture();

   dirtTexture = new Texture("./assets/texture/dirt.png");
   dirtTexture->loadTexture();

   light = new Light(lightColor, ambientIntensity, diffuseDirection, diffuseIntensity);

   GLuint uniformModel = 0;
   GLuint uniformProjection = 0;
   GLuint uniformView = 0;
   GLuint uniformAmbientColor = 0;
   GLuint uniformAmbientIntensity = 0;
   GLuint uniformDiffuseDirection = 0;
   GLuint uniformDiffuseIntensity = 0;

   glm::mat4 projection = glm::perspective(
       glm::radians(45.0f),
       (GLfloat) mainWindow->getBufferWidth() / (GLfloat) mainWindow->getBufferHeight(),
       0.1f,
       100.0f
   );

   // Loop until window closed
   while(!mainWindow->getShouldClose()){
       GLfloat now = glfwGetTime();
       deltatime = now - lastTime;
       lastTime = now;

       // Get and handle user input
       glfwPollEvents();

       camera->keyControl(mainWindow->getKeys(), deltatime);
       camera->mouseControl(mainWindow->getXChange(), mainWindow->getYChange());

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

       shaders[0]->useShader();
       uniformModel = shaders[0]->getModelLocation();
       uniformProjection = shaders[0]->getProjectionLocation();
       uniformView = shaders[0]->getViewLocation();
       uniformAmbientColor = shaders[0]->getAmbientColorLocation();
       uniformAmbientIntensity = shaders[0]->getAmbientIntensityLocation();
       uniformDiffuseDirection = shaders[0]->getDiffuseDirectionLocation();
       uniformDiffuseIntensity = shaders[0]->getDiffuseIntensityLocation();

       // Mesh 1
       glm::mat4 model = glm::mat4(1.0f);

       model = glm::translate(model, glm::vec3(0.0f, 0.0f, -3.0f));
       model = glm::rotate(model, curAngle * toRadians, glm::vec3(0.0f, 1.0f, 1.0f));
       // model = glm::scale(model, glm::vec3(curScale, curScale, 1.0f));

       glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
       glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
       glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(camera->calculateViewMatrix()));
       light->useLight(uniformAmbientColor, uniformAmbientIntensity, uniformDiffuseDirection, uniformDiffuseIntensity);
       brickTexture->useTexture();
       meshes[0]->RenderMesh();

       glUseProgram(0);

       mainWindow->swapBuffer();
   }

   meshes[0]->ClearMesh();
   shaders[0]->clearShader();

    return 0;
}
